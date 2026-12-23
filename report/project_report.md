# Stadium Seat Reservation and Occupancy Analysis System
## A Comparative Performance Study of Array, Singly Linked List, and AVL Tree

**Course:** Data Structures (Fall 2026)  
**Institution:** Institute of Space Technology (IST)  
**Student:** Irfan Ahmad (`250201024` — Section A)  
**Repository:** [DSproject-250201024-Irfanahmad-section-A](https://github.com)

---

## 1. Executive Summary & Problem Statement

High-demand stadium ticketing systems require fast seat reservation, real-time availability checks, instant cancellation handling, and fair waiting-list management across tens of thousands of bookings. Choosing an inefficient underlying data structure causes severe latency bottlenecks as ticket volume grows.

This project implements a **Stadium Seat Reservation and Occupancy Analysis System** in C++ using custom data structures built completely from scratch (without STL container replacements). Every reservation is synchronized across three primary structures—an **Unsorted Array**, a **Singly Linked List**, and an **AVL Tree**—while auxiliary operations are powered by a **Stack** (cancelled reservation history) and a **Queue** (FIFO waiting list). The system includes an interactive CLI and an automated stress-benchmarking suite that tests up to **100,000 records** and exports CSV timing and memory logs.

---

## 2. System Architecture & Data Structures Implemented

### 2.1 Core Domain Models
- **`Event`:** Stores `id`, `seats` (capacity), and `name`.
- **`Reservation`:** Stores `id` (starting at `1001`), `eventID`, `price`, `eventName`, `seat` (`S1`, `S2`, ...), `section`, and `status` (`"Reserved"`, `"Cancelled"`, or `"Checked"`).

### 2.2 Five Custom Data Structures (From Scratch)
1. **Unsorted Array (`class Array`):**
   - Stores `Reservation` objects in a contiguous static buffer (`MAX_RECORDS = 100000`).
   - Supports O(1) amortized append at `count` and O(n) linear scan for search and status updates.
2. **Singly Linked List (`class LinkedList`):**
   - Dynamically allocates `ListNode` objects linked via `next` pointers.
   - Supports O(1) insertion and O(n) pointer-traversal lookup, incurring non-contiguous heap memory overhead and CPU cache misses.
3. **AVL Tree (`class AVL`):**
   - Self-balancing Binary Search Tree keyed by `Reservation.id` (`TreeNode` with `left`, `right`, and `height`).
   - Enforces balance factor \(\vert{}h_L - h_R\vert{} \le 1\) after every insertion using LL, RR, LR, and RL rotations, guaranteeing \(O(\log n)\) worst-case search and update time.
4. **Stack (`class Stack`):**
   - LIFO structure tracking cancelled reservation IDs so administrators can inspect the most recently cancelled tickets first (O(1) `push` and `pop`).
5. **Queue (`class Queue`):**
   - FIFO structure storing waiting-list requests (`eventID` and `seat`) to ensure fair first-come, first-served allocation (O(1) `enqueue` and `dequeue`).

---

## 3. Theoretical Time & Space Complexity Analysis

| Operation | Unsorted Array | Singly Linked List | AVL Tree (Balanced BST) | Stack / Queue (Auxiliary) |
| :--- | :---: | :---: | :---: | :---: |
| **Insert Record** | O(1) | O(1) | \(O(\log n)\) | O(1) (`push` / `enqueue`) |
| **Search by ID** | O(n) | O(n) | \(O(\log n)\) | O(1) (`top` / `front`) |
| **Update / Logical Cancel** | O(n) | O(n) | \(O(\log n)\) | O(1) (`pop` / `dequeue`) |
| **Seat Availability Check** | O(n) | O(n) | O(n) *(by event/seat)* | N/A |
| **Auxiliary Space** | O(n) contiguous | O(n) + 1 ptr/node | O(n) + 2 ptrs + height | O(k) active items |

---

## 4. Empirical Performance Evaluation

### 4.1 Experimental Setup
- **Language & Compiler:** C++17 compiled with `g++ -O2` on Windows 11.
- **Workloads Tested:** \(N \in \{10,000,\; 25,000,\; 50,000,\; 100,000\}\) structured reservation records.
- **Mixed Stress Workload:** `10,000` deterministic search and status-update operations per structure (`id = 1 + ((op * 7919) % N)`), mutating status on 50% of hits.
- **Raw Log File:** Exported directly to [`benchmarks/benchmark_results.csv`](../benchmarks/benchmark_results.csv).

### 4.2 Empirical Results Table

| Dataset Size (N) | Structure | Build Time (μs) | 10,000 Mixed Ops (μs) | Speedup vs. Linked List | Estimated Memory (KB) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **10,000** | Array | 49,028 | 72,557 | 5.05× | 1,054.69 |
| **10,000** | Linked List | 49,540 | 366,439 | 1.00× | 1,093.75 |
| **10,000** | **AVL Tree** | 49,142 | **4,001** | **91.59×** | 1,171.88 |
| **25,000** | Array | 119,615 | 201,425 | 7.65× | 2,636.72 |
| **25,000** | Linked List | 100,589 | 1,541,492 | 1.00× | 2,734.38 |
| **25,000** | **AVL Tree** | 158,941 | **5,001** | **308.24×** | 2,929.69 |
| **50,000** | Array | 233,065 | 739,094 | 5.86× | 5,273.44 |
| **50,000** | Linked List | 224,134 | 4,328,949 | 1.00× | 5,468.75 |
| **50,000** | **AVL Tree** | 260,795 | **8,001** | **541.05×** | 5,859.38 |
| **100,000** | Array | 454,552 | 2,923,868 | 4.80× | 10,546.90 |
| **100,000** | Linked List | 400,051 | 14,030,213 | 1.00× | 10,937.50 |
| **100,000** | **AVL Tree** | 428,444 | **7,552** | **1,857.81×** | 11,718.80 |

### 4.3 Empirical Growth Visualization (10,000 Mixed Operations Time)

```text
100,000 Records — 10,000 Mixed Search/Update Operations (Lower is Better)
---------------------------------------------------------------------------
AVL Tree    | █ (7,552 us  ~  0.008 sec)
Array       | ██████████ (2,923,868 us  ~  2.92 sec)
Linked List | ████████████████████████████████████████████████ (14,030,213 us  ~  14.03 sec)
```

```text
Scaling Trend Across Dataset Sizes (Mixed Operations Time in microseconds)
---------------------------------------------------------------------------
N =  10,000 : AVL [4,001]     | Array [72,557]      | List [366,439]
N =  25,000 : AVL [5,001]     | Array [201,425]     | List [1,541,492]
N =  50,000 : AVL [8,001]     | Array [739,094]     | List [4,328,949]
N = 100,000 : AVL [7,552]     | Array [2,923,868]   | List [14,030,213]
```

---

## 5. Discussion of Trade-Offs & Limitations

1. **Search vs. Insertion Trade-Off:**
   - Unsorted Array and Singly Linked List achieve fast $O(1)$ insertion because they do not maintain sorted order. However, every lookup degrades linearly ($O(n)$).
   - AVL Tree spends slightly more time during insertion to maintain height balance via rotations, yet pays this back massively during queries—completing 10,000 operations at $N=100,000$ in **7.55 ms** compared to **14.03 seconds** for Linked List.
2. **Cache Locality (Array vs. Linked List):**
   - Although both Array and Linked List have $O(n)$ search complexity, the Array is **$4.8\times$ faster** than the Linked List at $N=100,000$ ($2.92\text{ s}$ vs. $14.03\text{ s}$) because contiguous memory layout leverages CPU L1/L2 cache lines, whereas Linked List suffers pointer-chasing cache misses.
3. **Logical Cancellation Strategy:**
   - Cancelling a reservation updates its `status` to `"Cancelled"` and pushes its ID onto the `Stack` rather than physically deleting nodes across all three structures. This preserves historical auditability while keeping cancellation lookup time identical to search time.
4. **Honest Measurement Limitations:**
   - `EstimatedMemory_KB` measures base `sizeof` struct/node footprints (`Reservation`, `ListNode`, `TreeNode`) and does not capture internal dynamic heap buffers owned by `std::string` fields (`eventName`, `seat`, `section`, `status`) or OS heap allocator padding.

---

## 6. Conclusion

For small datasets ($N < 1,000$), an Unsorted Array offers minimal code complexity and strong cache locality. However, for real-world stadium reservation workloads exceeding **50,000–100,000 records**, the **AVL Tree** is overwhelmingly superior—delivering near-constant sub-10ms latency for 10,000 mixed operations with only a ~11% structural memory overhead compared to a static Array.
