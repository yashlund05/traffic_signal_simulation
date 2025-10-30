# Multi-Level Traffic Signal Simulation System (C)

## Overview
This project simulates a smart traffic signal controller for a multi-lane intersection.
It uses **Linked Lists**, **Queues** (linked-list implementation), and **Stacks** to demonstrate
core Data Structures concepts as per the course syllabus.

- Language: C (ISO C99 compatible)
- Intended to be compiled with `gcc` or opened in Code::Blocks (add the .c files to a new project).
- Files include: `main.c`, modular headers and sources for queue, stack, lane management, and utilities.

## Features
- Dynamic lanes using a linked list of lanes (add/remove lane at runtime).
- Each lane has a queue of vehicles (linked-list queue).
- Round-robin signal scheduling among lanes; configurable green time per lane.
- Vehicle arrival simulation (random or user-controlled).
- Event History stack for undo/rollback of the last major event (e.g., last signal switch or vehicle processed).
- Statistics: average waiting time, total throughput, max queue length per lane.
- Menu-driven console interface.

## How to build (Code::Blocks or GCC)
### Using GCC (Linux / WSL / MinGW)
```bash
gcc -std=c99 -O2 -o traffic_sim main.c queue.c lane.c stack.c utils.c
./traffic_sim
```
### Using Code::Blocks
- Create a new Console C project.
- Add the `.c` and `.h` files from this folder to the project.
- Build and run.

## Files
- `main.c` - program driver and menu.
- `queue.h/c` - linked-list queue implementation for vehicles.
- `lane.h/c` - lane and lane-list management.
- `stack.h/c` - simple stack for events.
- `utils.h/c` - helper functions and statistics.
- `Makefile` - simple build script (for convenience).

## Notes for submission / extension
- Add features (emergency vehicle handling, persistence, visualization) as bonuses.
- The code contains comments to help graders follow where stacks/queues/linked lists are used.

Enjoy — if you want, I can expand features or prepare a short report or flowchart for submission.
