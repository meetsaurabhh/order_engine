# Low-Latency Multi-Threaded Order Matching Engine (C++)

A real-time TCP-based order matching engine that simulates the core internal mechanics of a financial exchange. This project focuses on deterministic price-time priority matching, concurrent order ingestion, and low-latency system design.

---

## Overview

This project implements the backend engine of an exchange — not a trading UI, but the system responsible for matching buyers and sellers.

It supports:

- Real-time TCP order ingestion
- Multi-client concurrent connections
- Deterministic price-time priority matching
- Partial fills
- Microsecond-level latency measurement
- Rolling moving average trade signal

The objective was to build a realistic exchange-style architecture with emphasis on concurrency control, deterministic execution, and performance visibility.

---

## System Architecture

High-level flow:

Client(s)  
→ TCP Server (Order Gateway)  
→ ThreadSafeQueue (Producer–Consumer)  
→ Matching Engine (Single Threaded)  
→ OrderBook (Buy/Sell Heaps)  
→ Trade Execution + Signal Generation  

---

## Core Components

### 1. TCP Order Gateway

- Built using POSIX BSD sockets
- Listens on port `9000`
- Handles multiple concurrent clients
- Each client connection runs in a separate thread
- Accepts orders in plain-text format:

```
BUY 105 10
SELL 100 5
```

---

### 2. Thread-Safe Ingestion Pipeline

Generic blocking queue implemented using:

- `std::mutex`
- `std::condition_variable`
- RAII locking (`std::lock_guard`, `std::unique_lock`)
- Producer–Consumer pattern
- Poison-pill shutdown mechanism

Ensures safe multi-producer ingestion without busy-waiting.

---

### 3. Matching Engine

- Dedicated single-threaded matching core
- Deterministic execution
- Serial access to order book
- No shared-state race conditions

The matching engine continuously consumes orders from the ingestion queue and applies price-time priority logic.

---

### 4. Order Book

- BUY side → max-heap (`std::priority_queue`)
- SELL side → min-heap
- Custom comparators enforce:
  - Higher BUY price priority
  - Lower SELL price priority
  - Earlier timestamp priority

Supports:

- Full matches
- Partial fills
- Quantity reconciliation
- Reinsertion of remaining orders

---

### 5. Latency Instrumentation

Each order stores a timestamp using:

```
std::chrono::high_resolution_clock
```

Execution latency is calculated in microseconds and printed during trade execution.

This simulates low-latency performance tracking used in trading systems.

---

### 6. Real-Time Trade Signal

- Maintains rolling window of recent trade prices
- Computes moving average
- Generates simple bullish/bearish signals

Demonstrates integration of matching logic with streaming analytics.

---

## Project Structure

```
order_engine/
│
├── main.cpp
├── Server.h
├── ThreadSafeQueue.h
├── Order.h
├── OrderBook.h
```

---

## Build Instructions

### Requirements

- macOS or Linux
- g++ with C++17 support
- POSIX socket support

### Compile

```
g++ -std=c++17 main.cpp -pthread -o exchange
```

### Run

```
./exchange
```

The server will start listening on port `9000`.

---

## Testing with Netcat

Open another terminal:

```
nc localhost 9000
```

Send orders:

```
BUY 105 10
SELL 100 10
```

Trades will execute in the server terminal.

Multiple clients can connect simultaneously.

---
