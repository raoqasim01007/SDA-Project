# Automobile Insurance Information System

This is a C++ console-based information system for an automobile insurance company.
It uses simple text files for persistence and does not use any DBMS.

## Main Features

- Register customers
- Register vehicles
- Issue insurance policies
- Add staff members: Manager, Salesman, Surveyor
- Register workshops
- Create insurance claims
- Enforce the rule that damaged vehicles can only be repaired at registered workshops
- Submit inspection reports by surveyors
- Approve or reject claims by manager after inspection
- View all customers, vehicles, policies, claims, staff, and workshops
- Generate reports:
  - New customers won in a month
  - Pending claims
  - Inspection reports
  - Previous claims made by a customer

## Architecture

The project separates the user interface from the business/data layer.
The console menus call `InsuranceService`, and only the service/repository/file classes handle persistence.
The interface does not directly load or store data from files.

## Folder Structure

```text
auto_insurance_system/
├── main.cpp
├── data/
│   ├── customers.txt
│   ├── vehicles.txt
│   ├── policies.txt
│   ├── claims.txt
│   ├── inspections.txt
│   ├── staff.txt
│   └── workshops.txt
├── docs/
│   ├── class_diagram.puml
│   └── use_case_diagram.puml
└── reports/
    └── code_quality_report.txt
```

## How to Compile and Run

### On Windows with MinGW g++

Open Command Prompt in the project folder and run:

```bash
g++ main.cpp -o insurance_system.exe
insurance_system.exe
```

### On Linux / macOS

Open terminal in the project folder and run:

```bash
g++ -std=c++17 main.cpp -o insurance_system
./insurance_system
```

## Suggested Demo Flow

The project already includes sample data. You can immediately test menus.

For a full fresh demo:

1. Register a customer.
2. Register a vehicle for that customer.
3. Issue a policy for that customer and vehicle.
4. Register a workshop.
5. Add a surveyor staff member if needed.
6. Create a claim using a valid policy, customer, vehicle, and registered workshop.
7. Submit an inspection report for the claim.
8. Approve or reject the claim from the manager menu.
9. Generate manager reports.

## Data Storage Format

All records are stored in pipe-separated text files in the `data` folder.
Example customer record:

```text
1|Ali Khan|03001234567|Lahore|2026-04-02
```

## Diagrams

PlantUML code is provided in:

- `docs/class_diagram.puml`
- `docs/use_case_diagram.puml`

Paste these files into any PlantUML renderer to generate the diagrams.

## Code Quality

A code-quality report is provided in:

```text
reports/code_quality_report.txt
```

The report was generated using compiler warnings and static checking where available.
