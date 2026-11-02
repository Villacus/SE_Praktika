#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "structures.h"
#include "threads.h"

ProcessQueue_t *ProcessQueue = NULL;
uint8_t cpus = 2;
uint8_t cores = 4;
uint8_t hwthreads = 2;
uint8_t clkfreq = 1;
uint8_t timerfreq = 5;
uint8_t duration = 100;

int init_params(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Initializing with default values:\n"
        "  -cpus %d        (Number of CPUs in the machine)\n"
        "  -cores %d       (Number of cores per CPU)\n"
        "  -hwthreads %d   (Number of HW-threads per core)\n"
        "  -clock-freq %d  (Clock frequency (Hz))\n"
        "  -timer-freq %d  (Clock cycles between ticks)\n"
        "  -duration %d    (Simulation duration in cycles)\n",
        2, 4, 2, 1, 5, 100);
    }

    for(int i=1; i<argc; i+=2){
        char *argument = argv[i];

        if (strcmp(argument, "-cpus") == 0) {
            cpus = atoi(argv[i + 1]);
        } else if (strcmp(argument, "-cores") == 0) {
            cores = atoi(argv[i + 1]);
        } else if (strcmp(argument, "-hwthreads") == 0) {
            hwthreads = atoi(argv[i + 1]);
        } else if (strcmp(argument, "-clock-freq") == 0) {
            clkfreq = atoi(argv[i + 1]);
        } else if (strcmp(argument, "-timer-freq") == 0) {
            timerfreq = atoi(argv[i + 1]);
        } else if (strcmp(argument, "-duration") == 0) {
            duration = atoi(argv[i + 1]);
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
        "  Simulation duration: %d cycles\n",
        cpus, cores, hwthreads, clkfreq, timerfreq, duration);
    return 0;
}

int init() {
    if (threads_init(&clkfreq, &timerfreq, &ProcessQueue) != 0) {
        return 1;
    }

    ProcessQueue = malloc(sizeof(ProcessQueue));
    ProcessQueue->head = NULL;
    ProcessQueue->tail = NULL;

    return 0;
}

int end() {
    // Clean up resources and terminate threads
    threads_cleanup();
    free(ProcessQueue);
    return 0;
}


int main(int argc, char *argv[]) {

    if (init_params(argc, argv) != 0 || init() != 0) {
        perror("Error initializing the system");
        return 1;
    }

    while (1)
    {
        /* code */
        break;
    }

    if(end() != 0) {
        perror("Error cleaning up the system");
        return 1;
    }
    
    return 0;
}