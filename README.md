# CPU Scheduling Simulator

## Description
A C++ program that simulates different CPU scheduling algorithms. It supports both trace and statistics modes.

## Scheduling Algorithms
1. FCFS (First Come First Served)
2. Round Robin (RR)
3. SPN (Shortest Process Next)
4. SRT (Shortest Remaining Time)
5. HRRN (Highest Response Ratio Next)
6. Feedback (FB-1)
7. Feedback with Exponential Quantum (FB-2i)
8. Aging

## Requirements
- C++ compiler (g++)
- C++11 or later

## Compilation
```bash
g++ -std=c++11 main.cpp p1.algo.c p2.algo.cpp -o scheduler
```

## Running
```bash
./scheduler
```

The program reads input from standard input.

## Input Format
```text
trace
1,2-4,3,8-1
20
3
A,0,5
B,2,3
C,4,2
```

- First line: `trace` or `stats`.
- Second line: Scheduling algorithm IDs. Parameters can be added using `-`, such as `2-4` for Round Robin with quantum 4.
- Third line: Simulation length.
- Fourth line: Number of processes.
- Remaining lines: Process name, arrival time, and service time or initial priority (for Aging).

## Output
- **Trace mode:** Displays a timeline showing when each process runs.
- **Stats mode:** Displays scheduling statistics. Aging displays its priority and execution information instead.
