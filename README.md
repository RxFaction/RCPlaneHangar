# RC Plane Hangar

RC Plane Hangar is a C++17 console-based application for managing a virtual hangar of radio-controlled airplanes. Users can register aircraft, track battery information, estimate flight times, and generate organized inventory reports.

Developed as part of CISP 400 (Object-Oriented Programming) at Folsom Lake College, this project also serves as a proof of concept for a future native iOS application built with Swift.

## Features

- Add and remove trainer and sport aircraft.
- Track battery capacity, charge percentage, and average current draw.
- Calculate estimated flight times using aircraft-specific battery reserves.
- Generate formatted aircraft inventory reports.
- Filter aircraft based on battery charge and estimated flight time.
- Automatically expand hangar storage as aircraft are added.
- Handle invalid user input and recover from exceptions.

## Technical Concepts

- Object-oriented programming (OOP)
- Abstract base classes
- Inheritance and encapsulation
- Runtime polymorphism
- Object composition
- Dynamic memory allocation and resizing
- Pointer-to-pointer storage
- Virtual destructors
- Conversion operators
- Lambda expressions
- Exception handling

The program implements its own dynamic collection using pointers and dynamically allocated arrays rather than STL containers.

## Class Architecture

| Class | Responsibility |
| --- | --- |
| `Battery` | Stores and validates battery capacity and charge. |
| `Aircraft` | Abstract base class defining shared aircraft attributes and behavior. |
| `TrainerPlane` | Implements trainer-specific flight-time calculations. |
| `SportPlane` | Implements sport-specific flight-time calculations. |
| `Hangar` | Manages dynamic aircraft storage, insertion, removal, and reporting. |

## Build and Run

### Requirements

- C++17 or greater
- GCC/G++ compiler

### Compilation

```bash
g++ -std=c++17 -Wall -Wextra -pedantic flighthangar.cpp -o flighthangar
```

### Execution

```bash
./flighthangar
```

## Flight-Time Estimation

Flight times are estimated using battery capacity, remaining charge, average current draw, and an aircraft-specific battery reserve.

- Trainer aircraft: 20% battery reserve.
- Sport aircraft: 30% battery reserve.

These calculations are theoretical estimates and should not be used as guarantees of actual flight endurance or safety.

## Future Development

This project serves as an early proof of concept for a potential native iOS aircraft management application featuring persistent virtual hangars, maintenance tracking, flight logs, battery cycle tracking, and additional aircraft specifications.

## Author

Josh Jovovich

Computer Science, Folsom Lake College

December 2026
