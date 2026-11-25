# 🎮 Video Game Store Management System 

A menu-driven C++ console application that manages video game inventory, customer accounts, and orders using Object-Oriented Programming (OOP), custom linked lists, and file handling.

---

## 📋 Table of Contents

- [Environment Setup]
- [Project Structure]
- [5-Member Parallel Work Split]
- [Git Workflow & Branching Rules]
- [Submission Checklist]

---

## 🛠️ Environment Setup

To ensure everyone compiles and runs the code identically without environment issues, follow these steps:

### 1. Required Tools

- **Compiler:** MinGW-w64 (`g++` supporting C++11 or higher)
- **Editor:** VS Code (with the official _C/C++_ extension) or Code::Blocks
- **Version Control:** Git

### 2. Clone the Repository

Open your terminal / Git Bash and run:

```bash
git clone https://github.com/eyad-salem/Video-Game-Store-Project.git
cd Video-Game-Store-Project
```

### 3. Build & Run Locally

Because we split the project into separate header (`.h`) and source (`.cpp`) files, compile all `.cpp` files together from the project root:

```bash
g++ -std=c++11 src/*.cpp -o game_store
./game_store        # Linux/Mac
game_store.exe      # Windows
```

---

## 📁 Project Structure

Keeping files modular allows all 5 members to work simultaneously without editing the same files:

```text
Video-Game-Store-Project/
├── data/                   # Max 4 data files allowed by spec
│   ├── products.txt
│   ├── customers.txt
│   ├── orders.txt
│   └── admins.txt
├── src/
│   ├── main.cpp            # Entry point & main menu routing
│   ├── Product.hpp / .cpp    # Product node, linked list & platform/category features
│   ├── Customer.hpp / .cpp   # Customer node, linked list, auth & shopping logic
│   ├── Order.hpp / .cpp      # Order node, linked list, receipts & returns
│   ├── Admin.hpp / .cpp      # Admin node, linked list, reports & inventory control
│   └── FileManager.hpp /.cpp  # File loading, saving & input validation helpers
└── README.md
```

---

## 👥 5-Member Parallel Work Split

Each member owns an isolated module and its corresponding test cases so everyone can code in parallel.

| Member       | Branch Name                   | Assigned Module & Responsibilities                                                                                                                                                                           |
| :----------- | :---------------------------- | :----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Member 1** | `feature/products-module`     | • `Product` class & custom linked list (`next` pointers, no STL)<br>• Store gaming **platform** and **game category** attributes<br>• Display available products (`stock > 0`) & search by platform/category |
| **Member 2** | `feature/customer-module`     | • `Customer` class & custom linked list<br>• Customer registration (auto-ID like `C5001`) & sign-in<br>• Customer menu loop, buy product flow, & stock deduction checks                                      |
| **Member 3** | `feature/orders-receipts`     | • `Order` class & custom linked list<br>• Record purchases & generate formatted customer receipts<br>• Return product logic (validate against past purchases & restore stock)                                |
| **Member 4** | `feature/admin-module`        | • `Admin` class & custom linked list<br>• Admin sign-in & full product view (including `stock == 0`)<br>• Add (auto-ID like `P5001`), adjust, delete products, low-stock & customer order reports            |
| **Member 5** | `feature/file-io-integration` | • `FileManager` (load/save all data across max 4 files)<br>• Input validation utilities (IDs, quantities, credentials)<br>• `main.cpp` integration, initial dataset (`P5001`–`P5012`), & Class Diagram       |

> **⚠️ Shared Contract Rule:** Before coding, agree on the exact method signatures in `.h` files (e.g., `Product* findProductById(string id)`). If you need to change a header file owned by someone else, coordinate in the group chat first.

---

## 🌿 Git Workflow & Branching Rules

**Golden Rule: NEVER push directly to `main`.** Keep `main` clean until all modules are tested and ready for final integration.

### Step 1: Create Your Own Feature Branch

Before writing any code, switch to `main`, pull the latest updates, and create your assigned branch:

```bash
git checkout main
git pull origin main
git checkout -b feature/your-branch-name
```

### Step 2: Save and Push Your Progress Regularly

Work inside your branch and commit small, clear updates:

```bash
git add .
git commit -m "Add product linked list insertion and search by platform"
git push -u origin feature/your-branch-name
```

### Step 3: Stay Updated (Without Merging to `main`)

If shared header files are updated on `main`, pull them into your branch so you don't fall behind:

```bash
git checkout feature/your-branch-name
git pull origin main
```

### Step 4: Final Integration (End of Project)

1. Once your module passes all unit tests (normal + invalid/boundary cases), open a **Pull Request (PR)** on GitHub targeting `main`.
2. At least one other teammate reviews the PR to check for conflicts or STL usage (strictly prohibited for linked lists).
3. Merge branches one by one into `main`, test full end-to-end persistence (close & reopen program), and tag the final release.

---

## ✅ Final Submission Checklist

- [ ] Complete C++ source code (custom linked lists only, no STL containers)
- [ ] Maximum of **4 data files** inside `data/` pre-loaded with initial dataset (`P5001`–`P5012` & `C5001`–`C5003`)
- [ ] Class diagram justifying attributes and class relationships
- [ ] Test cases evidence (including Group 50 platform/category valid & invalid cases)
- [ ] Individual contribution statement & AI-use declaration
