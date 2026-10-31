// Definizioak eta Datu egiturak

extern __uint8_t cpus;
extern __uint8_t cores;
extern __uint8_t hwthreads;
extern __uint8_t clkfreq;
extern __uint8_t timerfreq;
extern __uint8_t duration;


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