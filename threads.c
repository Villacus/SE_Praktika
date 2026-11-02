#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "structures.h"
#include "threads.h"

// Mutex
static pthread_mutex_t clock_mutex = PTHREAD_MUTEX_INITIALIZER;

// Conditions
static pthread_cond_t tenp_cond = PTHREAD_COND_INITIALIZER;
static pthread_cond_t clock_cond = PTHREAD_COND_INITIALIZER;
static pthread_cond_t tick_cond = PTHREAD_COND_INITIALIZER;

// Threads
static pthread_t clock_thread;
static pthread_t timer_thread;
static pthread_t process_generator_thread;
static pthread_t scheduler_thread;
static pthread_t dispatcher_thread;

static uint8_t THREAD_QUANTITY;

static uint8_t done = 0, tenp_kop = 0;



void* thread_clock(void* arg) {
    float fperiod = 1.0/(*(uint8_t*)arg);
    struct timespec ts;
    ts.tv_sec = (int)fperiod;
    ts.tv_nsec = (fperiod - ts.tv_sec) * 1000000000;
    #ifdef DEBUG
        printf("Clock thread: sleeping for %ld seconds and %ld nanoseconds\n", ts.tv_sec, ts.tv_nsec);
    #endif

    while(1) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&clock_mutex);
        while(done < tenp_kop)
            pthread_cond_wait(&tenp_cond, &clock_mutex);
        done = 0;
        pthread_cond_broadcast(&clock_cond);
        pthread_mutex_unlock(&clock_mutex);
        #ifdef DEBUG
            printf("Clock tick\n");
        #endif
        }
    return NULL;
}

void* timer(void* arg) {
    uint8_t timer_freq = *(uint8_t*)arg;
    uint8_t tmp = 0;
    #ifdef DEBUG
        printf("Timer thread started with duration: %d seconds\n", timer_freq);
    #endif
    pthread_mutex_lock(&clock_mutex);
    tenp_kop++;
    while (1) {
        tmp++;
        if (tmp == timer_freq) {
            tmp = 0;
            pthread_cond_broadcast(&tick_cond);
            #ifdef DEBUG
                printf("Timer tick\n");
            #endif
        }

        done++;
        pthread_cond_signal(&tenp_cond);
        pthread_cond_wait(&clock_cond, &clock_mutex);
    }
    pthread_mutex_unlock(&clock_mutex);
    return NULL;
}

void* ProcessGenerator(void* arg) {
    ProcessQueue_t ProcessQueue = *(ProcessQueue_t*)arg;
    #ifdef DEBUG
        printf("ProcessGenerator thread started\n");
    #endif
    while(1) {
        pthread_mutex_lock(&clock_mutex);
        pthread_cond_wait(&tick_cond, &clock_mutex);
        pthread_mutex_unlock(&clock_mutex);

        // Create PCB with random ID and TTL
        PCB new_process;
        new_process.ID = rand() % 1000;
        new_process.TTL = 100;

        // Add the new process to the ProcessQueue
        Node *new_node = malloc(sizeof(Node));
        new_node->dat = new_process;
        new_node->next = ProcessQueue.tail;
        ProcessQueue.tail = new_node;
        if (ProcessQueue.head == NULL) {
            ProcessQueue.head = new_node;
        }
        #ifdef DEBUG
            printf("ProcessGenerator: Created new process with ID %d and TTL %d\n", new_process.ID, new_process.TTL);
        #endif
    }
    return NULL;
}

void* scheduler(void* arg) {
    #ifdef DEBUG
        printf("Scheduler thread started\n");
    #endif
    while(1) {
        pthread_mutex_lock(&clock_mutex);
        pthread_cond_wait(&tick_cond, &clock_mutex);
        pthread_mutex_unlock(&clock_mutex);
        #ifdef DEBUG
            printf("Scheduler activated\n");
        #endif
    }
    return NULL;
}

void* dispatcher(void* arg) {
    #ifdef DEBUG
        printf("Dispatcher thread started\n");
    #endif
    while(1) {
        pthread_mutex_lock(&clock_mutex);
        pthread_cond_wait(&tick_cond, &clock_mutex);
        pthread_mutex_unlock(&clock_mutex);
        #ifdef DEBUG
            printf("Dispatcher activated\n");
        #endif
    }
    return NULL;
}

int threads_init(uint8_t *clkfreq, uint8_t *timerfreq, ProcessQueue_t *ProcessQueue) {
    // Initialize the clock and the timer threads
    if (pthread_create(&clock_thread, NULL, thread_clock, clkfreq) != 0) {
        perror("Error creating clock thread");
        return 1;
    }
    if (pthread_create(&timer_thread, NULL, timer, timerfreq) != 0) {
        perror("Error creating timer thread");
        return 1;
    }
    if (pthread_create(&process_generator_thread, NULL, ProcessGenerator, ProcessQueue) != 0) {
        perror("Error creating timer thread");
        return 1;
    }
    if (pthread_create(&scheduler_thread, NULL, scheduler, NULL) != 0) {
        perror("Error creating scheduler thread");
        return 1;
    }
    if (pthread_create(&dispatcher_thread, NULL, dispatcher, NULL) != 0) {
        perror("Error creating dispatcher thread");
        return 1;
    }

    for (int i = 0; i < THREAD_QUANTITY; i++) {
        if (pthread_create(&dispatcher_thread, NULL, dispatcher, NULL) != 0) {
            perror("Error creating dispatcher thread");
            return 1;
        }
    }
    
    return 0;
}

void threads_cleanup() {
    // Terminate threads
    pthread_join(clock_thread, NULL);
    pthread_join(timer_thread, NULL);
    pthread_join(process_generator_thread, NULL);
    pthread_join(scheduler_thread, NULL);
    pthread_join(dispatcher_thread, NULL);

    // Clean up resources
    pthread_mutex_destroy(&clock_mutex);
    pthread_cond_destroy(&tenp_cond);
    pthread_cond_destroy(&clock_cond);
    pthread_cond_destroy(&tick_cond);
}