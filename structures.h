// Definizioak eta Datu egiturak

#define THREAD_QUANTITY 5
#define KAL 0
#define BUK 1
#define ITX 2

typedef struct {
    int ID;
    int TTL;
    int egorea;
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
    PCB *hwthreads;
} Core;

typedef struct {
    Core *cores;
} CPU;

typedef struct {
    int num_cpus;
    int num_cores;
    int num_hwthreads;
    CPU *cpus;
} Machine;

typedef struct {
    ProcessQueue_t *queue;
    Machine *machine;
} SchedulerArgs;