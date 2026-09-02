*This project has been created as part of the 42 curriculum by \<login1\>.*

---

# Codexion

## Description

Codexion is a concurrency simulation inspired by the classic Dining Philosophers problem, adapted to a software development context. Each coder in the simulation must repeatedly acquire two shared hardware dongles, compile their code, debug, and refactor — before the cycle starts again.

The goal is to manage shared resources (dongles) across multiple concurrent threads without deadlocks, starvation, or burnouts, while respecting strict timing constraints. The simulation supports two scheduling policies — **FIFO** (First In, First Out) and **EDF** (Earliest Deadline First) — which determine how dongles are granted when multiple coders compete for them.

The simulation stops either when all coders have compiled the required number of times, or when a coder burns out (fails to start a new compile within the burnout window).

---

## Instructions

### Compilation

```bash
make
```

This produces the `codexion` executable at the root of the repository.

To clean object files:
```bash
make clean
```

To fully reset the build:
```bash
make fclean && make
```

### Execution

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All arguments are mandatory. The scheduler must be exactly `fifo` or `edf`.

### Arguments

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders and dongles in the simulation |
| `time_to_burnout` | Time in ms before a coder burns out if it hasn't started compiling |
| `time_to_compile` | Time in ms a coder spends compiling (holds two dongles) |
| `time_to_debug` | Time in ms a coder spends debugging |
| `time_to_refactor` | Time in ms a coder spends refactoring |
| `number_of_compiles_required` | Simulation ends when all coders reach this compile count |
| `dongle_cooldown` | Time in ms a dongle is unavailable after being released |
| `scheduler` | Arbitration policy: `fifo` or `edf` |

### Examples

```bash
# Standard run with FIFO scheduling
./codexion 5 1000 200 200 200 5 100 fifo

# Tight burnout window with EDF to prevent starvation
./codexion 5 900 200 500 100 10 100 edf

# Zero cooldown, maximum throughput
./codexion 4 800 200 200 200 3 0 fifo
```

### Expected log format

```
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
200 1 is debugging
400 1 is refactoring
500 3 has taken a dongle
```

---

## Blocking Cases Handled

### Deadlock Prevention

Deadlock occurs when every coder holds one dongle and waits for another held by its neighbour — a circular wait. This is prevented using the **odd/even acquisition strategy**:

- Odd-numbered coders acquire their left dongle first, then their right.
- Even-numbered coders acquire their right dongle first, then their left.

This breaks the circular wait condition (one of Coffman's four necessary conditions for deadlock), ensuring the system always makes progress.

### Starvation Prevention

Under the FIFO scheduler, requests are served strictly in arrival order per dongle. No coder can be indefinitely skipped as long as it keeps requesting — every request is guaranteed to eventually reach the head of the queue.

Under EDF, the coder closest to burning out is always prioritised. The tiebreaker rule (higher coder ID wins on equal deadlines) ensures fully deterministic behaviour even when two coders have identical deadlines.

### Cooldown Handling

After a dongle is released, it becomes unavailable for `dongle_cooldown` milliseconds. The cooldown is enforced inside the dongle mutex — `available_at` is set atomically on release. Waiting coders check `get_time() < dongle->available_at` on every wakeup cycle and do not proceed until the cooldown has fully elapsed.

### Precise Burnout Detection

A dedicated monitor thread checks every 0.5ms whether any coder has exceeded its burnout window (`get_time() - last_compilation >= time_to_burnout`). The burnout message is printed within 10ms of the actual event. Once a burnout is detected, `simulation_finished` is set to true under its mutex, causing all coder threads to exit cleanly on their next loop iteration.

### Log Serialisation

All state messages are protected by a dedicated `write_lock` mutex. Every call to `write_status` acquires this lock before printing and releases it immediately after, ensuring no two log lines are ever interleaved.

---

## Thread Synchronization Mechanisms

### `pthread_mutex_t`

Four mutexes are used:

| Mutex | Protects |
|---|---|
| `write_lock` | Serialises all log output to stdout |
| `coder_lock` | Protects `last_compilation`, `compiles_done`, `total_compiled` |
| `simulation_lock` | Protects the `simulation_finished` flag |
| `dongle->mtx` | Protects each dongle's queue, `in_use` flag, and `available_at` |

Example of race condition prevention — two coders cannot read `last_compilation` while another is writing it:

```c
// writer (compile)
pthread_mutex_lock(&coder->rules->coder_lock);
coder->last_compilation = get_time();
pthread_mutex_unlock(&coder->rules->coder_lock);

// reader (lock_dongle_edf)
pthread_mutex_lock(&coder->rules->coder_lock);
req.deadline = coder->last_compilation + coder->rules->time_to_burnout;
pthread_mutex_unlock(&coder->rules->coder_lock);
```

### `pthread_cond_t`

Each dongle owns a condition variable used to wake waiting coders when the dongle is released. Rather than busy-polling, coders sleep on `pthread_cond_wait` and are woken by `pthread_cond_broadcast` inside `unlock_dongle_fifo`:

```c
// release — wake all waiters
pthread_mutex_lock(&dongle->mtx);
dongle->in_use = 0;
dongle->available_at = get_time() + cooldown_ms;
pthread_cond_broadcast(&dongle->cond);
pthread_mutex_unlock(&dongle->mtx);

// acquire — sleep until conditions are met
while (dongle->queue_head != &req
    || get_time() < dongle->available_at
    || dongle->in_use)
    pthread_cond_wait(&dongle->cond, &dongle->mtx);
```

`pthread_cond_broadcast` is used instead of `pthread_cond_signal` because multiple coders may be waiting and the correct one to wake is determined by the queue — not by which thread the OS happens to choose.

### Per-Dongle FIFO Queue

Each dongle maintains its own sorted linked list of `t_request` structs. Requests are allocated on each coder thread's stack (no malloc) and live exactly as long as the coder is waiting. Under FIFO, requests are appended to the tail. Under EDF, requests are inserted in deadline order with coder ID as a tiebreaker. The dongle mutex protects all queue operations, ensuring no two threads can enqueue or dequeue simultaneously.

### Monitor Thread

A dedicated monitor thread runs concurrently with all coder threads. It polls coder state every 0.5ms and sets `simulation_finished = true` under `simulation_lock` if any coder burns out. Coder threads check this flag at the top of their main loop, ensuring a clean and prompt shutdown across all threads.

---

## Resources

### Concurrency and Threading

- [POSIX Threads Programming — Lawrence Livermore National Laboratory](https://hpc-tutorials.llnl.gov/posix/)
- [The Little Book of Semaphores — Allen B. Downey](https://greenteapress.com/wp/semaphores/)
- [Dining Philosophers Problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Coffman Conditions — Wikipedia](https://en.wikipedia.org/wiki/Deadlock#Necessary_conditions)
- [Earliest Deadline First Scheduling — Wikipedia](https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling)

### AI Usage

Claude (Anthropic) was used throughout this project as a reasoning and implementation aid. Specifically:

- **FIFO scheduler design** — the per-dongle queue architecture, stack-allocated `t_request` structs, and the `lock_dongle_fifo` / `unlock_dongle_fifo` pattern were designed and debugged collaboratively with Claude.
- **EDF scheduler** — the sorted insertion logic in `enqueue_edf`, the deadline calculation, and the coder ID tiebreaker were implemented with Claude's guidance.
- **Deadlock analysis** — Claude helped trace and explain why the odd/even acquisition order prevents circular waits.
- **Bug diagnosis** — several concurrency bugs (missing `in_use` flag, uninitialized dongle fields, mutex nesting issues) were identified through conversation with Claude.
- **README** — this document was written with Claude's assistance based on the actual implementation.

Claude was used as an interactive tool to reason about correctness, not to generate code blindly. All implementation decisions were understood and validated by the project authors.
