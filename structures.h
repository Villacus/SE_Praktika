// Definizioak eta Datu egiturak

typedef struct {
    int ID;
    int TTL;
} PCB;

typedef struct Node {
    PCB dat;
    struct Node *next;
} Node;

struct ProcessQueue {
    Node *head;
    Node *tail;
};

typedef struct {
    int cpu;
    int core;
    int hwthreads;
} Machine;

extern struct ProcessQueue *ProcessQueue;