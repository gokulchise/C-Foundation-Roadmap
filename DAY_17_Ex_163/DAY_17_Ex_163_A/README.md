# Exercise 163 — Platform abstraction using conditional compilation

## Host (C11)
Run from this directory:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror -DTARGET_PLATFORM=1 main.c platform_host.c platform_stm32.c -o ex163
./ex163
```

For Windows, run `ex163.exe` after compilation with MinGW GCC.

An unsupported configuration is intentionally rejected:

```sh
gcc -std=c11 -DTARGET_PLATFORM=3 -c main.c
```

## STM32F407G-DISCOVERY
Create a bare-metal STM32F407VG project using your existing CMSIS startup and linker configuration. Add the three .c files and this directory's include path. Define `TARGET_PLATFORM=2` and `STM32F407xx`. Include the CMSIS Core and STM32F4 CMSIS Device include directories, and compile/link the vendor `system_stm32f4xx.c`, the STM32F407xx startup assembly, and a linker script matching your exact MCU. Select Cortex-M4 Thumb and consistent floating-point ABI options across the project. Build and flash with your normal debugger. No HAL, LL, CubeMX or UART support is required. The vendor files are not bundled here.

Expected physical sequence: all four LEDs on for 1000 ms, all off for 500 ms, green on for 500 ms, green off; then the application sleeps indefinitely. `Platform_Log` is a no-op on STM32. It can later be retargeted to a UART. The host delays are printed rather than actually elapsed. `Platform_Finish` returns on host and sleeps on STM32. The two extra APIs keep application code platform-independent.

Assumptions: active-high board LEDs on PD12–PD15, initialized runtime and correct CMSIS SystemCoreClock, exclusive SysTick ownership, a stable core clock after Platform_Init, single-threaded LED access. SysTick delay is blocking and approximate; long interrupt handlers may cause missed ticks. ODR reports the output latch, not an optical measurement. No hardware verification performed.

## Verification performed
- GCC 14.2.0 host compilation with strict warnings, AddressSanitizer and UndefinedBehaviorSanitizer; all included runtime checks passed.
- Invalid target 3 rejected at preprocessing.
- Clang 17 ARM Cortex-M4 object compilation using a minimal test-only register declaration shim (not vendor CMSIS). No actual STM32 vendor-header build, firmware link, flash or on-board test was performed. The shim is intentionally not distributed.
