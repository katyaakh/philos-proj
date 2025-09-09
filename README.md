# Philosophers Project

This project implements the dining philosophers problem in C using threads (mandatory part) and processes (bonus part).

## Project Structure

### Mandatory Part (`philo/`)

```
philo/
├── Makefile
├── philo.h           # Main header file
├── main.c           # Entry point, argument parsing
├── init.c           # Initialization functions
├── philo.c          # Core philosopher actions
├── thrd_start.c     # Thread creation and management
├── thrd_routine.c   # Philosopher routine functions
├── thrd_monitor.c   # Death monitoring functions
├── thrd_time.c      # Time utility functions
└── thrd_utils.c     # Output and utility functions
```

#### Key Functions

1. **Initialization (`init.c`)**
   - `init_data`: Initialize main data structure
   - `init_mutexes`: Initialize mutexes for forks and synchronization
   - `cleanup`: Free resources and destroy mutexes

2. **Core Logic (`philo.c`)**
   - `spawn_philo`: Create philosopher structures
   - `take_forks`: Handle fork acquisition
   - `philo_eat`: Handle eating action
   - `sleep_think`: Handle sleeping and thinking actions

3. **Thread Management (`thrd_start.c`, `thrd_routine.c`)**
   - `thrd_start`: Create and manage threads
   - `thrd`: Main philosopher routine
   - `create_threads`: Create philosopher threads
   - `join_threads`: Wait for threads to finish

4. **Monitoring (`thrd_monitor.c`)**
   - `death_check`: Monitor philosophers for death
   - `check_meals`: Check if philosophers have eaten enough
   - `check_death`: Check if a philosopher has died

5. **Utilities (`thrd_utils.c`, `thrd_time.c`)**
   - `get_time`: Get current timestamp
   - `alarm_clock`: Precise sleep function
   - `announcer`: Output state changes
   - `print_msg`: Format and output messages

### Bonus Part (`philo_bonus/`)

```
philo_bonus/
├── Makefile
├── philo_bonus.h    # Main header file
├── main_bonus.c     # Entry point, argument parsing
├── init_bonus.c     # Initialization functions
├── philo_bonus.c    # Core philosopher actions
├── thrd_start_bonus.c # Process creation and management
└── thrd_utils_bonus.c # Output and utility functions
```

#### Key Functions

1. **Initialization (`init_bonus.c`)**
   - `init_data`: Initialize main data structure
   - `init_semaphores`: Initialize semaphores
   - `cleanup`: Free resources and close semaphores

2. **Core Logic (`philo_bonus.c`)**
   - `spawn_philo`: Create philosopher structures
   - `take_forks`: Handle fork acquisition using semaphores
   - `philo_eat`: Handle eating action
   - `sleep_think`: Handle sleeping and thinking actions

3. **Process Management (`thrd_start_bonus.c`)**
   - `thrd_start`: Create and manage processes
   - `philo_proc`: Main philosopher process
   - `death_check`: Monitor thread in each process

4. **Utilities (`thrd_utils_bonus.c`)**
   - `get_time`: Get current timestamp
   - `alarm_clock`: Precise sleep function
   - `announcer`: Output state changes
   - `print_msg`: Format and output messages

## Key Differences: Mandatory vs Bonus

1. **Synchronization Mechanism**
   - Mandatory: Uses mutexes for fork synchronization
   - Bonus: Uses semaphores for fork synchronization

2. **Concurrency Model**
   - Mandatory: Each philosopher is a thread
   - Bonus: Each philosopher is a process

3. **Resource Management**
   - Mandatory: Forks are individual mutexes
   - Bonus: Forks are managed by a single semaphore

4. **Death Monitoring**
   - Mandatory: Single monitor thread checks all philosophers
   - Bonus: Each process has its own monitor thread

5. **Memory Model**
   - Mandatory: Shared memory through global variables
   - Bonus: Separate memory spaces, communication through semaphores

6. **Resource Cleanup**
   - Mandatory: Destroy mutexes and free memory
   - Bonus: Close/unlink semaphores and terminate processes

## Allowed Functions

### Mandatory Part
- memset
- malloc, free
- write
- usleep
- gettimeofday
- pthread_create
- pthread_detach
- pthread_join
- pthread_mutex_init
- pthread_mutex_destroy
- pthread_mutex_lock
- pthread_mutex_unlock

### Bonus Part
- memset
- malloc, free
- write
- fork
- kill
- exit
- pthread_create
- pthread_detach
- pthread_join
- usleep
- gettimeofday
- waitpid
- sem_open
- sem_close
- sem_post
- sem_wait
- sem_unlink
