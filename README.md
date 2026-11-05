# SE_Praktika

compile:
```bash
    gcc -DDEBUG -Wall -pthread main.c threads.c -o main
```
## TODO

- Fix `ProcessQueue` insertion: new nodes currently link from `tail` while `head` stays unchanged, so nodes after the first are not reachable from `head`.
- Ensure every thread releases `clock_mutex` before returning, especially `dispatcher`, before destroying synchronization primitives.
- Handle partial `pthread_create` failure without joining uninitialized thread IDs.
- Validate command-line values and use a portable format/conversion for `uint64_t duration`.
- Remove the stale Live Share link before publishing the repository.