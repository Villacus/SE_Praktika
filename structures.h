// Definizioak eta Datu egiturak

#define CLKFREQ
#define TIMERFREQ
#define DURATION


typedef struct {
    int ID;
    int TTL;
} PCB;

typedef struct Node {
    PCB dat;
    struct Node *hurrengoa;
} ProcessQueue;

typedef struct {
    int cpu;
    int core;
    int hwthreads;
} Machine;

