#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "structures.h"
#include "utils.h"

extern pthread_mutex_t queue_mutex;
extern pthread_mutex_t machine_mutex;

int addProcces(Machine *machine, PCB pcb) {
    for(int i = 0; i < machine->num_cpus; i++) {
        for(int j = 0; j < machine->num_cores; j++) {
            for (int z = 0; z < machine->num_hwthreads; z++) {
                if(machine->cpus[i].cores[j].hwthreads[z].egoera == FINISHED) {
                    pcb.egoera = RUNNING;
                    machine->cpus[i].cores[j].hwthreads[z] = pcb;
                    return 0;
                }
            }
        }
    }
    return 1;
}

void enqueue(ProcessQueue_t *q, PCB pcb) {
    // Add the new process to the ProcessQueue
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Failed to allocate memory for new process node\n");
        return;
    }
    new_node->dat = pcb;
    new_node->prev = q->tail;
    new_node->next = NULL;
    if (q->tail != NULL) {
        q->tail->next = new_node;
    } else {
        q->head = new_node;
    }
    q->tail = new_node;
}

void removePCB(ProcessQueue_t *queue, Node *node) {
    if (node->prev != NULL) node->prev->next = node->next;
    else queue->head = node->next;
    if (node->next != NULL) node->next->prev = node->prev;
    else queue->tail = node->prev;
}

Node* pickIn(ProcessQueue_t *queue, int policy) {
    if (queue == NULL || queue->head == NULL) return NULL;

    Node *selected = queue->head;
    switch (policy) {
        case POLICY_FCFS:
            return selected;
        case POLICY_RR:
            return selected;
    }

    return NULL;
}

Node* pickOut(Machine *machine) {
    (void)machine;
    printf("pickout deitua");
    return NULL;
}

void rr_exit(Machine *machine, ProcessQueue_t *readyQueue, uint8_t quantum) {
    pthread_mutex_lock(&machine_mutex);
    pthread_mutex_lock(&queue_mutex);
    for (int i = 0; i < machine->num_cpus; i++)
        for (int j = 0; j < machine->num_cores; j++)
            for (int z = 0; z < machine->num_hwthreads; z++) {
                PCB *thread = &machine->cpus[i].cores[j].hwthreads[z];
                if (thread->egoera == RUNNING && thread->quantum_left <= 0) {
                    if (readyQueue->head != NULL) {
                        PCB process = *thread;
                        process.egoera = READY;
                        enqueue(readyQueue, process);
                        thread->egoera = FINISHED;
                    } else {
                        thread->quantum_left = quantum;
                    }
                }
            }
    pthread_mutex_unlock(&queue_mutex);
    pthread_mutex_unlock(&machine_mutex);
}