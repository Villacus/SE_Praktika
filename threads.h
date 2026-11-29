void *threadClock(void *arg);
void *timer(void *arg);
void *processGenerator(void *arg);
void *scheduler(void*arg);
void *dispatcher(void* arg);
int threads_init(uint8_t *clkfreq, uint64_t duration, uint8_t *timerfreq, int policy, Queues_t *queues, Machine *machine);
void threads_cleanup(uint8_t quan);