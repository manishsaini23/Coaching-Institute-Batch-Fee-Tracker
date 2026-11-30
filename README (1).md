# P149 – Coaching Institute Batch & Fee Tracker

## Project overview
A console-based C++ application for managing coaching batches, student admissions and course-fee payments. It demonstrates classes and objects, constructors, vectors (array-like object collections), static data members, file handling and exception handling.

## Features
1. Create and manage the sample batches: **C++**, **Python** and **DSA**.
2. Admit students into a selected batch.
3. Track the institute-wide total enrolment count using the static member `Batch::totalEnrolments`.
4. Reject a full batch and duplicate student IDs using exceptions.
5. Record each admission and fee payment by appending a record to `admissions.txt`.
6. Display batch-wise student and fee reports.
7. Display students who still have pending fees.

## Files
- `main.cpp` – complete C++ source code.
- `admissions.txt` – created automatically in the program's current working directory when the first admission or payment is recorded.

## Requirements
- A C++ compiler supporting **C++11 or later** (GCC, MinGW, or Clang).
- Terminal / command prompt.

## Compile and run

### Windows (MinGW)
```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o tracker.exe
tracker.exe
```

### Linux / macOS
```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o tracker
./tracker
```

## Menu
```text
1. Student admission
2. Fee payment
3. List batches
4. Batch-wise report
5. Pending-fee report
0. Exit
```

## How to test
1. Run the program and choose **1**.
2. Select a batch exactly as listed (for example, `C++`).
3. Enter a student ID, name and total course fee.
4. Choose **2** and enter that student's ID and a payment amount.
5. Choose **4** to view the batch-wise report.
6. Choose **5** to view pending fees.
7. Try admitting more students than a batch's capacity to see the full-batch exception.
8. Try reusing a student ID to see the duplicate-enrolment exception.

The sample capacities are C++ = 2, Python = 3 and DSA = 2. You can change them in the `Institute` constructor.

## File format
The application opens `admissions.txt` in append mode (`ios::app`). Example records:

```text
ADMISSION,101,Aarav,C++,12000.00,0.00
PAYMENT,101,Aarav,C++,3000.00
```

Each run appends new records rather than overwriting the file.

## Important note / current limitation
This beginner version keeps the active student and payment balances in memory while the program is running. The text file is an append-only activity log; existing records are **not loaded back** when the application restarts. Therefore, the reports show admissions made during the current run. A future version can parse `admissions.txt` at startup to restore records and calculate balances across runs.

## OOP concepts used
- **Classes and objects:** `Student`, `Batch`, `Institute`
- **Constructors:** initialize students and batches
- **Static member:** `Batch::totalEnrolments` counts successful admissions across all batches
- **Collection of objects:** `vector<Student>` inside each batch and `vector<Batch>` inside the institute
- **Exception handling:** `throw`, `try`, and `catch`
- **File handling:** `ofstream` with `ios::app` to append admission/payment records
