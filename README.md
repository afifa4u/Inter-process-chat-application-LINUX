# Inter-Process Chat Application (Linux)

## 1. Project Overview

The Inter-Process Chat Application is a command-line-based messaging system developed using the C programming language in an Ubuntu Linux environment.

The application allows two independent chat instances, A and B, to communicate with each other. It demonstrates important Operating Systems concepts, particularly Inter-Process Communication (IPC), POSIX Message Queues, Shared Memory, Semaphores, and Multithreading.

The project demonstrates how separate processes can exchange messages, handle messages with different priorities, and maintain shared chat history using Linux system-level facilities.

## 2. Project Objectives

The main objectives of this project are:

- To understand Inter-Process Communication in Linux.
- To implement communication using POSIX Message Queues.
- To understand how message priorities work.
- To implement shared memory for storing chat history.
- To use semaphores for synchronizing access to shared resources.
- To implement multithreading for simultaneous message sending and receiving.
- To gain practical experience with Linux system calls and POSIX APIs.

## 3. Technologies and Tools Used

| Technology | Purpose |
|---|---|
| C | Main programming language |
| Ubuntu Linux | Development and execution environment |
| GCC | C compiler |
| POSIX Message Queues | Inter-process message communication |
| POSIX Shared Memory | Sharing chat history |
| POSIX Semaphores | Synchronization |
| Pthreads | Concurrent message receiving |

## 4. Operating Systems Concepts Implemented

### 4.1 Inter-Process Communication (IPC)

Inter-Process Communication allows independent processes to exchange information.

In this project, two chat instances communicate through POSIX Message Queues. Each instance can send and receive messages without directly accessing the other's memory.

### 4.2 POSIX Message Queues

POSIX Message Queues are used as the primary communication mechanism between the two chat instances.

The project uses the following POSIX functions:

- `mq_open()` – Opens or creates a message queue.
- `mq_send()` – Sends a message to a queue.
- `mq_receive()` – Receives a message from a queue.
- `mq_close()` – Closes a message queue descriptor.
- `mq_unlink()` – Removes a named message queue.

The application uses separate named queues:

- `/chat_queue_A`
- `/chat_queue_B`

Message priorities are also implemented. POSIX message queues allow messages to be received according to their priority rather than simply their arrival order.

### 4.3 Shared Memory

Shared memory is used to maintain a common chat history accessible to both chat instances.

The project uses the following functions:

- `shm_open()` – Creates or opens a shared memory object.
- `ftruncate()` – Sets the size of the shared memory object.
- `mmap()` – Maps shared memory into a process's address space.
- `munmap()` – Unmaps shared memory.
- `shm_unlink()` – Removes the shared memory object.

This allows both chat instances to access the same stored conversation history.

### 4.4 Semaphores and Synchronization

Since both chat instances can access shared memory, synchronization is necessary to prevent simultaneous modifications from interfering with each other.

A named POSIX semaphore, `/chat_history_semaphore`, is used to control access to the shared chat history.

This helps ensure that only one process modifies the shared history at a time.

### 4.5 Multithreading

The application uses POSIX threads (pthreads).

A separate receiver thread handles incoming messages while the main thread handles user input and outgoing messages.

This allows sending and receiving to happen concurrently instead of forcing the user to wait for one operation to finish before performing another.

## 5. Project Features

The application includes the following features:

- **Two-way communication:** Two chat instances can exchange messages.
- **Priority-based messaging:** Messages can be assigned different priorities.
- **Urgent messages:** The `/urgent` command sends an urgent message.
- **Broadcast messaging:** The `/all` command provides the broadcast messaging functionality.
- **Shared chat history:** The `/history` command displays stored conversation history.
- **Concurrent communication:** Messages can be received while the user is typing or sending messages.
- **Exit functionality:** The `/exit` command allows a chat instance to leave the application.

## 6. Project Structure

The project is divided into multiple source files to organize different responsibilities.

| File | Responsibility |
|---|---|
| `main.c` | Main application logic, user interface, chat commands, and receiver thread |
| `queue.c` | POSIX message queue operations, sending, receiving, and priorities |
| `shared_memory.c` | Creation and management of shared memory |
| `history.c` | Chat history management and semaphore synchronization |

## 7. Application Workflow

The general working of the application is as follows:

1. The user starts a chat instance, either A or B.
2. The application initializes the required IPC resources.
3. A receiver thread starts to continuously handle incoming messages.
4. The main thread accepts messages from the user.
5. Messages are sent through the appropriate POSIX message queue.
6. The receiving instance retrieves the messages through its receiver thread.
7. Messages are stored in shared memory as part of the chat history.
8. A named semaphore synchronizes access to the shared history.
9. Users can access previous messages using the `/history` command.
10. Users can terminate their chat instance using `/exit`.

## 8. Prerequisites

The following are required to compile and run the project:

- Ubuntu Linux or another compatible Linux environment.
- GCC compiler.
- POSIX message queue support.
- POSIX shared memory and semaphore support.
- Pthreads library.

Install the required build tools:

```bash
sudo apt update
sudo apt install build-essential
```

## 9. Compilation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/afifa4u/Inter-process-chat-application-LINUX.git
```

### Step 2: Enter the Project Directory

```bash
cd Inter-process-chat-application-LINUX
```

### Step 3: Compile the Application

```bash
gcc main.c queue.c shared_memory.c history.c -o chat -pthread -lrt
```

### Step 4: Run Chat Instance A

Open the first Ubuntu terminal:

```bash
./chat A
```

### Step 5: Run Chat Instance B

Open a second Ubuntu terminal, navigate to the same project directory, and execute:

```bash
./chat B
```

Both instances can now communicate with each other.

## 10. Available Chat Commands

| Command | Description |
|---|---|
| `/urgent` | Sends an urgent message |
| `/all` | Uses the broadcast messaging feature |
| `/history` | Displays stored chat history |
| `/exit` | Exits the chat application |

## 11. Learning Outcomes

Through this project, we gained practical experience with:

- Understanding the difference between processes and threads.
- Implementing IPC using POSIX message queues.
- Understanding message priorities.
- Sharing data between independent processes using shared memory.
- Preventing race conditions using semaphores.
- Using pthreads for concurrent execution.
- Working with Linux system calls and POSIX APIs.

## 12. Conclusion

The Inter-Process Chat Application demonstrates the practical implementation of several important Operating Systems concepts in a single application.

By combining POSIX Message Queues, Shared Memory, Semaphores, and Multithreading, the project provides an example of how independent processes can communicate, share information, and coordinate their activities in a Linux environment.

## 13. Group Members

| Name | Registration Number |
|---|---|
| [Member 1] | [Registration Number] |
| [Member 2] | [Registration Number] |
| [Member 3] | [Registration Number] |

## 14. Course Information

- **Course:** Operating Systems Lab
- **Project:** Group Project
- **Development Environment:** Ubuntu Linux
- **Submission Date:** 23 December 2026

## 15. Repository

GitHub Repository:

https://github.com/afifa4u/Inter-process-chat-application-LINUX# Inter-process-chat-application-LINUX
