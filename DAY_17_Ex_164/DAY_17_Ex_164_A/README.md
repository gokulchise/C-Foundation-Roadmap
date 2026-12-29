# Exercise 164 — Compile-Time Feature Selection and Dependency Validation

Seven C11 source/header files. Host console simulation, not actual peripheral drivers.

## Build (GCC)

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror -Wundef main.c modules.c system.c -o ex164
./ex164
```

Enable all features (telemetry is the only disabled default):

```sh
gcc -std=c11 -DFEATURE_TELEMETRY=1 main.c modules.c system.c -o ex164
./ex164
```

Disable all features:

```sh
gcc -std=c11 -DFEATURE_UART=0 -DFEATURE_I2C=0 -DFEATURE_ADC=0 -DFEATURE_SENSOR=0 -DFEATURE_LOGGING=0 -DFEATURE_TELEMETRY=0 -DFEATURE_WATCHDOG=0 main.c modules.c system.c -o ex164
./ex164
```

Intentional compilation failures:

```sh
gcc -std=c11 -DFEATURE_UART=0 -c main.c
gcc -std=c11 -DFEATURE_ADC=2 -c main.c
gcc -std=c11 -DSENSOR_COUNT=10 -c main.c
gcc -std=c11 -DUART_BAUD_RATE=0 -c main.c
```

Supply the same -D flags to all translation units and rebuild every source after changing configuration. Use integer preprocessor constants for feature flags and integer constant configuration values. Baud rate must be positive and fit uint32_t; no hardware-specific baud-rate feasibility check is intended. Sensor count must be positive and no greater than MAX_SENSOR_COUNT (default 8), which must fit uint32_t. Inactive feature settings are not validated. Console reports remain even when FEATURE_UART and FEATURE_LOGGING are disabled: these are host diagnostic output, independent of simulated modules. System_Run performs one simulated cycle.

## Verification

GCC 14.2.0 on Linux. `verification.txt` records the exhaustive 128-configuration syntax check, three full builds with AddressSanitizer and UndefinedBehaviorSanitizer, executable-symbol verification and extra negative tests. `verify.py` reproduces these tests using Python 3, GCC and GNU nm on Linux. Output text files contain actual captured console output.
