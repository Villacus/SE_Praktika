void *thread_clock(void *arg);
void *timer(void *arg);
void *ProcessGenerator(void *arg);
void *scheduler(void*arg);
void *dispatcher(void* arg);
int threads_init(uint8_t *clkfreq, uint8_t *timerfreq, ProcessQueue_t *ProcessQueue);
void threads_cleanup(void);