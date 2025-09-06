# Homework 1 - Threading and Dining Philosophers

## Question 1: Different Computer Architectures

### Hyper-threading
This is when one CPU core pretends to be two cores. The computer thinks there are more cores than there actually are. It helps when one program is waiting for something, the other can use the CPU. But it's not as good as having real extra cores.

### Multi-core  
This means having multiple real CPU cores on one chip. Each core can do different things at the same time. Like having 4 cores means 4 things can happen at once. This is better than hyper-threading because each core is real.

### Multiprocessor
This means having multiple separate CPUs in one computer. Each CPU can have multiple cores too. This gives the most power for running lots of programs at once. Usually found in big servers.

## Question 2: Dining Philosophers Problem

### What is the problem?
5 philosophers sit around a table. There are 5 chopsticks between them. Each philosopher needs 2 chopsticks to eat. The problem is how to make sure they don't get stuck waiting for each other.

### My Solutions

#### Part A: Basic Solution
Each philosopher tries to pick up their left chopstick first, then right chopstick. This can cause deadlock when everyone picks up their left chopstick and waits for the right one.

#### Part B: Fix Deadlock  
Made the last philosopher (number 4) pick up chopsticks in opposite order. This breaks the deadlock because not everyone is doing the same thing.

#### Part C: Fix Starvation
Used states to track if each philosopher is thinking, hungry, or eating. Before eating, check if neighbors are eating. This makes sure no one waits forever.

## How to Run the Code

### Compile:
```bash
gcc -pthread dining_philosophers.c -o dining_philosophers
```

### Run:
```bash
./dining_philosophers a    # Basic version (might get stuck)
./dining_philosophers b    # No deadlock version  
./dining_philosophers c    # No starvation version
```

### What you'll see:
The program prints what each philosopher is doing:
- "Philosopher X is thinking" 
- "Philosopher X is hungry"
- "Philosopher X is eating"
- "Philosopher X finished eating"

Each philosopher tries to eat 3 times.

## Notes

- Part A might hang forever (deadlock) - use Ctrl+C to stop it
- Part B should always finish
- Part C should finish and be fair to all philosophers
- You need a Linux/Mac computer or Windows with WSL
- Need gcc compiler with pthread support

## What I Learned

- Threads can get stuck waiting for each other (deadlock)
- Some threads might never get a turn (starvation)  
- Semaphores help control access to shared things
- Sometimes you need to break symmetry to avoid problems
- Tracking states helps prevent starvation