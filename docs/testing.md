# Testing Strategy

## Test Structure

Each major module has its own test file.

- test_args.c
- test_tokenize.c
- test_anagram.c
- test_output.c

## Unit Tests

Test individual functions independently.

## Integration Tests

Test communication between multiple modules.

## Test Fixtures

Static test input files are stored in tests/fixtures/.

## Failure Cases

Tests should cover:

- Valid input
- Invalid input
- Empty input
- Boundary conditions
- Memory allocation failures

## Memory Testing

Use AddressSanitizer and Valgrind to detect memory errors.
