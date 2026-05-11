_This project has been created as part of the 42 curriculum by **bconejo-**_

# Philosophers

C project that implements the classic Dining Philosophers Problem using multithreading and mutexes to synchronize the philosophers and prevent deadlocks.

## Description

The Dining Philosophers Problem is a classic synchronization problem proposed by Edsger Dijkstra in 1965. It simulates a scenario where philosophers sit at a table, alternating between thinking and eating. Each philosopher needs two forks to eat, but only one fork is available between each pair of adjacent philosophers. The challenge is to design a protocol that prevents deadlock and starvation while allowing philosophers to eat and think.

This project implements a solution using POSIX threads (pthreads) and mutexes to ensure proper synchronization and simulate realistic timing scenarios.

## Objectives

- Create and manage multiple philosopher threads.
- Implement fork synchronization using mutexes to prevent race conditions.
- Detect and prevent deadlock situations.
- Monitor philosopher states (thinking, eating, sleeping).
- Detect death conditions and stop execution when a philosopher starves.
- Track meal counts when a limit is specified.
- Manage precise timing for realistic simulation.
- Free all allocated resources correctly.
- Avoid memory leaks on both success and error paths.

### Project Structure

```text
/
└── free_mem.c                # Memory cleanup and resource deallocation
├── init.c                    # Initialization of config and philosopher threads
├── Makefile                  # Compiles the philosophers executable
├── parse_in.c                # Argument parsing and validation
├── philo_master.c            # Monitor thread for death detection and state checking
├── philo.c                   # Program entry point
├── philo.h                   # Main header, structs, mutexes, and function prototypes
├── routine.c                 # Philosopher routine (eat, think, sleep cycle)
├── utils.c                   # Utility functions for timing and messaging
```

### How It Works

The program spawns n philosopher threads and creates n mutexes representing forks.

Each philosopher repeatedly:

- Attempts to pick up the left and right forks (mutexes).
- Eats for time_to_eat milliseconds.
- Releases the forks.
- Sleeps for time_to_sleep milliseconds.
- Thinks.

A separate master thread (philo_master) continuously checks:

- If any philosopher has not eaten within time_to_die milliseconds and marks them as dead.
- If the optional must_eat count is reached by all philosophers.
- All output printing is serialized with a mutex_print to avoid mixed messages.
- Access to shared state (like dead_flag and last_meal) is protected by appropriate mutexes.

**Input Parameters**

The program accepts command-line arguments in this order:

- number_of_philosophers (int) - number of philosophers (and forks).
- time_to_die (ms) - time in milliseconds that a philosopher may go without eating before dying.
- time_to_eat (ms) - time in milliseconds a philosopher spends eating.
- time_to_sleep (ms) - time in milliseconds a philosopher spends sleeping.
- number_of_times_each_philosopher_must_eat (int, optional) - if specified, the simulation ends when each philosopher has eaten this many times.

**Example valid invocations:**

```
./philo 5 800 200 200
./philo 4 410 200 200 7
```

**Synchronization Strategy**

Each fork is a pthread_mutex_t in an array of forks.

A mutex_dead, mutex_last_meal, and mutex_print protect shared flags and printing.

Philosophers acquire forks in a consistent order and release them after eating to reduce the risk of deadlock.

The master thread atomically checks timestamps and updates dead_flag to stop the simulation once a death is detected.

Precise sleeping is implemented to allow timely checks for death during sleep cycles.

**Memory Management and Cleanup**

- All dynamically allocated memory (philosopher array, forks array) is freed on termination.
- All mutexes are destroyed before program exit.
- Threads are joined where appropriate to ensure graceful shutdown.
- Error paths perform cleanup before returning to avoid leaks.
- Cleanup helpers are implemented in free_mem.c.

## Instructions

### Compilation

**Requirements:**

- C compiler
- make
- POSIX environment with pthread support (Linux, macOS, BSD)

To compile the project, run:

```make```

This produces the philo executable.

**Available Makefile targets:**

- ```make or make all``` - build the executable
- ```make clean``` - remove object directory
- ```make fclean``` - remove object directory and executable
- ```make re``` - remove object directory and executable and build the executable

### Usage

**Run the simulation:**

<u>Examples:</u>

Output consists of timestamped events (milliseconds since start) and philosopher IDs.

<u>Messages may include:</u>>

```text
has taken a fork
is eating
is sleeping
is thinking
died
```

**Expected Behavior**

- Properly synchronized access to forks (no two philosophers eat using the same fork simultaneously).
- Master thread detects and prints death immediately when conditions are met.
- If must_eat is provided, the program exits cleanly once all philosophers have eaten the required number of times.
- No memory leaks or dangling mutexes at program exit.

**Valgrind**

To compile the project with debug symbols for Valgrind, use:

- ```make re CFLAGS="-Wall -Werror -Wextra -g -O0"```

To check memory leaks:

- ```valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./philo 5 800 200 20```

To check race conditions on Linux, use Helgrind:

```valgrind --tool=helgrind ./philo 4 800 200 200```

You can also try DRD:

```valgrind --tool=drd ./philo 4 800 200 200```

## Resources

- [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://pubs.opengroup.org/onlinepubs/9699919799/)
- [pthread_mutex documentation](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
- [gettimeofday and timing primitives](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [Concurrent processing (threads and mutex) of a table - UCM3](https://www.it.uc3m.es/pbasanta/asng/course_notes/c_threads_activities_multi_thread_loop_mutex_es.html)
- [Tester created by _dantonik_ ](https://github.com/dantonik/42-philosophers-tester)

### Use of AI

AI was used as support for:

- to better understand how to plan the project and organize its main components before implementation.
- was also used to help with documentation wording and review.

### Author

bconejo- (42 Málaga)
