#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "structures.h"
#include "utils.h"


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
    new_node->prev = NULL;
    new_node->next = q->tail;
    if (q->tail != NULL) {
        q->tail->prev = new_node;
    }
    q->tail = new_node;
    if (q->head == NULL) {
        q->head = new_node;
        q->tail = new_node;
    }
}

void removePCB(ProcessQueue_t *queue, Node *node) {
    if (node->prev != NULL) node->prev->next = node->next;
    else queue->tail = node->next;
    if (node->next != NULL) node->next->prev = node->prev;
    else queue->head = node->prev;
}

Node* pickIn(ProcessQueue_t *queue, int policy) {
    if (queue == NULL || queue->head == NULL) return NULL;

    Node *selected = queue->head;
    switch (policy) {
    case POLICY_FCFS:
        return selected;
    case POLICY_2:
        return NULL;
    }

    return NULL;
}

Node* pickOut(Machine *machine) {
    (void)machine;
    printf("pickout deitua");
    return NULL;
}