# Philosophers

A multithreaded C implementation of the classic **Dining Philosophers** synchronization problem (1337 / 42 Network).

## Overview

Each philosopher is represented as a POSIX thread (`pthread`) competing for shared forks protected by mutexes (`pthread_mutex_t`). The simulation coordinates eating, sleeping, and thinking cycles under strict millisecond timing while preventing **deadlocks**, **data races**, and **memory leaks**.

## Key Concepts

* **Concurrency:** POSIX threads (`pthread_create`, `pthread_join`)
* **Synchronization:** Mutex locking (`pthread_mutex_lock`, `pthread_mutex_unlock`) to protect shared forks, logs, and simulation state
* **Safety:** Deadlock prevention, data-race freedom, and clean resource teardown

## Build & Run

```bash
make
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

*(If your `Makefile` is inside `philo/`, run `cd philo && make` first.)*

### Example

```bash
# 5 philosophers, die after 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# Stop after every philosopher has eaten 7 times
./philo 5 800 200 200 7
```

## Cleanup

```bash
make fclean
```
