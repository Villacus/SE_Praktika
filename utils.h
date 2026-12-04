#ifndef UTILS_H
#define UTILS_H

#include "structures.h"

int addProcces(Machine *machine, PCB pcb);
void enqueue(ProcessQueue_t *q, PCB pcb);
void removePCB(ProcessQueue_t *queue, Node *node);
Node* pickIn(ProcessQueue_t *queue, int policy);
Node* pickOut(Machine *machine);
void rr_exit(Machine *machine, ProcessQueue_t *readyQueue, uint8_t quantum);

#endif