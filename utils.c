#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "structures.h"
#include "utils.h"


int addProcces(Machine *machine, PCB pcb) {
    for(int i = 0; i < machine->num_cpus; i++) {
        for(int j = 0; j < machine->num_cores; j++) {
            for (int z = 0; z < machine->num_hwthreads; z++) {
                if () {
                    machine->cpus[i].cores[j].hwthreads[z] = pcb;
                    return 0;
                }
                if(machine->cpus[i].cores[j].hwthreads[z] == NULL || machine->cpus[i].cores[j].hwthreads[z].egorea == BUK) {
                    machine->cpus[i].cores[j].hwthreads[z] = pcb;
                    return 0;
                }
            }
        }
    }
    return -1;
}

void removePCB(ProcessQueue_t *queue, Node *node) {
    if (node->prev != NULL) node->prev->next = node->next;
    else queue->tail = node->next;
    if (node->next != NULL) node->next->prev = node->prev;
    else queue->head = node->prev;
}

Node* pick(ProcessQueue_t *queue) {
    if (queue->head == NULL) {
        return NULL;
    }
    //TODO: Pick


}