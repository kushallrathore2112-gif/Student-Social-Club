# Student Club Membership & Event Budget

**Project ID:** P153  
**Domain:** College Administration  
**Difficulty:** Medium

## Description

This console application demonstrates object-oriented programming concepts for managing a college club and planning an event budget.

The `Club` class stores its members in a dynamically allocated array. It provides default, parameterized, copy, assignment, and destructor behavior. The copy constructor creates a deep copy, so modifying the event-plan copy does not change the original club.

## Features

- Creates clubs using a default or parameterized constructor
- Stores club members with names and ID numbers
- Dynamically expands the member array when it becomes full
- Creates an independent club copy using a copy constructor
- Demonstrates that changing the copy leaves the original unchanged
- Calculates the total and per-member event budget
- Prints constructor and destructor messages

## OOP Concepts

- Classes and objects
- Constructors and destructors
- Copy constructor
- Deep copy
- Dynamic memory allocation
- Array of objects
- Assignment operator

## Classes

### `Member`

Stores a member's name and ID.

### `Club`

Stores the club name and a dynamically allocated array of `Member` objects.

### `main`

Creates clubs, adds members, calculates budgets, demonstrates deep copying, and displays the results.

## Requirements

- A C++ compiler with C++17 support
- A terminal or command prompt

## Compile and Run

On macOS or Linux:

```bash
g++ -std=c++17 main.cpp -o main
./main
```

On Windows with MinGW:

```bash
g++ -std=c++17 main.cpp -o main.exe
main.exe
```

## Demonstration

The program displays:

- A default club
- A parameterized club with four members
- The club's current member list
- A per-member event budget
- An independent event-plan copy
- The original club after the copy is modified
- The event-plan copy after modification
- Constructor and destructor messages

The copy constructor allocates a new member array and copies each member into it. Changing the copy therefore does not modify the original club.
