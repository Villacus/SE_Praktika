#include <stdint.h>
#include "structures.h"

void *threadClock(void *arg);
void *timer(void *arg);
void *processGenerator(void *arg);
void *scheduler(void*arg);
void *dispatcher(void* arg);
int threads_init(uint8_t *clkfreq, uint32_t duration, uint8_t *timerfreq, int policy, uint8_t quantum, Queues_t *queues, Machine *machine);
void threads_cleanup(uint8_t quan);