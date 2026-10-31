#ifndef THREADS_H
#define THREADS_H

void *thread_clock(void *arg);
void *timer(void *arg);
void ProcessGenerator(void);
void scheduler(void);

#endif