# 🔄 SyncReduce: OS-Level MapReduce Framework

SyncReduce is an educational simulation of the MapReduce parallel processing framework, implemented in C++ using core Operating System concepts. It demonstrates how complex data processing tasks can be decomposed, parallelized, and synchronized using industry-standard OS primitives.

---

## 🛠️ OS Concepts & Implementation

This project serves as a practical implementation of several advanced OS topics:

- **Map Phase (Multi-threading)**: Utilizes `POSIX threads (pthreads)` to process input strings in parallel. Each thread tokenizes data chunks and produces intermediate key-value pairs.
- **Shuffle Phase (Synchronization)**: Ensures thread safety and data integrity using `Mutexes` and `Semaphores`. Intermediate pairs are grouped by unique keys in a synchronized shared memory structure.
- **Reduce Phase (Multi-processing)**: Uses `fork()` to create worker processes for each unique key. Each process performs local aggregation and communicates results back via `Anonymous Pipes`.
- **Inter-Process Communication (IPC)**: A `Named Pipe (FIFO)` acts as the primary data gateway between the external producer and the MapReduce engine.

---

## 🏗️ Project Structure

```bash
├── docs/               # Technical documentation & Activity diagrams
│   └── documentations.docx
├── src/                # Core C++ source code
│   ├── producer.cpp    # Data source simulation (FIFO Writer)
│   └── mapreduce.cpp   # Main MapReduce engine (FIFO Reader)
├── .gitignore          # Git exclusion rules
├── Makefile            # Build configuration
└── README.md           # Project documentation
```

---

## 🚀 Getting Started

### 1. Prerequisites
- Linux environment (or WSL/macOS with `pthread` support).
- GCC compiler (`g++`).

### 2. Compilation
```bash
# Build both producer and mapreduce engine
make
```

### 3. Execution
1.  **Open two terminals.**
2.  In **Terminal A**, start the MapReduce engine:
    ```bash
    ./mapreduce
    ```
3.  In **Terminal B**, start the producer:
    ```bash
    ./producer
    ```
4.  Type strings into the producer (e.g., `"pizza burger pasta pasta pizza"`) and watch the engine process them in real-time. Type `exit` to finish.

---

## 📄 Deliverables
- **Code**: Complete C++ implementation of MapReduce.
- **Reports**: Detailed activity diagrams and code explanations in `docs/`.
- **Test Cases**: Verified patterns for word counting and synchronization.

---

## 📄 License
This project is licensed under the MIT License.
