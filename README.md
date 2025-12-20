## Project Overview
This project implements a simplified Airline Crew Rostering system
for CSE 211 Data Structures course.

## Scope (MVP)
We intentionally limit the scope to:
- Qualification matching
- Crew base = departure airport
- Minimum rest time
- Monthly flight hour limit

Advanced optimization and deadheading are out of scope.

## Data Structures
- Hash Table (chaining) for Crew and Flight lookup
- Doubly Linked List for schedules and assignments

No STL containers are used as primary storage.

## Input
JSON format under data/ directory.

## Frontend
Terminal-based TUI.

## Build
make / cmake
