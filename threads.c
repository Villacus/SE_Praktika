#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#include "structures.h"

static pthread_mutex_t clock_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t tenp_cond = PTHREAD_COND_INITIALIZER, clock_cond = PTHREAD_COND_INITIALIZER, tick = PTHREAD_COND_INITIALIZER;
static __uint8_t done = 0, tenp_kop = 0;


void* thread_clock(void* arg) {
    printf("Clock thread started with frequency: %d Hz\n", *(int*)arg);
    float fperiod = 1.0/(*(int*)arg);
    printf("%f\n",  fperiod);
    struct timespec ts;
    ts.tv_sec = (int)fperiod;
    ts.tv_nsec = (fperiod - ts.tv_sec) * pow(10, 9);

    while(1) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&clock_mutex);
        while(done < tenp_kop)
            pthread_cond_wait(&tenp_cond, &clock_mutex);
        done = 0;
        pthread_cond_broadcast(&clock_cond);
        pthread_mutex_unlock(&clock_mutex);
    }

}

void* timer(void* arg) {
    tenp_kop++;
    __uint32_t seconds = *(int*)arg;
    __uint8_t tmp = 0;
    while (1) {
        done++;
        tmp++;
        if (tmp == seconds) {
            tmp = 0;
            printf("Timer: %d midseconds have passed\n", seconds);
            //TODO: Implement the timer functionality
            //pthread_cond_signal(&tick);

        }
        pthread_cond_signal(&tenp_cond);
        pthread_cond_wait(&clock_cond, &clock_mutex);
    }
}

void ProcessGenerator() {
    while(1) {
        //TODO: wait for the timer
        //pthread_cond_wait(&tick, &clock_mutex);

        //create pcb
        PCB new_process;
        new_process.ID = rand() % 1000;
        new_process.TTL = 100;

        Node *new_node = (Node*)malloc(sizeof(Node));
        new_node->dat = new_process;
        new_node->next = ProcessQueue->tail;
        ProcessQueue->tail = new_node;
    }


}

void scheduler() {

}

// int main() {
//     __uint8_t seconds = 5, seconds2 = 2, freq = 2;
//     pthread_t thread1, thread2, thread3;

//     if (pthread_create(&thread1, NULL, thread_clock, &freq) != 0) {
//         perror("Error al crear el hilo");
//         return 1;
//     }

//     if (pthread_create(&thread2, NULL, timer, &seconds) != 0) {
//         perror("Error al crear el hilo");
//         return 1;
//     }

//     if (pthread_create(&thread3, NULL, timer, &seconds2) != 0) {
//         perror("Error al crear el hilo");
//         return 1;
//     }


//     pthread_join(thread1, NULL);
//     pthread_join(thread2, NULL);


//     return 0;
// }