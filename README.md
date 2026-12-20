# Parking Lot Management System

A **Parking Lot Management System** developed using **C programming and MySQL** to manage vehicle parking operations efficiently. The project demonstrates the practical implementation of Data Structures and Database Management concepts.

The system supports vehicle entry and exit, parking slot allocation, waiting queue management, valet parking, and parking history reports.

## Features

- **Vehicle Entry:** Register incoming vehicles and allocate available parking slots.
- **Vehicle Exit:** Process vehicle departures and calculate parking fees.
- **Parking Slot Management:** Track occupied and available parking slots.
- **Waiting Queue:** Manage vehicles waiting when all regular parking slots are occupied.
- **Automatic Slot Allocation:** Assign the first available slot to incoming vehicles.
- **Automatic Queue Promotion:** Allocate a newly available slot to the next waiting vehicle.
- **Valet Parking:** Manage valet vehicles using Stack operations.
- **Parking History:** Store and retrieve completed parking records.
- **Reports:** Generate daily reports, revenue reports, and vehicle-type reports.
- **Vehicle Search:** Search for vehicles in current parking and historical records.

## Technologies Used

- C Programming
- MySQL
- MySQL C API
- Data Structures
  - Arrays
  - Circular Queue
  - Stack
  - Quick Sort
- Git and GitHub

## Project Structure

```text
PARKING-LOT-MANAGEMENT/
│
├── main.c
├── structures.h
├── parking.c
├── queue.c
├── vehicle.c
├── report.c
├── valet.c
├── database.sql
└── README.md
```

## Module Description

| Module | File | Responsibility |
|---|---|---|
| M1 | `main.c` | Main menu, MySQL connection, and module integration |
| M2 | `parking.c` | Parking slot allocation and management |
| M3 | `queue.c` | Circular queue implementation for waiting vehicles |
| M4 | `vehicle.c` | Vehicle entry, exit, fee calculation, and database operations |
| M5 | `report.c` | Parking history, reports, searching, and Quick Sort |
| M6 | `valet.c` | Stack-based valet parking management |

## System Configuration

| Parameter | Value |
|---|---:|
| Regular Parking Slots | 20 |
| Waiting Queue Capacity | 10 |
| Valet Parking Capacity | 5 |
| Car Parking Fee | ₹40/hour |
| Bike Parking Fee | ₹20/hour |

**Fee Calculation:** Partial hours are rounded up, with a minimum charge of one hour.

## Database Structure

The project uses MySQL with the database name:

`parking_lot`

It contains three tables:

| Table | Purpose |
|---|---|
| `parked` | Stores currently parked vehicles |
| `waiting` | Stores vehicles in the waiting queue |
| `parking_log` | Stores completed parking records and fees |

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/aryan-raut/PARKING-LOT-MANAGEMENT.git
```

Navigate into the project folder:

```bash
cd PARKING-LOT-MANAGEMENT
```

### 2. Configure MySQL

- Install and start MySQL Server.
- Open MySQL Workbench or MySQL Command Line.
- Execute the SQL commands in `database.sql`.
- Ensure the database `parking_lot` and its tables are created.

### 3. Configure Database Connection

Open `main.c` and update the MySQL connection details:

```c
mysql_real_connect(conn,
                   "localhost",
                   "root",
                   "YOUR_PASSWORD",
                   "parking_lot",
                   3306,
                   NULL,
                   0);
```

Replace `YOUR_PASSWORD` with your local MySQL password.

**Important:** Do not upload your actual database password to GitHub.

### 4. Compile the Project

The project uses the MySQL C API. With GCC and the MariaDB/MySQL-compatible client library configured, compile using:

```bash
gcc main.c -o parking.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lmariadb
```

### 5. Run the Project

```bash
./parking.exe
```

## Main Menu

The system provides the following operations:

1. Vehicle Entry
2. Vehicle Exit
3. Display Parking Slots
4. Display Waiting Queue
5. Reports and History
6. Valet Parking
7. Exit

## Learning Outcomes

Through this project, we applied:

- Practical implementation of