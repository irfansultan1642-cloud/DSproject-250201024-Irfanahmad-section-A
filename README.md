# Stadium Seat Reservation and Occupancy Analysis System

<<<<<<< HEAD
## Project Overview
This project is a C++ based Stadium Seat Reservation and Occupancy Analysis System. It manages stadium events, seat reservations, cancellations, waiting lists, and occupancy statistics.

## Data Structures Used
1. Array
2. Singly Linked List
3. AVL Tree
4. Stack
5. Queue

## Main Features
- Add and display stadium events.
- Reserve seats for events.
- Search reservations.
- Cancel and update reservations.
- Check seat availability.
- Calculate occupancy statistics.
- Generate reservation datasets.
- Compare the performance of data structures.
- Manage cancelled reservations using a stack.
- Manage waiting-list requests using a queue.

## Technologies
- C++
- Object-Oriented Programming
- Data Structures and Algorithms

## Compilation and Execution

Compile using:
=======
## 1. Project Overview

The Stadium Seat Reservation and Occupancy Analysis System is a C++ project developed for the Data Structures course. It manages stadium events, seat reservations, cancellations, waiting lists, and occupancy statistics.

The project also compares the performance of different data structures when managing reservation records.

## 2. Problem Statement

Managing stadium seats manually can lead to duplicate reservations, difficulty tracking available seats, and inefficient record searching.

This system provides a structured solution for managing reservations and analyzing the performance of different data structures.

## 3. Data Structures Used

The project implements the following data structures:

1. **Array:** Stores reservation records.
2. **Singly Linked List:** Stores reservation records using dynamically linked nodes.
3. **AVL Tree:** Stores reservation records in a self-balancing binary search tree.
4. **Stack:** Maintains cancelled reservation IDs using LIFO.
5. **Queue:** Maintains waiting-list requests using FIFO.

## 4. Main Features

- Add and display stadium events.
- Reserve seats for events.
- Search reservation records.
- Cancel reservations.
- Update reservation information.
- Check seat availability.
- Calculate occupancy statistics.
- Generate reservation datasets.
- Compare data structure performance.
- Manage cancelled reservations using a stack.
- Manage waiting-list requests using a queue.
- Run performance benchmarks.

## 5. Technologies Used

- Programming Language: C++
- Compiler: GCC
- IDE: Visual Studio Code
- Concepts: Data Structures and Algorithms

## 6. Project Structure

```text
dsa-project/
├── src/
│   └── main.cpp
├── README.md
├── .gitignore
└── project.cpp
```

## 7. How to Compile and Run

Compile the project:
>>>>>>> 3e92c4c (Add README and gitignore)

```bash
g++ -std=c++11 src/main.cpp -o stadium
```

<<<<<<< HEAD
Run the program:

```bash
./stadium
```

## Project Objective
The main objective is to implement and compare different data structures for managing stadium seat reservations and analyzing their performance.

## Author
Irfan Ahmad

## Course
Data Structures – Fall 2026
=======
Run on Windows:

```bash
stadium.exe
```

## 8. Performance Analysis

The system compares Array, Singly Linked List, and AVL Tree using different dataset sizes, including:

- 10,000 records
- 25,000 records
- 50,000 records
- 100,000 records

The comparison focuses on execution time and estimated memory usage.

## 9. Project Objective

The main objective is to understand how different data structures perform when used in a real-world stadium reservation management system.

## 10. Author Information

**Student:** Irfan Ahmad

**Course:** Data Structures

**Semester:** Fall 2026
>>>>>>> 3e92c4c (Add README and gitignore)
