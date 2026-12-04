# Architecture

## Overview

Anagram Freak is organized into independent modules.

## Modules

### Main
Responsible for application flow.

### Arguments
Responsible for parsing command-line arguments.

### Tokenizer
Responsible for processing the input string.

### Anagram Engine
Responsible for anagram detection and grouping.

### Output
Responsible for presenting the results.

## Data Flow

Command Line Arguments
    |
    v
Argument Parser
    |
    v
Input Processing
    |
    v
Tokenizer
    |
    v
Anagram Engine
    |
    v
Output

## Design Principles

- Keep modules independent.
- Separate parsing from anagram logic.
- Separate original input from processed data.
- Keep memory management explicit.
- Handle errors consistently.

## Open Design Decisions

- Input syntax
- Supported separators
- Tokenization rules
- Data structures
- Memory ownership
- Error handling conventions
