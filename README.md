# Hospital Management System (HMS)

## Project Overview

The **Hospital Management System (HMS)** is a console-based application developed using the C programming language to support and simplify the daily operations of a hospital.

The system is designed to improve the management of hospital activities by providing separate functionalities for different user roles, including Directors, Administrators, Patients, Doctors, and Nurses. These functionalities cover essential hospital operations such as staff management, patient registration, appointment scheduling, payment processing, medical records, inventory management, and patient complaints.

The application uses a menu-driven interface that allows users to navigate through the available functions according to their selected role. It also applies modular programming techniques by separating the program into multiple C source files and a shared header file.

All system records are stored in text-based CSV files, allowing information to be saved and retrieved between program executions.

## System Features

The system provides the following functionalities based on its five main user roles.

### 1. Director

The Director is responsible for overseeing hospital staff and monitoring financial activities.

Available functionalities:
- **Staff Management:** Add new doctors and nurses to the system.
- **View Staff Records:** Display registered doctors and nurses, including their respective details.
- **Search Staff:** Search for doctors using their names.
- **Staff Report:** View a consolidated report containing doctor and nurse information.
- **Sales Report:** View all patient billing payments and their payment statuses.
- **Yearly Sales Report:** Search payment records by year and calculate the total amount collected from successful payments.

### 2. Administrator

The Administrator handles user registration and monitors patient complaints.

Available functionalities:
- **Patient Registration:** Register new patients and generate unique patient IDs.
- **Doctor Registration:** Register new doctors and record their specialisations.
- **Nurse Registration:** Register new nurses.
- **Staff Report:** View registered doctors and nurses.
- **Staff Search:** Search for doctors and nurses using name keywords.
- **Complaint Report:** View all complaints submitted by patients.
- **Complaint Search:** Search for complaints using patient IDs.
- **Complaint Management:** Update complaint statuses when complaints have been addressed.

### 3. Patient

Patients can manage their appointments, billing payments, and complaints through the system.

Available functionalities:

**Appointment Management**
- View available doctors and their specialisations.
- Browse available appointment slots.
- Book appointments by selecting a doctor and an available time slot.
- View existing appointments.
- Reschedule booked appointments.
- Cancel appointments.
- Automatically update appointment slot availability after booking, rescheduling, or cancellation.

**Payment Management**
- View pending billing payments.
- Make payments for outstanding bills.
- View previous payment records.
- Search payment records using appointment IDs.
- Track payment statuses, including pending and paid.

**Complaint Management**
- Submit complaints regarding hospital facilities or services.
- View previously submitted complaints.
- Search for individual complaints using complaint IDs.
- Check the status of submitted complaints.

### 4. Doctor

Doctors can manage their appointment schedules and maintain diagnostic records for patients.

Available functionalities:

**Doctor Scheduler**
- Add new appointment slots.
- View personal appointment schedules.
- Search appointment slots by date.
- Monitor whether appointment slots are available or already booked.

**Diagnostic Management**
- View booked appointments assigned to the doctor.
- Record diagnostic information after meeting patients.
- Store diagnosis and treatment details.
- Automatically update appointment statuses to completed after diagnostic information is recorded.

**Diagnostic Reports**
- View previously recorded diagnostic information.
- Search diagnostic records using patient IDs.
- Search diagnostic records within a specified date range.
- View relevant patient diagnosis and treatment information.

### 5. Nurse

Nurses are responsible for assisting with appointment coordination, managing medical supplies, and recording daily patient information.

Available functionalities:

**Doctor Schedule Management**
- View all available appointment slots.
- View appointment schedules according to doctor IDs.
- Search appointment schedules by date.
- Check whether appointment slots are available or booked.

**Medical and Supplies Inventory**
- Add new inventory items.
- Record item names, categories, quantities, and unit prices.
- View all available inventory records.
- Search inventory items by name.
- Update existing inventory quantities.
- Prevent inventory quantities from being updated to negative values.

**Daily Notes Management**
- Record daily patient condition updates.
- Store patient temperature and blood pressure information.
- Add additional notes regarding patient conditions.
- View all recorded daily notes.
- Search daily notes using patient IDs.
- Search daily notes by date.

## System Structure

The project follows a modular programming approach, separating different responsibilities into individual source and header files.

| File | Description |
|---|---|
| `main.c` | Contains the main function and the application's main menu. |
| `hms.h` | Shared header file containing symbolic constants, structure definitions, library inclusions, and function declarations. |
| `roles.c` | Implements the functionalities and menus for the five user roles. |
| `file_io.c` | Handles reading, writing, loading, saving, and updating system records. |
| `utils.c` | Contains reusable utility functions for input handling, screen formatting, validation, date handling, and file initialisation. |

### Data Structures

The system uses C structures to organise information into meaningful records.

The following structures are defined in `hms.h`:

- `Doctor` – Stores doctor IDs, names, and specialisations.
- `Patient` – Stores patient IDs and names.
- `Nurse` – Stores nurse IDs and names.
- `Schedule` – Stores doctor appointment schedules and slot availability.
- `Appointment` – Stores appointment details, patient information, and booking statuses.
- `Payment` – Stores billing amounts, payment dates, and payment statuses.
- `Complaint` – Stores patient complaints and their statuses.
- `Diagnostic` – Stores patient diagnosis and treatment information.
- `Inventory` – Stores medical and supplies inventory information.
- `DailyNote` – Stores daily patient condition records, including temperature and blood pressure.

## Data Storage and File Management

The system uses text-based CSV files to store hospital records. These files allow information to remain available even after the application is closed.

The `data` directory contains the following files:

| File | Purpose |
|---|---|
| `doctors.csv` | Stores doctor information. |
| `patients.csv` | Stores patient information. |
| `nurses.csv` | Stores nurse information. |
| `schedules.csv` | Stores doctor appointment schedules. |
| `appointments.csv` | Stores patient appointment records. |
| `payments.csv` | Stores patient billing and payment records. |
| `complaints.csv` | Stores patient complaints. |
| `diagnostics.csv` | Stores diagnostic and treatment records. |
| `inventory.csv` | Stores medical and supplies inventory records. |
| `daily_notes.csv` | Stores daily patient condition notes. |

### Data Storage Conventions

The application follows a consistent format when managing stored records:

- All primary data files are located inside the `data` directory.
- The pipe symbol (`|`) is used as the field separator.
- The first row of each data file contains the column headers.
- Each record is assigned a unique numerical ID.
- New records are appended to the relevant files.
- Existing records can be updated by rewriting the corresponding data file.

The `ensure_csv()` function in `utils.c` also checks whether a data file exists and creates it with the appropriate header if it is missing.

## Programming Concepts Applied

This project demonstrates the application of fundamental and advanced C programming concepts required by the assignment.

### 1. Modular Programming
The application separates its functionalities into multiple source files, allowing different program components to be developed and maintained independently.

### 2. Structures
Structures are used to group related information, such as patient details, appointment records, and payment information, into organised data types.

### 3. Functions
User-defined functions are used to perform specific operations, including registering patients, managing appointments, generating reports, and handling file operations.

### 4. Arrays
Arrays are used to temporarily store multiple records when loading and processing information from data files.

### 5. Pointers
Pointers are used in functions that pass structures and arrays between different program components, allowing records to be accessed and modified efficiently.

### 6. File Handling
File operations are implemented using C standard library functions such as `fopen()`, `fgets()`, `fprintf()`, and `fclose()` to read and write persistent data.

### 7. Control Structures
Selection and iteration structures, including `if`, `else`, and `while` loops, are used to control menu navigation, process user choices, and validate inputs.

### 8. Input Validation
Input validation is implemented to handle invalid menu selections, empty names, unavailable appointment slots, missing records, and invalid inventory quantities.

## Technologies Used

- **Programming Language:** C
- **Compiler:** GCC (GNU Compiler Collection)
- **Development Environment:** Visual Studio Code
- **Data Storage:** Text-based CSV files
- **Programming Standard:** Portable ANSI C

## How to Run the Program

### Prerequisites

Before running the application, ensure that the following are installed:

- Visual Studio Code or another C-compatible development environment.
- GCC compiler.
- A terminal or command-line interface.

### Windows

1. Open the project folder in Visual Studio Code.
2. Open the integrated terminal.
3. Compile the source files using:

```bash
gcc main.c file_io.c roles.c utils.c -o hms.exe
```

4. Run the application:

```bash
.\hms.exe
```

### macOS / Linux

1. Open the project directory in a terminal.
2. Compile the source files:

```bash
gcc main.c file_io.c roles.c utils.c -o hms
```

3. Run the application:

```bash
./hms
```

### Important Note

Run the application from the project root directory so that the program can correctly access the `data` directory and its CSV files.

## Project Objectives

The main objectives of this project are to:

- Develop a functional Hospital Management System using the C programming language.
- Improve the organisation and management of hospital records.
- Provide separate functionalities for different hospital roles.
- Simplify appointment scheduling, payment processing, and patient record management.
- Demonstrate the use of modular programming and structured programming techniques.
- Apply C programming concepts, including structures, arrays, pointers, functions, and file handling.

## Future Improvements

Potential improvements that could further enhance the system include:

- Implementing a proper login and logout system with role-based authentication.
- Expanding staff management to include administrator account management.
- Improving input validation for dates, times, medical information, and payment amounts.
- Enhancing data security and access restrictions for sensitive patient records.
- Expanding reporting capabilities for hospital operations.
- Improving record management and handling of related records when appointments or users are updated or cancelled.

## Project Information

This project was developed as part of the **CT018-3-1 Introduction to C Programming** group assignment at Asia Pacific University of Technology & Innovation (APU).

The assignment focuses on designing, implementing, testing, and documenting a Hospital Management System using the C programming language. The project demonstrates the practical application of C programming concepts to solve a real-world management problem.
