*This project has been created as part of the 42 curriculum by gpelmard42.*

## Description

`philosophers` is a concurrency project based on the classic Dining Philosophers problem.
The mandatory program (`philo/`) simulates philosophers that repeatedly eat, sleep, and think,
while sharing forks represented by mutexes.

The goal is to:
- learn thread creation and synchronization with `pthread`
- prevent data races
- avoid deadlocks
- keep logging deterministic and readable
- detect starvation correctly (`time_to_die`)

Simulation stops when:
- a philosopher dies, or
- each philosopher has eaten at least `number_of_times_each_philosopher_must_eat` times
  (if this optional argument is provided)

## Instructions

### Prerequisites

- C compiler (`cc`)
- `make`
- POSIX threads support (`pthread`)

### Build

```bash
cd philo
make
```

Available rules:
- `make`
- `make clean`
- `make fclean`
- `make re`

### Run

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Examples:

```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
```

### Output format

Each state change is printed as:

```text
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

`X` is the philosopher id (from `1` to `number_of_philosophers`).


## Resources

Classic references:
- 42 subject: `en.subject.pdf`
- ChatGpt
- Youtube
- Dining Philosophers problem (operating systems synchronization classic)

AI usage in this project:
- AI was used for code review support, debugging strategy, and drafting documentation.
- Every suggested change was manually reviewed, adapted, compiled, and tested before being kept.
- AI output was not copied blindly; final choices and responsibility remain with the project author.

