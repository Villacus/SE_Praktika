// Definizioak eta Datu egiturak

#define THREAD_QUANTITY 5

typedef struct {
    int ID;
    int TTL;
} PCB;

typedef struct Node {
    PCB dat;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct ProcessQueue_t{
    Node *head;
    Node *tail;
} ProcessQueue_t;

typedef struct {
    int cpu;
    int core;
    int hwthreads;
} Machine;