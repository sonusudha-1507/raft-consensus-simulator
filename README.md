# Raft Consensus Simulator

A C++ implementation of the Raft consensus algorithm that simulates how distributed systems maintain consistency between multiple servers. The project demonstrates leader election, heartbeat communication, simulated RPC messaging, and node coordination in a fault-tolerant cluster.

The goal of this project was to understand how distributed databases and large-scale systems keep multiple machines synchronized even when failures occur.

---

## Overview

Raft is a consensus algorithm designed to make distributed systems easier to understand while providing strong consistency guarantees.

This project creates a simulated cluster of independent Raft nodes where each node runs concurrently and communicates with others through a simulated network layer.

The simulation demonstrates:

* electing a leader among multiple nodes
* maintaining cluster stability through heartbeats
* handling role transitions between follower, candidate, and leader
* coordinating nodes using RPC-style communication

---

## Features Implemented

### Leader Election

Each node starts as a follower and waits for communication from a leader. If no heartbeat is received within a randomized timeout, the node becomes a candidate and starts an election.

Implemented:

* randomized election timeout
* term-based voting system
* majority vote selection
* automatic leader assignment

---

### Heartbeat Mechanism

After a leader is elected, it periodically sends heartbeat messages to other nodes to maintain authority and prevent unnecessary elections.

Implemented using:

* background threads
* timed execution loops
* simulated AppendEntries RPC calls

---

### Simulated RPC Network

A lightweight network layer is implemented to represent communication between distributed nodes.

Supported communication:

* RequestVote RPC
* AppendEntries RPC
* node-to-node messaging

---

### Concurrent Node Execution

Each Raft node runs independently using C++ threads, closer to how real distributed services operate.

Concurrency concepts used:

* std::thread
* mutex synchronization
* shared resources protection

---

## System Architecture

```
                Client Request
                     |
                     v

                  Leader Node

             AppendEntries RPC

          /                    \

   Follower Node          Follower Node


```

Each server maintains:

```
Raft Node

├── Current Term
├── Node Role
│      ├── Follower
│      ├── Candidate
│      └── Leader
│
├── Vote State
├── Heartbeat Timer
└── Replicated Log
```

---

## Project Structure

```
raft-consensus-simulator/

├── include/
│   ├── RaftNode.hpp
│   └── NetworkSimulator.hpp
│
├── src/
│   ├── RaftNode.cpp
│   ├── NetworkSimulator.cpp
│   └── main.cpp
│
├── tests/
│
├── CMakeLists.txt
└── README.md
```

---

## Tech Stack

* C++17
* CMake
* Standard Template Library
* Multithreading
* Object-Oriented Programming

---

## Building the Project

Clone the repository:

```bash
git clone https://github.com/sonusudha-1507/raft-consensus-simulator.git

cd raft-consensus-simulator
```

Create build directory:

```bash
mkdir build
cd build
```

Generate build files:

```bash
cmake ..
```

Compile:

```bash
make
```

Run:

```bash
./RaftSimulation
```

---

## Example Output

```
Starting Raft cluster...

[Node 1] started election

[Node 0] voted for Node 1
[Node 2] voted for Node 1

==============================
NODE 1 ELECTED AS LEADER
==============================

Simulation Completed
```

The elected leader can change between executions because election timeouts are randomized.

---

## Challenges Faced

One of the main challenges was handling concurrent state changes between nodes. Since each node runs on a separate thread, multiple nodes can attempt elections at similar times, creating split-vote scenarios.

To handle this, randomized election timers and synchronized state updates were implemented to make leader selection more stable.

Another important challenge was separating the system into clean components instead of keeping the complete simulation in a single file. The final structure separates Raft logic, networking simulation, and execution control.

---

## Future Improvements

Possible extensions:

* persistent log storage
* complete log replication safety rules
* network delay simulation
* node crash and recovery testing
* snapshot mechanism
* real TCP/gRPC communication layer
* automated unit tests

---

## Learning Outcome

This project helped me understand the internal design behind distributed databases and coordination systems. Implementing Raft from scratch provided practical experience with concurrency, synchronization, and fault-tolerant system design.
