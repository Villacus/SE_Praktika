// Definizioak eta Datu egiturak

#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdint.h>

#define THREAD_QUANTITY 5
#define READY 0
#define RUNNING 1
#define FINISHED 2

#define POLICY_FCFS 0
#define POLICY_RR 1

typedef struct {
    int ID;
    int TTL;
    uint64_t arrival_time;
    int egoera;
    int quantum_left;
} PCB;

typedef struct Node {
    PCB dat;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    
} ProcessQueue_t;
typedef struct {
    ProcessQueue_t *readyQueue;
    ProcessQueue_t *finishedQueue;
} Queues_t;
typedef struct {
    PCB *hwthreads;
} Core;

typedef struct {
    Core *cores;
} CPU;

typedef struct {
    uint8_t num_cpus;
    uint8_t num_cores;
    uint8_t num_hwthreads;
    CPU *cpus;
} Machine;

typedef struct {
    ProcessQueue_t *readyQueue;
    Machine *machine;
    int policy;
    uint8_t quantum;
} SchedulerArgs;

typedef struct {
    uint8_t clkfreq;
    ProcessQueue_t *finishedQueue;
    Machine *machine;
} ClkArgs;

typedef struct {
    ProcessQueue_t *readyQueue;
    ProcessQueue_t *finishedQueue;
    Machine *machine;
} DispatcherArgs;

#endif