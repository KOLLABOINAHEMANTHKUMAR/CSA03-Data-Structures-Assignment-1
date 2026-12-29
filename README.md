# CSA03 Data Structures — Assignment 1 (CO1)

**Saveetha School of Engineering, SIMATS** — Department of Computer Science and Engineering  
**Unit I:** Basics, Abstract Data Types (ADT), Arrays, Recursion, and Performance Analysis  
**Total Marks:** 50 (7 scenario-based questions × 12 tasks each)

---

## Environment & Compilation Details

- **Compiler:** `gcc.exe (tdm64-1) 4.9.2` (MinGW64)
- **Operating System:** Windows (64-bit, default stack ~2 MB)
- **Language Standard:** C99 (`-std=c99`)
- **Required Flags:** `-Wall -Wextra` (**0 warnings** across every build target)

> **Note:** On Windows, TDM-GCC 4.9.2 does not ship AddressSanitizer or Valgrind. For Q3 Task 10, leak verification was performed with a transparent `malloc/realloc/free` tracking wrapper (`-DTRACK_MEM`). On Linux/macOS, compile with `-fsanitize=address` or run under `valgrind --leak-check=full`.

---

## Repository Structure

| Folder / File | Contents |
|---|---|
| `Q1_Hostel_Mess_Billing/` | `mess.txt`, `q1_mess_billing.c`, `output_q1.txt` |
| `Q2_Hospital_OPD_Queue/` | `queue_spec.txt`, `queue.h`, `queue_array.c`, `queue_linked.c`, `driver.c`, `ops.txt`, outputs |
| `Q3_Text_Editor_Undo/` | `stack.h`, `stack.c`, `stack_linked.c`, `main.c`, `bad.c`, `bench_grow.c`, `Makefile`, `edits.txt`, outputs |
| `Q4_Smart_Campus/` | `campus.txt`, `q4_smart_campus.c`, `output_q4.txt` |
| `Q5_Cinema_Seats_Sparse/` | `seats.txt`, `waiting.txt`, `grid.txt`, `q5_cinema_sparse.c`, `output_q5.txt` |
| `Q6_Recursion_Backup/` | `tests.txt`, `q6_recursion.c`, `stack_depth.c`, `output_q6.txt`, `output_q6_depth.txt` |
| `Q7_Performance_Analysis/` | `q7_performance.c`, `output_q7.txt` |
| `screenshots/` | `q1_output.png` – `q7_output.png` (captured terminal output screenshots) |
| `reports/` | `CSA03_Q1_Report.pdf` – `CSA03_Q7_Report.pdf` + `CSA03_Assignment1_Complete_Report.pdf` |

---

## How to Compile & Run

```powershell
# Q1: Hostel Mess Billing
cd Q1_Hostel_Mess_Billing
gcc -std=c99 -Wall -Wextra -O2 q1_mess_billing.c -o q1_mess_billing.exe
.\q1_mess_billing.exe

# Q2: Hospital OPD Token Queue (swap queue_array.c <-> queue_linked.c)
cd ..\Q2_Hospital_OPD_Queue
gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=5 driver.c queue_array.c -o q2_array.exe
gcc -std=c99 -Wall -Wextra -O2 -DQUEUE_CAPACITY=5 driver.c queue_linked.c -o q2_linked.exe
.\q2_array.exe
.\q2_linked.exe

# Q3: Text Editor Undo History (separate compilation + diff + leak tracker)
cd ..\Q3_Text_Editor_Undo
gcc -std=c99 -Wall -Wextra -c stack.c -o stack.o
gcc -std=c99 -Wall -Wextra -c main.c -o main.o
gcc -std=c99 -Wall -Wextra stack.o main.o -o editor_array.exe
gcc -std=c99 -Wall -Wextra -c stack_linked.c -o stack_linked.o
gcc -std=c99 -Wall -Wextra stack_linked.o main.o -o editor_linked.exe
.\editor_array.exe
.\editor_linked.exe

# Q4: Smart Campus Data Structures
cd ..\Q4_Smart_Campus
gcc -std=c99 -Wall -Wextra -O2 q4_smart_campus.c -o q4_smart_campus.exe
.\q4_smart_campus.exe

# Q5: Cinema Seats & Sparse Fault Grid
cd ..\Q5_Cinema_Seats_Sparse
gcc -std=c99 -Wall -Wextra -O2 q5_cinema_sparse.c -o q5_cinema_sparse.exe
.\q5_cinema_sparse.exe

# Q6: Recursion & Backup Checks (+ stack depth test)
cd ..\Q6_Recursion_Backup
gcc -std=c99 -Wall -Wextra -O2 q6_recursion.c -o q6_recursion.exe
.\q6_recursion.exe
gcc -std=c99 -Wall -Wextra -O0 stack_depth.c -o depth_O0.exe
gcc -std=c99 -Wall -Wextra -O2 stack_depth.c -o depth_O2.exe

# Q7: Performance Analysis & Exam Result Lookup
cd ..\Q7_Performance_Analysis
gcc -std=c99 -Wall -Wextra -O2 q7_performance.c -o q7_performance.exe
.\q7_performance.exe
```

Or run the automated script:
```powershell
powershell -ExecutionPolicy Bypass -File .\run_all.ps1
```

---

## Key Verified Results Summary

| Question | Highlight from Real Execution |
|---|---|
| **Q1** | `sizeof(MealRecord) = 48` (1 B padding at offset 35); SoA bill computation **1.75×–2.60× faster** than AoS |
| **Q2** | 1,000 tokens: Circular Array **4,012 B** (6.60 ms / 1M pairs) vs Linked List **16,032 B** (40.00 ms) |
| **Q3** | 10,000 edits: 8,023 pushes − 5,937 pops = **2,086** verified; `fc` diff identical; 15 vs 10,000 reallocs |
| **Q4** | 1M traversal: Array **0.800 ms** vs Linked List **23.750 ms** (**29.69×** faster); `V=100, E=300` verified |
| **Q5** | 10/10 address checks exact; 4096×4096 row-major **13.20 ms** vs col-major **539.00 ms** (**40.83×**) |
| **Q6** | `Fib(35)`: Plain **29,860,703 calls** (126 ms) vs Memo **69 calls** (1 µs); `-O0` crashes, `-O2` TCO passes `10^6` |
| **Q7** | Doubling ratios: LS **2.18**, BS **1.27**, IS **3.95**; 50k/20k lookup: `qsort`+BS **6.00 ms** (**40.5×** faster than linear) |
