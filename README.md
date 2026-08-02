# POSIX Threads (Pthreads) Programming

## Overview

This repository contains solutions for a Linux-based practical assignment on **POSIX Threads (Pthreads)**. The programs demonstrate fundamental concepts of multithreaded programming, thread synchronization, and concurrent resource management using the C programming language.

All programs were developed, compiled, and tested in a Linux environment using the POSIX Threads library.

---

## Assignment Objectives

The repository demonstrates:

* Creating and managing multiple threads.
* Thread synchronization using `pthread_join()`.
* Preventing race conditions with POSIX mutexes.
* Coordinating producer and consumer threads using semaphores.
* Synchronizing threads with condition variables.
* Developing a multithreaded inventory management mini-project.

---

## Repository Structure

```text
.
├── q1.c      # Thread Creation and Management
├── q2a.c     # Race Condition (Without Mutex)
├── q2b.c     # Mutex Synchronization
├── q3.c      # Producer-Consumer Problem
├── q4.c      # Condition Variables
├── q5.c      # Multithreaded Inventory Management System
└── README.md
```

---

## Questions Covered

### Question 1 – Thread Creation and Management

* Create five worker threads.
* Display thread ID and task number.
* Pass arguments to threads.
* Synchronize thread completion using `pthread_join()`.

---

### Question 2 – Race Conditions and Mutex Synchronization

* Demonstrate race conditions.
* Protect shared data using POSIX mutexes.
* Compare synchronized and unsynchronized execution.

---

### Question 3 – Producer–Consumer Problem

* One producer thread.
* One consumer thread.
* Shared buffer of size 5.
* Synchronization using mutexes and semaphores.

---

### Question 4 – Thread Synchronization Using Condition Variables

* Four department worker threads.
* One reporting thread.
* Synchronization using condition variables.
* Final report generated only after all departments complete.

---

### Question 5 – Multithreaded Inventory Management System

* Four worker threads representing:

  * Electronics
  * Groceries
  * Clothing
  * Stationery
* Shared inventory protected with a mutex.
* Final synchronized inventory report.

---

## Requirements

* Linux Operating System
* GCC Compiler
* POSIX Threads (Pthreads)

---

## Compilation

Compile any program using:

```bash
gcc filename.c -o output -pthread
```

Example:

```bash
gcc q3.c -o q3 -pthread
```

---

## Running the Programs

```bash
./output
```

Example:

```bash
./q3
```

---

## Concepts Demonstrated

* Multithreading
* POSIX Threads (Pthreads)
* Thread Lifecycle
* Thread Synchronization
* Mutex Locks
* Semaphores
* Condition Variables
* Critical Sections
* Race Conditions
* Producer–Consumer Problem
* Shared Memory Management

---

## Learning Outcomes

Through this assignment, I gained practical experience in:

* Designing concurrent applications using POSIX Threads.
* Synchronizing threads to prevent race conditions.
* Managing shared resources safely using mutexes.
* Coordinating thread execution with semaphores and condition variables.
* Applying multithreading concepts to solve real-world synchronization problems.

---

## Author

**Symon O.**

---

## License

This repository is provided for educational purposes and may be used as a reference for learning POSIX Threads and multithreaded programming in C.
