# Libft edge-case tests

Run `make test-edge-cases` from the repository root. The target builds the
library with its existing Makefile, then checks allocation overflow, zeroed
allocation, empty and delimiter-only splits, and overlapping memory moves.

The tests are supplementary to the existing `tester/` suite and do not change
its dependencies or execution path.
