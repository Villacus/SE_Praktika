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
        for (Node *current = queue->head->prev; current != NULL; current = current->prev) {
            if (current->dat.arrival_time < selected->dat.arrival_time) {
                selected = current;
            }
        }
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