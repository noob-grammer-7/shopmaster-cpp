# ShopMaster - Shop Management System

ShopMaster is a menu-driven console application, written in C++17, for running a small shop. It manages products, sales, employees and customers, and stores its records in CSV files and its passwords in a binary file, so no database is needed.

## Features

| Feature                  | Description                                                                                                                       |
| :----------------------- | :-------------------------------------------------------------------------------------------------------------------------------- |
| **Product management**   | Add, update, restock, remove and search products. View them by status: available, out of stock, removed or sold.                  |
| **Selling & invoices**   | Sell several products at once, apply a percentage discount, calculate change and show an invoice. Stock is updated automatically. |
| **Sales reports**        | View today's or all sales, or search by day, month, year or customer name, with totals.                                           |
| **Employee management**  | Add, update, remove and search employees. Removed employees can no longer log in.                                                 |
| **Customer records**     | View and search customers by name or sales ID.                                                                                    |
| **Shop & admin profile** | Update the shop details shown on invoices and the admin's name, username and password.                                            |

### Who can do what

| Role         | Access                                                                                                          |
| :----------- | :-------------------------------------------------------------------------------------------------------------- |
| **Admin**    | Products, sales reports, employees, customers, admin profile and shop details                                   |
| **Employee** | Sell products, search invoices, view today's sales, view and search products, and see their own account details |

## Getting started

### Prerequisites

- A C++17 compiler (GCC, Clang or MSVC)
- CMake 3.16 or higher

The application has been tested on Windows with GCC. The Linux/macOS code has not been tested yet.


### Build

From the project directory:

```bash
cmake -S . -B build
cmake --build build
```


### Run

**Windows**

```bash
cd build
.\shopmaster.exe
```

With a Visual Studio generator, the executable is in a configuration folder such as `build\Debug`.

**Linux/macOS**

```bash
cd build
./shopmaster
```

A prebuilt Windows executable is also available [on Google Drive](https://drive.google.com/drive/folders/1pl0oSuVMajVcmOCU-Il5A0tGlf1Td9_9). It may be older than the source code. If it doesn't create `data\passwords.dat` when you register the admin, it is an old version that can lose product data, so build from source instead.


### First run

1. Choose **Admin** and register the admin account.
2. Log in and register the shop.
3. Add products from **Product Management** and employees from **Employee Management**.
4. Log out, then log in as an **Employee** to start selling.


## Data files

The application creates a `data` folder in the directory it is **started from**. Always start it from the same directory to keep using the same data.

> [!IMPORTANT]
> If you start the application from `build`, your shop's data is in `build/data`. Deleting the `build` folder deletes that data too, so copy `data` somewhere safe first.

| File                | Contents                                          |
| :------------------ | :------------------------------------------------ |
| `passwords.dat`     | Passwords of the admin and all employees (binary) |
| `admin.csv`         | Admin username and name                           |
| `shop.csv`          | Shop details                                      |
| `employees.csv`     | Employee details, without passwords               |
| `products.csv`      | Products and stock                                |
| `sales.csv`         | Sales                                             |
| `sold_products.csv` | Products sold in each sale                        |
| `customers.csv`     | Customer name for each sale                       |


## Project structure

```
shopmaster/
├── include/
├── src/              
└── CMakeLists.txt
```
