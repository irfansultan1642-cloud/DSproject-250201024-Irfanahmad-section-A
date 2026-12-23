# Stadium Seat Reservation and Occupancy Analysis System
### A Comparative Performance Study of Array, Singly Linked List, and AVL Tree

**Course:** Data Structures (Fall 2026)  
**University:** Institute of Space Technology (IST)  
**Student:** Irfan Ahmad (`250201024`, Section A)

---

## Project Overview

This C++ semester project implements a **Stadium Seat Reservation and Occupancy Analysis System** using **five data structures built completely from scratch** (without STL container replacements). Every reservation record is stored across an **Unsorted Array**, a **Singly Linked List**, and an **AVL Tree** simultaneously so their insertion, lookup, status-update, and memory performance can be compared under identical workloads up to **100,000 records**.

---

## Data Structures Implemented (From Scratch)

1. **Unsorted Array (`Array`):** Static contiguous storage (`MAX_RECORDS = 100,000`) with O(1) append and O(n) linear search.
2. **Singly Linked List (`LinkedList`):** Dynamic node-based list with O(1) insertion and O(n) pointer-traversal search.
3. **AVL Tree (`AVL`):** Height-balanced Binary Search Tree keyed by `Reservation ID` with automatic rotations, guaranteeing \(O(\log n)\) search and update operations.
4. **Stack (`Stack`):** LIFO structure recording cancelled reservation IDs for instant recent-cancellation inspection.
5. **Queue (`Queue`):** FIFO structure managing seat waiting-list requests fairly.

---

## Repository Structure

```text
DSproject-250201024-Irfanahmad-section-A/
├── src/
│   └── main.cpp                  # Complete interactive CLI system & benchmark engine
├── data_scripts/
│   ├── csv_analyzer.cpp          # C++ utility to summarize benchmark CSV logs & generate sample data
│   └── sample_dataset_1000.csv   # Sample 1,000-record stadium reservation dataset
├── benchmarks/
│   ├── benchmark_results.csv     # Exported empirical timing & memory logs (10k–100k records)
│   └── README.md                 # Benchmark methodology, CSV schema & results summary
├── report/
│   └── project_report.md         # Full theoretical & empirical analysis report
├── .gitignore                    # Ignores compiled binaries (.exe, .obj) and local IDE files
└── README.md                     # Project overview and build/run instructions
```

---

## How to Compile & Run (Windows / PowerShell)

### 1. Run the Main Interactive Reservation & Benchmark System
```powershell
g++ -O2 -std=c++17 src/main.cpp -o src/main.exe
./src/main.exe
```
- Use Options **1–10** and **12–13** to manage stadium events, reserve/search/cancel seats, inspect the Cancelled Stack and Waiting-List Queue, or generate up to 100,000 records.
- Select **Option 11 (`Run Benchmarks`)** to execute automated stress tests (`10,000`, `25,000`, `50,000`, and `100,000` records with `10,000` mixed operations per structure) and automatically export **`benchmarks/benchmark_results.csv`**.

### 2. Run the C++ Benchmark CSV Analyzer
```powershell
g++ -O2 -std=c++17 data_scripts/csv_analyzer.cpp -o data_scripts/csv_analyzer.exe
./data_scripts/csv_analyzer.exe
```

---

## Key Empirical Findings (100,000 Records, 10,000 Mixed Operations)

| Structure | Build Time ($\mu\text{s}$) | 10,000 Mixed Ops ($\mu\text{s}$) | Estimated Memory (KB) |
| :--- | :---: | :---: | :---: |
| **Unsorted Array** | 454,552 | 2,923,868 | 10,546.90 |
| **Singly Linked List** | 400,051 | 14,030,213 | 10,937.50 |
| **AVL Tree** | 428,444 | **7,552** | 11,718.80 |

Full analysis and complexity comparisons are available in [`report/project_report.md`](report/project_report.md) and [`benchmarks/README.md`](benchmarks/README.md).
