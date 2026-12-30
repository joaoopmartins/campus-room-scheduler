# Campus Agenda

A console-based room scheduling application developed in C.

The project was created as the second practical assignment for the Algorithms and Data Structures curricular unit. It uses abstract data types, pointers and singly linked lists to manage events scheduled in campus rooms.

## Academic Context

The assignment was developed during the first year of the Computer Engineering degree.

- **Course:** Computer Engineering
- **Curricular Unit:** Algorithms and Data Structures (AED)
- **Academic Year:** 2024/2025
- **Project:** 2nd Project - Agenda

## Overview

Campus Agenda reads an existing schedule and a file of proposed events. It registers events when a room is available and the requested time does not overlap another event in that room.

An interactive command interface allows users to register, delete and list events. On exit, the application writes the updated schedule to the original agenda file supplied on the command line.

## Technologies

| Technology | Purpose |
|---|---|
| C (C11) | Application development |
| Make | Command-line compilation |
| Git | Version control |

## Features

- Load an existing schedule and proposed events from text files.
- Register events while enforcing room capacity and time conflicts.
- Delete an event using a room and an instant within its duration.
- Delete events starting on or before a specified date.
- List events by room, date, date range or number of results.
- Sort global results by start time and then room name.
- Save the updated schedule in the original file format.
- Release dynamically allocated events, lists and rooms on exit.

## Screenshots

### Event Listing
![Event Listing](docs/images/event-list.png)

### Event Registration
![Event Registration](docs/images/event-registration.png)

## Console Interface

The application accepts commands in Portuguese abbreviations defined by the assignment.

| Command | Example | Function |
|---|---|---|
| `r` | `r 2025 07 07 08 00 60 E1 : Aula : Ana` | Register an event |
| `d` | `d 2025 07 07 08 30 E1` | Delete the event active in the room at that instant |
| `do` | `do 2025 07 07` | Delete events through the specified date |
| `lr` | `lr E1` | List a room's events |
| `lrd` | `lrd E1 2025 07 07` | List a room's events on a date |
| `ln` | `ln 5` | List the first five events |
| `lnd` | `lnd 5 2025 07 07` | List the first five events from a date |
| `lad` | `lad 2025 07 07` | List events on a date |
| `lbd` | `lbd 2025 07 07 2025 07 10` | List events within an inclusive date range |
| `exit` | `exit` | Save the schedule and exit |

A successful registration prints `REGISTADO`. A conflicting event prints `ERRO SOBREPOSICAO`. A request for an unavailable room slot prints `ERRO SALA`.

## Data Structures and Abstract Data Types

The implementation follows the assignment's abstract data type approach. Each module exposes operations through a header and keeps its structure definition in the corresponding source file.

| Module | Responsibility |
|---|---|
| Date | Stores dates and times, compares them and adds durations across calendar boundaries |
| Event | Owns an event's start date and text fields, and checks for overlap |
| List | Implements singly linked nodes and pointer operations |
| ListEvents | Maintains an ordered event list with head and tail pointers |
| Room | Owns a room name and its event list |
| Agenda | Owns the room array and manages registration, ordering and file persistence |
| Command | Parses and executes interactive commands |
| Utils | Provides string copying and trimming helpers |

The agenda owns its rooms. Each room owns its list, and each list node owns an event. Temporary arrays used for global ordering reference existing events without taking ownership.

## Architecture

```mermaid
flowchart TD
    U["User"] --> C["Command interface"]
    C --> A["Agenda"]
    A --> R["Rooms"]
    R --> L["Event lists"]
    L --> E["Events"]
    E --> D["Dates"]
```

## Project Structure

```text
agenda-aed/
├── docs/
│   └── images/
│       ├── event-list.png
│       └── event-registration.png
├── include/
│   ├── agenda.h
│   ├── command.h
│   ├── date.h
│   ├── event.h
│   ├── list.h
│   ├── listEvents.h
│   ├── room.h
│   └── utils.h
├── src/
│   ├── agenda.c
│   ├── command.c
│   ├── date.c
│   ├── event.c
│   ├── list.c
│   ├── listEvents.c
│   ├── main.c
│   ├── room.c
│   └── utils.c
├── examples/
│   ├── agenda.txt
│   └── eventos.txt
├── .gitignore
├── Makefile
└── README.md
```

### Directory Responsibilities

| Directory | Purpose |
|---|---|
| `include/` | Public interfaces and type declarations |
| `src/` | C implementations and application entry point |
| `examples/` | Sample schedule and proposed events |
| `docs/images/` | Screenshots used in the README |

## Requirements

- A C11-compatible compiler such as GCC or Clang
- Make for command-line builds on Linux or macOS
- Git for cloning the repository

## Quick Start

### 1. Clone the Repository

Clone the repository from GitHub and open a terminal in the project directory.

### 2. Build the Application

From the project directory, run

```bash
make
```


### 3. Run the Application

The application requires two file paths, with the schedule first and proposed events second.

Copy the example schedule before running to preserve the original example.

```bash
cp examples/agenda.txt /tmp/minha-agenda.txt
./build/agendaAED /tmp/minha-agenda.txt examples/eventos.txt
```


### 4. Enter Commands

For example, enter `ln 5` to list the first five events or `exit` to save and close the application.

## File Format

The schedule starts with the event count and maximum number of rooms.

```text
2 2
2025 05 22 11 00 120 1.08 : AED : Luis Baptista
2025 05 22 12 00 60 2.14 : Aula : Ana
```

The proposed events file starts with the number of events and has no room count.

```text
1
2025 05 22 14 30 120 2.14 : Reuniao : Luis Baptista
```

Each event contains the year, month, day, hour, minute and duration in minutes, followed by the room, event name and responsible person separated by colons.

## Scheduling Rules

- Events occupy the room from their start time up to, but excluding, their end time.
- An event may start exactly when another event ends.
- Events can extend across midnight, month and year boundaries.
- The room limit comes from the schedule header.
- Global listings and saved events are ordered by start time, then by room name.

## Data Storage

The application holds the schedule in memory while running. The updated schedule is written to the first file supplied on the command line when the session ends.

The proposed events file is read again on every run. Use an empty file containing `0` on its first line when you only want to inspect or edit an existing schedule.

## Troubleshooting

### Compiler Not Found

Install a C compiler and verify that `cc --version` or `gcc --version` runs in the terminal.

### Build Failure

Clean the build directory and rebuild.

```bash
make clean
make
```

### File Not Found

Check both paths passed to the executable. Paths containing spaces should be enclosed in quotes.

### Event Rejected

Check the room name, requested date, duration and existing events. A new room can only be created while capacity remains.

## Project Status

The application implements the interactive commands and file-based scheduling workflow required by the assignment. It is intended for educational use and operates as a single-user console application.

## Author

João Martins

Computer Engineering Student
