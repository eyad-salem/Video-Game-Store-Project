![Video Game Store](docs/images/banner.png)

# Video Game Store Management System

![C++11](https://img.shields.io/badge/C%2B%2B-11-C00000)
![Console app](https://img.shields.io/badge/type-console%20app-1a1a1a)
![No STL containers](https://img.shields.io/badge/STL%20containers-none-C00000)

A menu-driven C++ console application for running a video game store. Customers can register, search, buy and return games. Admins manage the catalogue and see reports.

All data lives in **linked lists we wrote ourselves**, and is saved to text files so nothing is lost when the program closes.

**Jump to:** [Features](#features) · [Screenshots](#screenshots) · [Setup](#setup) · [How it works](#how-it-works) · [Project structure](#project-structure) · [Team](#team)

## Features

| Customer | Admin |
| --- | --- |
| Register and get an automatic ID | Show all products, including out of stock |
| Sign in with ID and password | Low-stock report with a chosen limit |
| Show available games | Show all customers and add new ones |
| **Search by platform or category** | Add, adjust and delete products |
| Buy a game, with stock checks | Count the orders of any customer |
| Show a receipt | |
| Return a game and restore its stock | |

## Screenshots

These show real program output. Repeated menus are left out to keep them short.

### The three menus

![Main, customer and admin menus](docs/images/menus.png)

### Register and sign in

<img src="docs/images/register.png" width="620" alt="Registering a new customer and signing in">

### Search by platform

The search ignores upper and lower case, so `ps5` finds `PS5`.

![Searching for PS5 products](docs/images/search-platform.png)

### Buy a game

Every rejected purchase explains why.

<img src="docs/images/buy.png" width="620" alt="One successful purchase and three rejected purchases">

### Return a game and see the receipt

<img src="docs/images/return-and-receipt.png" width="620" alt="A valid return, two rejected returns and the updated receipt">

<details>
<summary><b>More screenshots: catalogue and admin tools</b></summary>

**Available games**

![List of available games](docs/images/available-games.png)

**Admin sign in, low-stock report and customer list**

![Admin reports](docs/images/admin-reports.png)

**Adding, adjusting and deleting products**

![Managing products](docs/images/manage-products.png)

</details>

## Setup

You need **Git** and a **C++ compiler** that supports C++11 or newer. There are no other libraries to install.

### 1. Install a compiler

<details open>
<summary><b>Windows</b></summary>

1. Install [MSYS2](https://www.msys2.org/).
2. Open the **MSYS2 UCRT64** terminal and run:

   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```

3. Add `C:\msys64\ucrt64\bin` to your Windows `PATH`, then open a new terminal.

</details>

<details>
<summary><b>Linux (Debian or Ubuntu)</b></summary>

```bash
sudo apt update
sudo apt install g++ git
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
xcode-select --install
```

</details>

Check that it works:

```bash
g++ --version
```

### 2. Get the code

```bash
git clone https://github.com/eyad-salem/Video-Game-Store-Project.git
cd Video-Game-Store-Project
```

### 3. Build

```bash
g++ -std=c++11 Main.cpp Product.cpp Customer.cpp CustomerList.cpp Order.cpp OrderList.cpp Admin.cpp AdminList.cpp -o game_store
```

<details>
<summary><b>Using VS Code on Windows</b></summary>

The project includes a ready build task. Install the **C/C++** extension, open the project folder, open `Main.cpp`, and press `Ctrl+Shift+B`. The task expects the compiler at `C:\msys64\ucrt64\bin\g++.exe`, which is where the steps above put it. It creates `Main.exe`, so run `.\Main.exe` in the next step.

</details>

### 4. Run

| System | Command |
| --- | --- |
| Windows | `.\game_store.exe` |
| Linux or macOS | `./game_store` |

> [!IMPORTANT]
> Run the program from the project folder. It looks for the `.txt` data files in the folder you run it from.

### 5. Sign in with a demo account

| Role | Sign in with | Password |
| --- | --- | --- |
| Customer | `C5001` | `pass123` |
| Admin | `admin` | `admin123` |

You can also choose option 3 in the main menu to register your own customer.

> [!TIP]
> Use the **0** option to exit. Purchases, returns and new accounts are saved at that point, so closing the window early loses them.

To go back to the original data after trying the program:

```bash
git restore products.txt customers.txt orders.txt admins.txt
```

## How it works

### Program flow

The program loads the four files into linked lists, shows the menus, and saves the lists again on exit.

<img src="docs/images/workflow.png" width="760" alt="Flowchart from program start, through the menus, to saving and exit">

### Linked lists

Each node holds one record and a pointer to the next node. The last one points to `nullptr`.

![A linked list of three products](docs/images/linked-list.png)

Products, customers, orders and admins all follow the same pattern:

| Layer | Example | Job |
| --- | --- | --- |
| Record | `Order` | Holds one item and its rules |
| Node | `OrderNode` | Holds a record and the `next` pointer |
| List | `OrderList` | Adds, finds, displays, loads and saves |

### Class diagram

<details>
<summary><b>Show the class diagram</b></summary>

![UML class diagram](docs/images/class-diagram.png)

This is the design diagram. In the code, the job of `StoreSystem` is done by the functions in `Main.cpp`.

</details>

### Data files

Each line is one record, and `|` separates the fields.

| File | Format |
| --- | --- |
| `products.txt` | `productID\|name\|price\|stock\|platform\|category` |
| `customers.txt` | `customerID\|name\|password` |
| `orders.txt` | `orderID\|customerID\|productID\|quantity\|unitPrice\|returnedQty` |
| `admins.txt` | `adminID\|username\|password` |

## Project structure

```text
Video-Game-Store-Project/
├── Main.cpp                  Program start and all menus
├── Product.hpp / .cpp        Product, ProductNode and ProductList
├── Customer.hpp / .cpp       Customer and CustomerNode
├── CustomerList.hpp / .cpp   Registration and sign in
├── Order.hpp / .cpp          Order and OrderNode
├── OrderList.hpp / .cpp      Receipts, returns and order count
├── Admin.hpp / .cpp          Admin and product management
├── AdminList.hpp / .cpp      AdminNode, AdminList and admin sign in
├── products.txt              Data files
├── customers.txt
├── orders.txt
├── admins.txt
├── .vscode/tasks.json        Build task for VS Code
└── docs/images/              Pictures used in this README
```

## Known limitations

- Passwords are stored as plain text, so use made-up ones only.
- Passwords and search terms can't contain spaces.
- Customer names must not contain the `|` character.
- If the product with the highest ID is deleted, the next new product gets the same ID.

## Team

Built by Group 50, Faculty of Engineering, Ain Shams University.

| Member | Part |
| --- | --- |
| Eyad Mohamed Fouad | Main program and menus, `OrderList` |
| Osama Mohamed Naguib | `Order` and `OrderList` |
| Ahmed Mohamed Abdelkader | `Product` and `ProductList` |
| Ziyad Waleed Elhamaky | `Customer` and `CustomerList` |
| Mostafa Elbosaty | `Admin` and `AdminList` |

A
