#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "structures.h"
#include "threads.h"

static ProcessQueue_t *ProcessQueue = NULL;
static uint8_t cpus = 2;
static uint8_t cores = 4;
static uint8_t hwthreads = 2;
static uint8_t clkfreq = 1;
static uint8_t timerfreq = 5;
static uint64_t duration = 100;

int init_params(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Initializing with default values:\n");
    }

    for(int i=1; i<argc; i+=2){
        char *argument = argv[i];

        if (strcmp(argument, "-cpus") == 0) {
            if ((cpus = atoi(argv[i + 1])) == 0 || cpus <= 0 || cpus >= 255){
                return 1;
            }
        } else if (strcmp(argument, "-cores") == 0) {
           if( (cores = atoi(argv[i + 1]))==0 || cores <= 0 || cores >=255){
            return 1;
           }
        } else if (strcmp(argument, "-hwthreads") == 0) {

            if((hwthreads = atoi(argv[i + 1]))==0 || hwthreads <= 0 || hwthreads >= 255){
                return 1;
            }
        } else if (strcmp(argument, "-clock-freq") == 0) {
            if((clkfreq = atoi(argv[i + 1]))==0 || clkfreq <= 0 || clkfreq >= 255){
                return 1;
            }
        } else if (strcmp(argument, "-timer-freq") == 0) {
            if((timerfreq = atoi(argv[i + 1]))==0 || timerfreq <= 0 || timerfreq >= 255){
                return 1;
            }
        } else if (strcmp(argument, "-duration") == 0) {
            if((duration = atoi(argv[i + 1]))==0 || duration <=0){
                return 1;
            }
        } else {
            printf("Unknown argument: %s\n", argument);
            return 1;
        }
    }

    printf("Simulation parameters:\n"
        "  CPUs: %d\n"
        "  Cores per CPU: %d\n"
        "  HW-threads per core: %d\n"
        "  Clock frequency: %d Hz\n"
        "  Timer frequency: %d cycles\n"
        "  Simulation duration: %ld cycles\n",
        cpus, cores, hwthreads, clkfreq, timerfreq, duration);
    return 0;
}

int init() {
    ProcessQueue = malloc(sizeof(ProcessQueue_t));
    if (ProcessQueue == NULL) {
        fprintf(stderr, "Failed to allocate memory for ProcessQueue\n");
        return 1;
    }
    ProcessQueue->head = NULL;
    ProcessQueue->tail = NULL;

    if (threads_init(&clkfreq, duration, &timerfreq, ProcessQueue) != 0) {
        return 1;
    }

    //TODO: machine initialization
    Machine Machine = {cpus, cores, hwthreads};

    return 0;
}

int end() {
    // Clean up resources and terminate threads
    threads_cleanup(THREAD_QUANTITY);
    
    Node *current = ProcessQueue->head;

    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    free(ProcessQueue);
    //TODO: machine liberation
    return 0;
}


int main(int argc, char *argv[]) {

    if (init_params(argc, argv) != 0 || init() != 0) {
        fprintf(stderr, "Error initializing the system\n");
        return 1;
    }

    if(end() != 0) {
        fprintf(stderr, "Error cleaning up the system");
        return 1;
    }
    return 0;
}