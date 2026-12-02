# Foundation Build Validation

The foundation is validated with the same CMake flow used by CI.

## Configure and build

```sh
cmake -S . -B build -DUTS_BUILD_TESTS=ON -DUTS_BUILD_DEMO=ON
cmake --build build --config Release --parallel
```

## Run automated tests and the PACE demo smoke test

```sh
ctest --test-dir build -C Release --output-on-failure
```

CTest runs both `uts_tests` and, when the demo target is enabled, `uts_pace_demo_smoke`.

## CMake presets

The checked-in preset schema is version 3 and therefore requires CMake 3.21 or newer. The base project itself continues to support CMake 3.16 when configured directly without presets.
