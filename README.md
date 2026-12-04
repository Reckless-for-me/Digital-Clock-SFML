# Digital-Clock-SFML
A UI-based digital clock application built using C++ and SFML 3.
# Digital Clock – SFML

A Digital Clock application developed in **C++ using SFML 3.0.2**. The project provides a graphical interface with multiple time-related utilities, including a live digital clock, alarm, stopwatch, countdown timer, and calendar.

## Features

- **Digital Clock:** Displays the current system time.
- **Alarm:** Set an alarm and receive a visual notification.
- **Stopwatch:** Start, pause, and reset the stopwatch.
- **Countdown Timer:** Set a countdown and track the remaining time.
- **Calendar:** View calendar information.
- **Graphical Interface:** Interactive interface built using SFML.

## Technologies Used

- C++
- SFML 3.0.2
- CMake
- GCC Compiler
- Ubuntu Linux

## Requirements

Make sure the following tools are installed:

- C++ compiler (GCC)
- CMake 3.28 or newer
- SFML 3.0 or newer

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/Reckless-for-me/Digital-Clock-SFML.git
```

### 2. Navigate to the Project Directory

```bash
cd Digital-Clock-SFML
```

### 3. Configure the Project

```bash
cmake -S . -B build
```

### 4. Build the Project

```bash
cmake --build build
```

### 5. Run the Application

```bash
./build/DigitalClock
```

## Project Structure

```text
DigitalClock/
│
├── main.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Build System

This project uses CMake to configure and build the application. SFML Graphics, Window, and System libraries are linked through CMake.

## Author

**Reckless-for-me**

GitHub: https://github.com/Reckless-for-me

## License

This project is available for educational and learning purposes.
