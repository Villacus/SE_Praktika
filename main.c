#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "structures.h"
#include "threads.h"

static Queues_t *queues = NULL;
static Machine machine;
static uint8_t cpus = 2;
static uint8_t cores = 4;
static uint8_t hwthreads = 2;
static uint8_t clkfreq = 1;
static uint8_t timerfreq = 5;
static uint32_t duration = 100;
static uint8_t quantum = 4;
static char policy[] = "fcfs";
static int scheduling_policy = POLICY_FCFS;



static void freeQueue(ProcessQueue_t *q) {
    if (q == NULL) return;

    Node *current = q->tail;
    while (current != NULL) {
        Node *next = current->prev;
        free(current);
        current = next;
    }
    free(q);
}

static int init_params(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Initializing with default values:\n");
    }

    for (int i = 1; i < argc; i += 2) {
        char *argument = argv[i];
        if (argument[0] == '-' && argument[1] == '-') argument++;
        if (!strcmp(argument, "-help") || !strcmp(argument, "-h")) {
            printf("Usage: %s [options]\n\n"
                "Options:\n"
                "  -policy <name>      Scheduling policy ('fcfs' or 'rr')    [default: %s]\n"
                "  -quantum <n>        RR quantum in cycles (1-255)          [default: %d]\n"
                "  -cpus <n>           Number of CPUs (1-255)                    [default: %d]\n"
                "  -cores <n>          Cores per CPU (1-255)                     [default: %d]\n"
                "  -hwthreads <n>      HW-threads per core (1-255)               [default: %d]\n"
                "  -clock-freq <n>     Clock frequency in Hz (1-255)             [default: %d]\n"
                "  -timer-freq <n>     Timer frequency in clock cycles (1-255)   [default: %d]\n"
                "  -duration <n>       Simulation duration in cycles (1-65536)   [default: %d]\n"
                "  --help, -h          Show this help and exit\n\n"
                "Example:\n"
                "  %s -cpus 2 -cores 4 -hwthreads 2 -duration 1000\n",
                argv[0], policy, quantum, cpus, cores, hwthreads, clkfreq, timerfreq, duration, argv[0]);
                exit(0);
        }
        if (i + 1 >= argc) {
            fprintf(stderr, "Missing value for argument %s\n", argv[i]);
            return 1;
        }
        if (!strcmp(argument, "-policy")) {
            if (strcmp(argv[i + 1], "fcfs") && strcmp(argv[i + 1], "rr")) {
                fprintf(stderr, "Available policies: fcfs, rr\n");
                return 1;
            }
            strcpy(policy, argv[i + 1]);
            scheduling_policy = !strcmp(policy, "rr") ? POLICY_RR : POLICY_FCFS;
        } else {
        char *end;
        errno = 0;
        long tmp = strtol(argv[i + 1], &end, 10);
        if (errno || *end != '\0') {
            fprintf(stderr, "Argument %d is not a number.\n", i + 1);
            return 1;
        }

        if (tmp < 1 || tmp > 65536) {
            fprintf(stderr, "Argument out of range: %ld\n", tmp);
            return 1;
        }

        if (!strcmp(argument, "-duration")) duration = tmp;
        else if (!strcmp(argument, "-quantum")) {
            if (tmp > 255) {
                fprintf(stderr, "Argument out of range: %ld\n", tmp);
                return 1;
            }
            quantum = tmp;
        } else if (tmp < 256) {
            if (!strcmp(argument, "-cpus")) cpus = tmp;
            else if (!strcmp(argument, "-cores")) cores = tmp;
            else if (!strcmp(argument, "-hwthreads")) hwthreads = tmp;
            else if (!strcmp(argument, "-clock-freq")) clkfreq = tmp;
            else if (!strcmp(argument, "-timer-freq")) timerfreq = tmp;
            else if (!strcmp(argument, "-aging")) aging = tmp;
            else {
                fprintf(stderr, "Error with the argument %s\n", argument);
                return 1;
            }
        } else {
            fprintf(stderr, "Unknown argument: %s\n", argument);
            return 1;
        }
        }
    }

    printf("Simulation parameters:\n"
        "  Policy: %s\n"
        "  CPUs: %d\n"
        "  Cores per CPU: %d\n"
        "  HW-threads per core: %d\n"
        "  Clock frequency: %d Hz\n"
        "  Timer frequency: %d cycles\n"
        "  Simulation duration: %u cycles\n",
        policy, cpus, cores, hwthreads, clkfreq, timerfreq, duration);
    return 0;
}

static int init() {
    queues = malloc(sizeof(Queues_t));
    if (queues == NULL) {
        fprintf(stderr, "Failed to allocate memory for Queues\n");
        return 1;
    }


    queues->finishedQueue = malloc(sizeof(ProcessQueue_t));
    if (queues->finishedQueue == NULL) {
        fprintf(stderr, "Failed to allocate memory for FinishedQueue\n");
        return 1;
    }
    queues->finishedQueue->head = NULL;
    queues->finishedQueue->tail = NULL;


    queues->readyQueue = malloc(sizeof(ProcessQueue_t));
    if (queues->readyQueue == NULL) {
        fprintf(stderr, "Failed to allocate memory for ReadyQueue\n");
        return 1;
    }
    queues->readyQueue->head = NULL;
    queues->readyQueue->tail = NULL;


    machine.num_cpus = cpus;
    machine.num_cores = cores;
    machine.num_hwthreads = hwthreads;
    machine.cpus = calloc(cpus, sizeof(CPU));
    if (machine.cpus == NULL) {
        fprintf(stderr, "Failed to allocate memory for machine cpus\n");
        return 1;
    }
    for (int i = 0; i < cpus; i++) {
        machine.cpus[i].cores = calloc(cores, sizeof(Core));
        if (machine.cpus[i].cores == NULL) {
            fprintf(stderr, "Failed to allocate memory for machine cpus cores\n");
            return 1;
        }
        for (int j = 0; j < cores; j++) {
            machine.cpus[i].cores[j].hwthreads = calloc(hwthreads, sizeof(PCB));
            if (machine.cpus[i].cores[j].hwthreads == NULL) {
                fprintf(stderr, "Failed to allocate hwthreads\n");
                return 1;
            }
            for (int z = 0; z < hwthreads; z++) {
                machine.cpus[i].cores[j].hwthreads[z].ID = -1;
                machine.cpus[i].cores[j].hwthreads[z].TTL = -1;
                machine.cpus[i].cores[j].hwthreads[z].egoera = FINISHED;
            }
        }
    }


    if (threads_init(&clkfreq, duration, &timerfreq, scheduling_policy, quantum, queues, &machine)) {
        return 1;
    }

    return 0;
}

static int end() {
    // Clean up resources and terminate threads
    threads_cleanup(THREAD_QUANTITY);
    
    freeQueue(queues->finishedQueue);
    freeQueue(queues->readyQueue);
    free(queues);

    for (int i = 0; i < cpus; i++) {
        for (int j = 0; j < cores; j++) {
            free(machine.cpus[i].cores[j].hwthreads);
        }
        free(machine.cpus[i].cores);
    }
    free(machine.cpus);
    return 0;

}

int main(int argc, char *argv[]) {

    if (init_params(argc, argv) || init()) {
        fprintf(stderr, "Error initializing the system\n");
        return 1;
    }

    if(end()) {
        fprintf(stderr, "Error cleaning up the system");
        return 1;
    }
    return 0;
}