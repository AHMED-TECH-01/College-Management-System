# College Management System

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)]()

A console-based **College Management System** built with modern **C++17** and **Object-Oriented Programming**. It models day-to-day academic operations—students, faculty, course enrollments, academic records, and fee management—in one unified application.

**Repository:** [github.com/AHMED-TECH-01/College-Management-System](https://github.com/AHMED-TECH-01/College-Management-System)

---

## Highlights

| Module | What you can do |
|--------|-----------------|
| **Students** | Register, update, search, and manage student profiles |
| **Faculty** | Add faculty by department, qualification, and course fee |
| **Enrollments** | Book, cancel, and track course enrollments with priority |
| **Academic records** | Store grades, attendance notes, and academic history |
| **Fees** | Generate bills, apply scholarship strategies, process payments |
| **Reports** | Export statistics and data reports to text files |

---

## OOP Concepts Demonstrated

- **Encapsulation** — Private data with controlled accessors  
- **Inheritance** — `Person` → `Student`, `Faculty`  
- **Polymorphism** — Virtual `FeeStrategy` implementations  
- **Abstraction** — Pure virtual methods on base classes  
- **Composition** — `College` owns students, faculty, enrollments  
- **Singleton** — Single `College` instance for system state  
- **Templates** — Generic search across entity containers  
- **STL** — `vector`, `queue`, algorithms  
- **Exception handling** — Custom `CollegeException` hierarchy  
- **File I/O** — Persistent pipe-delimited data storage  

---

## Project Structure

```
College-Management-System/
├── include/
│   ├── Person.h
│   ├── Student.h
│   ├── Faculty.h
│   ├── Enrollment.h
│   ├── AcademicRecord.h
│   ├── Fee.h
│   └── College.h
├── src/
│   ├── Person.cpp
│   ├── Student.cpp
│   ├── Faculty.cpp
│   ├── Enrollment.cpp
│   ├── AcademicRecord.cpp
│   ├── Fee.cpp
│   ├── College.cpp
│   └── main.cpp
├── data/          # Created at runtime
├── reports/       # Created at runtime
├── Makefile
└── README.md
```

---

## Requirements

- **C++17** compiler (`g++`, `clang++`, or MSVC)  
- **Make** (optional, for `make` targets)  
- Terminal with ANSI escape support (for screen clearing)

---

## Build & Run

### Using Make (Linux / macOS / Git Bash on Windows)

```bash
git clone https://github.com/AHMED-TECH-01/College-Management-System.git
cd College-Management-System
make all
make run
```

### Manual compile (Windows / any OS)

```bash
g++ -std=c++17 -Wall -I./include -c src/*.cpp -o build/obj
# Or compile each file into build/ then link:
g++ build/*.o -o college.exe
./college.exe
```

### Quick one-liner

```bash
g++ -std=c++17 -Wall -I./include src/*.cpp -o college && ./college
```

---

## Main Menu

```
╔════════════════════════════════════════════════════════════╗
║          COLLEGE MANAGEMENT SYSTEM                         ║
╠════════════════════════════════════════════════════════════╣
║  1. Student Management                                     ║
║  2. Faculty Management                                   ║
║  3. Enrollment Management                                ║
║  4. Academic Records                                       ║
║  5. Fees & Payments                                      ║
║  6. Priority Enrollment                                  ║
║  7. Reports & Statistics                                   ║
║  8. Save Data                                              ║
║  9. Exit                                                   ║
╚════════════════════════════════════════════════════════════╝
```

Data is saved under `data/` when you choose **Save Data** or exit the program.

---

## Fee Strategies

| Strategy | Description |
|----------|-------------|
| `RegularFee` | Standard tuition — no discount |
| `ScholarshipFee` | 20% scholarship discount |
| `SeniorFee` | 30% discount (senior / special category) |
| `InsuranceFee` | Coverage-based calculation |
| `EmergencyFee` | Additional priority enrollment fee |

---

## Author

**[AHMED-TECH-01](https://github.com/AHMED-TECH-01)** — Ahmed Raza

---

## License

This project is open source and intended for **educational use**. Feel free to fork, learn from it, and contribute via pull requests.

---

<p align="center">
  <b>Built with C++17 & OOP principles</b><br>
  <sub>College Management System © 2026</sub>
</p>
