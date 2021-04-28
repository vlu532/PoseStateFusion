# PoseStateFusion

A low-level system designed for real-time state fusion, geometric pose estimation, and kernel-level data processing. This repository provides the foundational components necessary for handling complex spatial and network data efficiently.

## Overview

PoseStateFusion is a foundational system focused on high-performance, low-latency data handling. It integrates geometric processing kernels, state fusion logic, and network communication protocols to manage complex state information in real-time environments. The system is engineered for efficiency at the kernel level, enabling precise geometric pose estimation.

## Features

### Real-Time State Fusion
The core of the system implements sophisticated state fusion algorithms (`src/state_fusioncore.cpp`) to combine disparate data streams into a coherent, unified state representation. This is crucial for accurate geometric pose estimation.

### Geometric Processing Kernels
The repository includes modules dedicated to geometric calculations and data transformation, including specialized image resize kernels (`src/core/image_resize_kernels.cpp`), bounding box management (`src/core/m_bbox.cpp`), and geometric transformations (`transform.h`).

### Network and Communication
Robust networking components are implemented to handle real-time data exchange:
*   **Protocol Handling:** Implementation of network utilities including IPv4 address handling (`src/network/ipv4_address.cpp`), UDP socket management (`src/network/udp_socket.hpp`), and HTTP parsing (`src/network/http_parser.cpp`).
*   **Event Listening:** Mechanisms for receiving external state updates (`src/network/jseventlistener.cpp`).

### Kernel and Core Logic
The system contains low-level operational components focused on data structure management and optimization:
*   **Kernel Operations:** Modules for mathematical operations, including MLP kernels (`src/core/mlp_kernel.cpp`), and specialized builders (`src/core/bwt_builder.cpp`).
*   **Data Structures:** Definitions for key data structures such as `tarray.h`, `selection.h`, and rule data (`rule_data.hpp`).

### Utility and Data Handling
A set of utility functions manage file operations, data conversion, and profiling:
*   **File and Data Access:** Utilities for reading and processing files (`src/utils/filtered_file_reader.cpp`, `src/utils/accessor.cpp`), byte profiling (`src/utils/byte_profile.cpp`), and specialized data conversion (`src/utils/jsdom_convert_union.cpp`).
*   **System Interaction:** Tools for file reading, random access, and system-level probing.

### Testing
Comprehensive testing suites ensure the reliability and correctness of the fusion and geometric estimation algorithms:
*   Tests for core logic and metrics (`tests/metric_test.cpp`).
*   Tests for data integrity and system functions (`tests/compiler_tests.cpp`, `tests/tree_test.cpp`).

## Setup

This project is written in C++ and requires a standard development environment with a C++ compiler.

### Prerequisites

*   A C++ compiler (e.g., GCC, Clang).
*   CMake or a similar build system for managing dependencies and compilation.

### Build Instructions

1.  Clone the repository:
    ```bash
    git clone <repository_url>
    cd PoseStateFusion
    ```

2.  Compile the project using your chosen build system (e.g., CMake):
    ```bash
    # Example using CMake
    mkdir build
    cd build
    cmake ..
    make
    ```

The resulting executable will contain the compiled PoseStateFusion system.