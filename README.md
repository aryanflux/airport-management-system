# Airport Management System

## Overview

The Airport Management System is a console-based application developed in C that simulates the basic operations of an airport. The system allows administrators to manage flights, passengers, bookings, flight statuses, ticket generation, and reports through an interactive menu-driven interface.

The project demonstrates the use of Data Structures, Modular Programming, File Handling, and Structured Software Design in C.

---

## Features

### Flight Management

* Add new flights
* View all flights
* Search flights by Flight ID
* Delete flights
* Prevent deletion of flights with active bookings

### Passenger Management

* Add passengers
* View passenger records
* Search passengers
* Delete passengers
* Prevent deletion of passengers with active bookings

### Booking Management

* Create bookings
* Validate passenger and flight records
* Seat allocation with validation
* Prevent duplicate seat assignments
* Search bookings
* Cancel bookings
* Generate and print tickets

### Flight Status Management

* View flight status board
* Update flight delays
* Set flight to Boarding
* Set flight to Departed
* Cancel flights
* Automatically cancel associated bookings when a flight is cancelled

### Reports

* Flight Summary Report
* Passenger Summary Report
* Booking Summary Report
* Flight Occupancy Report

### Data Persistence

* Save data using binary file handling
* Load data automatically when the application starts

---

## Technologies Used

* C Programming Language
* Structures
* Arrays
* File Handling
* Modular Programming
* GCC Compiler

---

## Project Structure

AirportManagementSystem/

├── include/

│   ├── data.h

│   ├── flight.h

│   ├── passenger.h

│   ├── booking.h

│   ├── status.h

│   ├── reports.h

│   └── filehandling.h

│

├── src/

│   ├── main.c

│   ├── data.c

│   ├── flight.c

│   ├── passenger.c

│   ├── booking.c

│   ├── status.c

│   ├── reports.c

│   └── filehandling.c

│

├── data/

│   └── airport.dat

│

└── README.md

---

## Compilation

Compile the project using GCC:

```bash
gcc src/*.c -Iinclude -o airport
```

---

## Running the Program

Windows:

```bash
airport.exe
```

Linux / macOS:

```bash
./airport
```

---

## Concepts Demonstrated

* Modular Software Design
* Header Files and Source Files
* Global Data Management using extern
* Structures and User Defined Data Types
* Searching and Validation Techniques
* File Handling in C
* Menu Driven Programming

---

## Future Enhancements

* Revenue Management System
* Route-Based Flight Search
* Passenger Booking History
* SQLite Database Integration
* Graphical User Interface (GUI)
* Web-Based Dashboard
* User Authentication System

---

## Author

Aryan 
(Developed this as a data structures and C programming project)

## Screenshots

### Main Menu
![Main Menu](screenshots/main_menu.png)

### Booking Creation
![Booking](screenshots/booking.png)

### Generated Ticket
![Ticket](screenshots/ticket.png)

### Flight Report
![Ticket](screenshots/flightreport.png)

### Flight Status Board
![Ticket](screenshots/flightstatus_board.png)

## License

This project is licensed under the MIT License - see the LICENSE file for details.
