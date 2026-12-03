# C Project

A reusable C project template built with GCC and Make.

## Requirements

- GCC: Compiles C source code into executable programs.
- GNU Make: Automates the build process using the Makefile.

## Build

    make

Compiles the source files and creates the executable program
inside the build/ directory.

## Debug

    make debug

Builds the program with debugging information (-g)
and disables compiler optimizations (-O0).

Useful for debugging with GDB.

## Clean

    make clean

Removes generated build files without deleting source code.

Useful when you want to perform a fresh build.

## Tests

    make test

Runs the project's tests.

Test infrastructure must be configured before using this command.
