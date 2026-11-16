#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "structures.h"
#include "threads.h"

#define POLICY_NUM 5

static Queues_t *queues = NULL;
static Machine machine;
static uint8_t cpus = 2;
static uint8_t cores = 4;
static uint8_t hwthreads = 2;
static uint8_t clkfreq = 1;
static uint8_t timerfreq = 5;
static uint16_t duration = 100;
static char policy[] = "fcfs";
static uint8_t quantum = 4;
static uint8_t aging = 5;
static char*policy_list[POLICY_NUM] = {"fcfs","sjf","roro","lehe","mlfq"};


static void freeQueue(ProcessQueue_t *q) {
    if (q == NULL) return;

    Node *current = q->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    free(q);
}

static int init_params(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Initializing with default values:\n");
    }

    for(int i=1; i<argc; i+=2){
        int found_policy=1;
        char *argument = argv[i];
         if(!strcmp(argument,"-policy")){
            char tmp[] = "";
            printf("%s",argv[i+1]);
            strcpy(tmp,argv[i + 1]);
            found_policy=0;
            for(int j=0; j<POLICY_NUM; j++){
                if(!strcmp(tmp,policy_list[i])){
                    strcpy(policy,tmp);
                    found_policy=1;
                }
            }
            if(!found_policy){
                fprintf(stderr, "Argument %s is not a policy \n ", tmp);
                return 1;
            }
        }else{
        long tmp = atoi(argv[i + 1]);
        

       
        if (!tmp) {
            fprintf(stderr, "Argument %d is not a number.", i+1);
            return 1;
        }

        if (tmp < 1 || tmp > 65536) {
            fprintf(stderr, "Argument out of range: %ld\n", tmp);
            return 1;
        }

        if (!strcmp(argument, "-duration")) duration = tmp;
        else if (tmp < 256) {
            if (!strcmp(argument, "-cpus")) cpus = tmp;
            else if (!strcmp(argument, "-cores")) cores = tmp;
            else if (!strcmp(argument, "-hwthreads")) hwthreads = tmp;
            else if (!strcmp(argument, "-clock-freq")) clkfreq = tmp;
            else if (!strcmp(argument, "-timer-freq")) timerfreq = tmp;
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
        "  CPUs: %d\n"
        "  Cores per CPU: %d\n"
        "  HW-threads per core: %d\n"
        "  Clock frequency: %d Hz\n"
        "  Timer frequency: %d cycles\n"
        "  Simulation duration: %d cycles\n",
        cpus, cores, hwthreads, clkfreq, timerfreq, duration);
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


    if (threads_init(&clkfreq, duration, &timerfreq, queues, &machine)) {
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