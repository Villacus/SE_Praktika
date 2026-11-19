#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "structures.h"
#include "threads.h"
#include "utils.h"

// Mutex
static pthread_mutex_t clock_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t machine_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t dispatch_mutex = PTHREAD_MUTEX_INITIALIZER;

// Conditions
static pthread_cond_t tenp_cond = PTHREAD_COND_INITIALIZER;
static pthread_cond_t clock_cond = PTHREAD_COND_INITIALIZER;
static pthread_cond_t tick_cond = PTHREAD_COND_INITIALIZER;
static pthread_cond_t dispatch_cond = PTHREAD_COND_INITIALIZER;

static uint8_t done = 0, tenp_kop = 0, finished = 0;
static uint8_t dispatch_request = 0, dispatch_done = 0;
static uint8_t selected_valid = 0, dispatch_success = 0;
static PCB selected_process;
static uint16_t current_id;
static uint64_t max_cycles = 0, current_cycle = 0;

typedef struct {
    pthread_t thread_id;
    void *(*program)(void *);
    void *params;
}threadInfo;

static threadInfo thread_list[THREAD_QUANTITY];

static void request_shutdown_locked(void) {
    pthread_mutex_lock(&dispatch_mutex);
    finished = 1;
    pthread_cond_broadcast(&tenp_cond);
    pthread_cond_broadcast(&clock_cond);
    pthread_cond_broadcast(&tick_cond);
    pthread_cond_broadcast(&dispatch_cond);
    pthread_mutex_unlock(&dispatch_mutex);
}

static void request_shutdown(void) {
    pthread_mutex_lock(&clock_mutex);
    request_shutdown_locked();
    pthread_mutex_unlock(&clock_mutex);
}

void* threadClock(void* arg) {
    ClkArgs *args = (ClkArgs*)arg;
    int clkfreq = args->clkfreq;
    ProcessQueue_t *finishedQueue = args->finishedQueue;
    Machine *machine = args->machine;
    float fperiod = 1.0/clkfreq;
    struct timespec ts;
    ts.tv_sec = (int)fperiod;
    ts.tv_nsec = (fperiod - ts.tv_sec) * 1000000000;
    #ifdef DEBUG
        printf("Clock thread: sleeping for %ld seconds and %ld nanoseconds\n", ts.tv_sec, ts.tv_nsec);
    #endif
    
    pthread_mutex_lock(&clock_mutex);
    while(!finished) {
        pthread_mutex_unlock(&clock_mutex);
        nanosleep(&ts, NULL);


        pthread_mutex_lock(&machine_mutex);

        #ifdef CLKTICK
            printf("Clock tick\n");
        #endif

        for(int i = 0; i < machine->num_cpus; i++) {
            for(int j = 0; j < machine->num_cores; j++) {
                for (int z = 0; z < machine->num_hwthreads; z++) {
                    if(machine->cpus[i].cores[j].hwthreads[z].egoera == RUNNING) {
                        machine->cpus[i].cores[j].hwthreads[z].TTL -= 1;
                        if (machine->cpus[i].cores[j].hwthreads[z].TTL <= 0) {
                            machine->cpus[i].cores[j].hwthreads[z].egoera = FINISHED;
                            Node *new_node = malloc(sizeof(Node));

                            if (new_node == NULL) {
                                fprintf(stderr, "Failed to allocate memory for new process node\n");
                                pthread_mutex_unlock(&machine_mutex);
                                pthread_mutex_lock(&clock_mutex);
                                continue;
                            }
                            new_node->dat = machine->cpus[i].cores[j].hwthreads[z];
                            new_node->prev = NULL;
                            
                            pthread_mutex_lock(&queue_mutex);
                            new_node->next = finishedQueue->tail;
                            if (finishedQueue->tail != NULL) {
                                finishedQueue->tail->prev = new_node;
                            }
                            finishedQueue->tail = new_node;
                            if (finishedQueue->head == NULL) {
                                finishedQueue->head = new_node;
                                finishedQueue->tail = new_node;
                            }
                            pthread_mutex_unlock(&queue_mutex);
                            printf("Clock: set finished process with ID %d\n", machine->cpus[i].cores[j].hwthreads[z].ID);

                        }
                    }
                }
            }
        }
        pthread_mutex_unlock(&machine_mutex);


        pthread_mutex_lock(&clock_mutex);
        while(done < tenp_kop)
            pthread_cond_wait(&tenp_cond, &clock_mutex);
        done = 0;
        pthread_cond_broadcast(&clock_cond);
        current_cycle++;
        if (current_cycle >= max_cycles) {
            request_shutdown_locked();
        }
    }
    pthread_mutex_unlock(&clock_mutex);

    return NULL;
}

void* timer(void* arg) {
    uint8_t timer_freq = *(uint8_t*)arg;
    uint8_t tmp = 0;
    #ifdef DEBUG
        printf("Timer thread started with duration: %d seconds\n", timer_freq);
    #endif
    pthread_mutex_lock(&clock_mutex);
    while (!finished) {
        
        done++;
        pthread_cond_signal(&tenp_cond);
        if(!finished)
            pthread_cond_wait(&clock_cond, &clock_mutex);
        
        tmp++;

        if (tmp == timer_freq) {
            tmp = 0;
            #ifdef TTICK
                printf("Timer tick\n");
            #endif
            pthread_cond_broadcast(&tick_cond);
            //TODO: Count the cycles, to don't lose it

        }


    }
    pthread_mutex_unlock(&clock_mutex);
    return NULL;
}

void* processGenerator(void* arg) {
    ProcessQueue_t *ProcessQueue = arg;
    #ifdef DEBUG
        printf("ProcessGenerator thread started\n");
    #endif
    pthread_mutex_lock(&clock_mutex);
    while(!finished) {
        pthread_cond_wait(&tick_cond, &clock_mutex);
        if (finished) {
            break;
        }
        pthread_mutex_unlock(&clock_mutex);

        // Create PCB with random ID and TTL
        PCB new_process;
        pthread_mutex_lock(&clock_mutex);
        new_process.ID = current_id;
        new_process.TTL = (rand() % 9) + 1;
        new_process.arrival_time = current_cycle;
        current_id++;
        pthread_mutex_unlock(&clock_mutex);
        new_process.egoera = READY;

        // Add the new process to the ProcessQueue
        Node *new_node = malloc(sizeof(Node));
        if (new_node == NULL) {
            fprintf(stderr, "Failed to allocate memory for new process node\n");
            pthread_mutex_lock(&clock_mutex);
            continue;
        }
        new_node->dat = new_process;
        new_node->prev = NULL;
        
        pthread_mutex_lock(&queue_mutex);
        new_node->next = ProcessQueue->tail;
        if (ProcessQueue->tail != NULL) {
            ProcessQueue->tail->prev = new_node;
        }
        ProcessQueue->tail = new_node;
        if (ProcessQueue->head == NULL) {
            ProcessQueue->head = new_node;
            ProcessQueue->tail = new_node;
        }
        pthread_mutex_unlock(&queue_mutex);

        #ifdef DEBUG
            printf("ProcessGenerator activated\n");
            printf("ProcessGenerator: Created new process with ID %d and TTL %d\n", new_process.ID, new_process.TTL);
        #endif
        pthread_mutex_lock(&clock_mutex);
    }
    pthread_mutex_unlock(&clock_mutex);
    return NULL;
}

void* scheduler(void* arg) {
    SchedulerArgs *args = arg;
    #ifdef DEBUG
        printf("Scheduler thread started\n");
    #endif
    pthread_mutex_lock(&clock_mutex);
    while(!finished) {
        pthread_cond_wait(&tick_cond, &clock_mutex);
        if (finished) break;
        pthread_mutex_unlock(&clock_mutex);

        #ifdef DEBUG
            printf("Scheduler activated\n");
        #endif

        do {
            pthread_mutex_lock(&queue_mutex);
            Node *current = pickIn(args->readyQueue);

            pthread_mutex_lock(&dispatch_mutex);
            selected_valid = current != NULL;
            if (selected_valid) {
                selected_process = current->dat;
            }
            dispatch_request = 1;
            dispatch_done = 0;
            pthread_cond_signal(&dispatch_cond);
            pthread_mutex_unlock(&dispatch_mutex);
            pthread_mutex_unlock(&queue_mutex);

            pthread_mutex_lock(&dispatch_mutex);
            while (!dispatch_done && !finished)
                pthread_cond_wait(&dispatch_cond, &dispatch_mutex);
            uint8_t assigned = dispatch_success;
            pthread_mutex_unlock(&dispatch_mutex);

            if (finished || !selected_valid || !assigned) break;
        } while (1);

        pthread_mutex_lock(&clock_mutex);
    }
    pthread_mutex_unlock(&clock_mutex);
    return NULL;
}

void* dispatcher(void* arg) {
    DispatcherArgs *args = arg;
    Machine *machine = args->machine;
    ProcessQueue_t *readyQueue = args->readyQueue;
    ProcessQueue_t *finishedQueue = args->finishedQueue;
    #ifdef DEBUG
        printf("Dispatcher thread started\n");
    #endif

    pthread_mutex_lock(&dispatch_mutex);
    while (!finished) {
        while (!dispatch_request && !finished)
            pthread_cond_wait(&dispatch_cond, &dispatch_mutex);
        if (finished) break;

        dispatch_request = 0;
        PCB process = selected_process;
        uint8_t has_process = selected_valid;
        pthread_mutex_unlock(&dispatch_mutex);

        #ifdef DEBUG
            printf("Dispatcher activated\n");
        #endif

        pthread_mutex_lock(&queue_mutex);
        Node *current = finishedQueue->head;
        while (current != NULL) {
            Node *prev = current->prev;
            printf("Dispatcher: Finished process with ID %d\n", current->dat.ID);
            free(current);
            current = prev;
        }
        *finishedQueue = (ProcessQueue_t){NULL, NULL};
        pthread_mutex_unlock(&queue_mutex);

        dispatch_success = 0;
        if (has_process) {
            pthread_mutex_lock(&machine_mutex);
            pthread_mutex_lock(&queue_mutex);
            if (!addProcces(machine, process)) {
                Node *selected = pickIn(readyQueue);
                if (selected != NULL && selected->dat.ID == process.ID) {
                    removePCB(readyQueue, selected);
                    free(selected);
                }
                dispatch_success = 1;
                printf("Dispatcher: added process with ID %d and TTL %d\n", process.ID, process.TTL);
            } else {
                printf("Dispatcher: No available hardware threads for process ID %d\n", process.ID);
            }
            pthread_mutex_unlock(&queue_mutex);
            pthread_mutex_unlock(&machine_mutex);
        }

        pthread_mutex_lock(&dispatch_mutex);
        dispatch_done = 1;
        pthread_cond_signal(&dispatch_cond);
    }
    pthread_mutex_unlock(&dispatch_mutex);
    return NULL;
}

int threads_init(uint8_t *clkfreq, uint64_t duration, uint8_t *timerfreq, Queues_t *queues, Machine *machine) {
    max_cycles = duration;
    static SchedulerArgs sched_args;
    static ClkArgs clk_args;
    static DispatcherArgs dsp_args;
    sched_args = (SchedulerArgs){queues->readyQueue, machine};
    clk_args = (ClkArgs) {*clkfreq, queues->finishedQueue, machine};
    dsp_args = (DispatcherArgs){queues->readyQueue, queues->finishedQueue, machine};
    tenp_kop++;

    // Initialize the clock and the timer threads
    thread_list[0] = (threadInfo){0, threadClock,       &clk_args};
    thread_list[1] = (threadInfo){0, timer,             timerfreq};
    thread_list[2] = (threadInfo){0, processGenerator,  queues->readyQueue};
    thread_list[3] = (threadInfo){0, scheduler,         &sched_args};
    thread_list[4] = (threadInfo){0, dispatcher,        &dsp_args};
    for (int i = 0; i < THREAD_QUANTITY; i++) {
        if (pthread_create(&thread_list[i].thread_id, NULL, thread_list[i].program, thread_list[i].params)) {
            fprintf(stderr, "Error creating %d thread\n", i);
            request_shutdown();
            threads_cleanup(i);
            return 1;
        }
    }
    
    return 0;
}

void threads_cleanup(uint8_t quan) {
    // Terminate threads
    for (int i = 0; i < quan; i++) {
        pthread_join(thread_list[i].thread_id, NULL);
    }

    // Clean up resources
    pthread_mutex_destroy(&clock_mutex);
    pthread_mutex_destroy(&queue_mutex);
    pthread_mutex_destroy(&machine_mutex);
    pthread_mutex_destroy(&dispatch_mutex);
    pthread_cond_destroy(&tenp_cond);
    pthread_cond_destroy(&clock_cond);
    pthread_cond_destroy(&tick_cond);
}