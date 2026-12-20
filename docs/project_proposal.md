# Project proposal — Maintenix
Student: Tanmay Agrawal | Roll: ____ | Batch: ____ | GitHub: ____

## Scenario and problem
Manufacturing maintenance staff need to track equipment readings and unresolved faults without scattered paper records. The application centralizes manual readings and maintenance records and highlights equipment requiring review.

## Solution and users
A C console application for operators, maintenance engineers and supervisors. Operators register equipment and readings; engineers record faults and services; supervisors review alerts and reports.

## Scope
In: registration, lookup, rename, latest readings, fault resolution, service history, score, alert filtering, CSV storage and export. Out: IoT, AI, real-time control, GUI, validated prediction, timestamps and sorting.

## Functional requirements
FR-01 Register unique positive equipment ID and name.
FR-02 List and search records by ID.
FR-03 Modify name and latest readings.
FR-04 Record and resolve faults.
FR-05 Record service and reset hours and measurement validity.
FR-06 Calculate and classify health from valid readings.
FR-07 Filter alerts and show history.
FR-08 Export condition report.
FR-09 Load and save records; reject malformed data.
FR-10 Validate inputs and report errors.

## Nonfunctional requirements
NFR-01 Modular C11, meaningful names, four-space indentation, header guards.
NFR-02 Strict warning-free build and checked file operations.
NFR-03 Google Test positive, negative and boundary cases; Makefile automation.
NFR-04 Git history and GitHub publication; documented setup and limitations.

## Modules and workflow
Main coordinates equipment, validation, health, maintenance, storage and reports. See architecture.svg. Start, load, menu, validate, execute, display result, save changes, repeat or exit. Structures model equipment, faults and services; enums represent health and errors; arrays hold records; pointers pass records; functions separate responsibilities; files persist data.
