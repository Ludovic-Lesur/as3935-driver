# Description

This repository contains the **AS3935** lightning sensor driver.

# Dependencies

The driver relies on:

* An external `types.h` header file defining the **standard C types** of the targeted MCU.
* The **embedded utility functions** defined in the [embedded-utils](https://github.com/Ludovic-Lesur/embedded-utils) repository.

Here is the versions compatibility table:

| **as3935-driver** | **embedded-utils** |
|:---:|:---:|
| [sw1.0](https://github.com/Ludovic-Lesur/as3935-driver/releases/tag/sw1.0) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |

# Compilation flags

| **Flag name** | **Value** | **Description** |
|:---:|:---:|:---:|
| `AS3935_DRIVER_DISABLE_FLAGS_FILE` | `defined` / `undefined` | Disable the `as3935_driver_flags.h` header file inclusion when compilation flags are given in the project settings or by command line. |
| `AS3935_DRIVER_DISABLE` | `defined` / `undefined` | Disable the AHT2x driver. |
| `AS3935_DRIVER_GPIO_ERROR_BASE_LAST` | `<value>` | Last error base of the low level GPIO driver. |
| `AS3935_DRIVER_I2C_ERROR_BASE_LAST` | `<value>` | Last error base of the low level I2C driver. |
| `AS3935_DRIVER_DELAY_ERROR_BASE_LAST` | `<value>` | Last error base of the low level delay driver. |
| `AS3935_DRIVER_MODE_INDOOR` | `defined` / `undefined` | Use indoor mode if defined. |
| `AS3935_NOISE_FLOOR_LEVEL` | `<value>` | Noise floor level setting (see datasheet). |
| `AS3935_WATCHDOG_THRESHOLD` | `<value>` | Watchdog threshold setting (see datasheet). |
| `AS3935_MINIMUM_NUMBER_OF_LIGHTNING` | `<value>` | Minimum number of lightning setting (see datasheet). |
| `AS3935_SPIKE_REJECTION` | `<value>` | Spike rejection setting (see datasheet). |

# Build

A static library can be compiled by command line with `cmake`.

```bash
mkdir build
cd build
cmake -DCMAKE_TOOLCHAIN_FILE="<toolchain_file_path>" \
      -DTOOLCHAIN_PATH="<arm-none-eabi-gcc_path>" \
      -DTYPES_PATH="<types_file_path>" \
      -DEMBEDDED_UTILS_PATH="<embedded-utils_path>" \
      -DAS3935_DRIVER_GPIO_ERROR_BASE_LAST=0 \
      -DAS3935_DRIVER_I2C_ERROR_BASE_LAST=0 \
      -DAS3935_DRIVER_DELAY_ERROR_BASE_LAST=0 \
      -DAS3935_DRIVER_MODE_INDOOR=OFF \
      -DAS3935_NOISE_FLOOR_LEVEL=2 \
      -DAS3935_WATCHDOG_THRESHOLD=2 \
      -DAS3935_MINIMUM_NUMBER_OF_LIGHTNING=0 \
      -DAS3935_SPIKE_REJECTION=2 \
      -G "Unix Makefiles" ..
make all
```
