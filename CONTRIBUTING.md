# Contributing

Keep changes focused on existing Signova operations. Preserve the public C99 contract, add regression tests for confirmed defects, and update documentation when behavior or integration changes.

Build and run tests with:

```sh
cmake -S . -B build -DSIGNOVA_BUILD_TESTS=ON -DSIGNOVA_STRICT_WARNINGS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Use separate Debug and Release build directories. Do not weaken tests to hide failures.
