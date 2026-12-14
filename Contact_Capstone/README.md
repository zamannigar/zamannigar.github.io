# CS 499 Contact Service: Software Engineering Enhancement

## Structure
- `original/`: unchanged source and JUnit tests from the uploaded CS-320 artifact.
- `enhanced/src/main/java/contact/`: revised production Java classes.
- `enhanced/src/test/java/contact/`: original JUnit tests plus new enhancement tests.

## Enhancements
1. Extracted in-memory persistence into `ContactRepository`, separating storage from service logic.
2. Added case-insensitive partial-name search and partial-phone search, with deterministic ordering.
3. Strengthened validation to reject blank IDs, names, and addresses.
4. Added JUnit 5 coverage for search, invalid inputs, duplicates, and missing records.

## Tradeoffs and limitations
- The repository remains in-memory; data is lost when the application stops.
- Search is a linear scan O(n), followed by O(k log k) sorting for k matches; appropriate for small collections, not optimized for large datasets.
- The service returns mutable Contact objects for compatibility with the original interface.
- Search is not a user interface. It is an application service method.

## Running tests
The project uses JUnit 5. If Maven is available, run `mvn test` from `enhanced/`.
The original code is preserved for before/after comparison.
