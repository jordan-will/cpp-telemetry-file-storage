# Telemetry File Storage System

A C++20 project focused on structured telemetry data persistence, file-based storage, data retrieval, parsing, validation, and error handling.


## Objectives

- Persist existing telemetry records in structured text files.
- Serialize and deserialize telemetry data.
- Retrieve and reconstruct stored records.
- Validate persisted information.
- Handle filesystem and data-processing errors.
- Apply modern C++ features and STL algorithms.
- Maintain separation of responsibilities between components.

## Technologies

- **Language:** C++20
- **Build system:** CMake
- **Standard library:** STL, `<filesystem>`, `<fstream>`, `<sstream>`, and related facilities.
- **Version control:** Git

## Project Architecture

The application is organized into three main components:

| Component | Responsibility |
|---|---|
| `TelemetryRecord` | Represents telemetry data and protects its invariants. |
| `TelemetryParser` | Handles serialization, deserialization, and data validation. |
| `TelemetryStorage` | Manages file operations, directories, and persistent storage. |
| `main.cpp` | Coordinates application operations. |

## Directory Structure

```text
p4-telemetry-file-storage/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── TelemetryRecord.hpp
│   ├── TelemetryParser.hpp
│   └── TelemetryStorage.hpp
├── src/
│   ├── main.cpp
│   ├── TelemetryRecord.cpp
│   ├── TelemetryParser.cpp
│   └── TelemetryStorage.cpp
├── storage/
└── tests/
```

## Data Storage Format

Telemetry records will be stored in a structured, line-oriented text file named `application.log`.

Each line represents one telemetry record, with fields separated by a pipe delimiter (`|`).

Example:

```text
2026-11-25T10:30:00|INFO|TEMPERATURE|25.6|Temperature reading received
```

The format supports sequential record storage and retrieval.


## Build and Execution

### Requirements

- C++20-compatible compiler
- CMake 3.16 or newer

### Configure

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```

### Run

```bash
./build/telemetry_file_storage
```

## Engineering Principles

The project emphasizes:

- Separation of concerns
- Single Responsibility Principle
- Encapsulation and data invariants
- RAII and resource management
- Const correctness
- Exception safety
- Predictable error handling
- Algorithmic efficiency
- Modular and maintainable code

## Project Scope

This project focuses exclusively on telemetry data storage and retrieval.

Sensor acquisition, hardware communication, and telemetry collection are outside its scope and are considered existing functionality from a previous project.

---

**Status:** Initial project setup completed. Implementation is in progress.