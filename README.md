# gaussian-elimination-libtorch

A C++ program that solves systems of linear equations using Gaussian elimination.
Coefficients are read from a comma-separated text file.
The system is solved with LibTorch tensor operations, and the result is verified against the original equations.

## Requirements

- A C++20 compiler
- CMake
- LibTorch C++ distribution

## Setup

### Download LibTorch

Download the latest LibTorch distribution for C++ from [PyTorch Get Started](https://pytorch.org/get-started/locally/) and extract the archive.

### Configure CMake paths

Update `CMakeLists.txt` so `CMAKE_PREFIX_PATH` points to LibTorch install:

```cmake
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/path/to/libtorch")
```

## Input file format

Each non-empty line is one equation.
CSVs are coefficients for each unknown and the RHS.

```text
10,31,-34,18
3,-1,4,15
91,7,-25,28
```

eg- 10,31,-34,18 represents the equation: 10y1 + 31y2 - 34y3 = 18

Update the input file path in `src/main.cpp` before building:

```cpp
ifstream input("path/to/input/txt");
```

## Build

```bash
cmake -S . -B build
cmake --build build
```

The executable is written to `build/main`.

## Run

```bash
./build/main
```
