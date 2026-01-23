# Integrated Device Driver for Raspberry Pi

A comprehensive Linux kernel module that demonstrates multi-bus peripheral integration on Raspberry Pi, combining I2C, SPI, and UART communication protocols into a single, unified character device driver.

---

## 📝 Project Description

This project implements a production-ready Linux device driver that integrates four different peripherals across three communication buses (I2C, SPI, UART) into a unified character device interface (`/dev/integrated_driver`). The driver demonstrates advanced embedded Linux concepts including:

- **Multi-protocol device integration** combining I2C sensors, SPI storage, and UART communication
- **Device Tree Overlay** configuration for hardware abstraction
- **Probe/Remove lifecycle management** for proper device initialization and cleanup
- **Character device interface** exposing hardware functionality to userspace applications

### Integrated Peripherals

| Peripheral | Bus | Address/Port | Function |
|------------|-----|--------------|----------|
| BMP280 | I2C | 0x76 | Temperature & Pressure Sensor |
| SSD1306 | I2C | 0x3C | OLED Display (128x64) |
| SD Card | SPI | CS0 | Block Storage (Read/Write) |
| UART | Serial | uart1 | Serial Communication (Loopback) |

---

## 🛠️ Technologies Used

| Category | Technology |
|----------|------------|
| **Target Platform** | Raspberry Pi (BCM2835/BCM2711) |
| **Kernel Version** | Linux 6.12.34+rpt-rpi-v8 |
| **Programming Language** | C (Kernel Module) |
| **Build System** | Makefile with Kbuild |
| **Device Configuration** | Device Tree Overlay (DTS/DTB) |
| **I2C Framework** | Linux I2C Subsystem (`i2c_driver`) |
| **SPI Framework** | Linux SPI Subsystem (`spi_driver`) |
| **UART Framework** | Linux Serdev Subsystem (`serdev_device_driver`) |
| **Character Device** | Linux Character Device API (`cdev`, `file_operations`) |

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              USER SPACE                                     │
├─────────────────────────────────────────────────────────────────────────────┤
│   ┌──────────────┐    ┌──────────────┐                                      │
│   │  user_app.c  │    │ user_app2.c  │    Userspace Applications            │
│   └──────┬───────┘    └──────┬───────┘                                      │
│          │                   │                                              │
│          └─────────┬─────────┘                                              │
│                    │  open() / read() / close()                             │
│                    ▼                                                        │
│          ┌────────────────────────┐                                         │
│          │ /dev/integrated_driver │  Character Device Interface             │
│          └────────────────────────┘                                         │
├─────────────────────────────────────────────────────────────────────────────┤
│                              KERNEL SPACE                                   │
├─────────────────────────────────────────────────────────────────────────────┤
│          ┌─────────────────────────────────────────────────────────┐        │
│          │              integrated_Driver.ko                       │        │
│          │         (Loadable Kernel Module)                        │        │
│          ├─────────────────────────────────────────────────────────┤        │
│          │  ┌─────────────┐  ┌───────────────┐  ┌───────────────┐  │        │
│          │  │ i2c_driver  │  │  spi_driver   │  │ serdev_driver │  │        │
│          │  │  (BMP280)   │  │   (SD Card)   │  │    (UART)     │  │        │
│          │  └──────┬──────┘  └───────┬───────┘  └───────┬───────┘  │        │
│          │         │                 │                  │          │        │
│          │  ┌──────┴──────┐          │                  │          │        │
│          │  │ i2c_driver  │          │                  │          │        │
│          │  │  (SSD1306)  │          │                  │          │        │
│          │  └──────┬──────┘          │                  │          │        │
│          └─────────┼─────────────────┼──────────────────┼──────────┘        │
│                    │                 │                  │                   │
│          ┌─────────▼─────────────────▼──────────────────▼──────────┐        │
│          │            Linux Kernel Subsystems                      │        │
│          │     (I2C Core)      (SPI Core)      (Serdev Core)       │        │
│          └─────────┬─────────────────┬──────────────────┬──────────┘        │
├────────────────────┼─────────────────┼──────────────────┼───────────────────┤
│                    │                 │                  │                   │
│                    ▼                 ▼                  ▼                   │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │                      HARDWARE (Raspberry Pi)                         │   │
│  │  ┌─────────┐      ┌─────────┐      ┌──────────┐      ┌─────────────┐ │   │
│  │  │ BMP280  │      │ SSD1306 │      │ SD Card  │      │  UART Loop  │ │   │
│  │  │ (I2C)   │      │ (I2C)   │      │  (SPI)   │      │  (Serial)   │ │   │
│  │  │ 0x76    │      │ 0x3C    │      │   CS0    │      │   uart1     │ │   │
│  │  └─────────┘      └─────────┘      └──────────┘      └─────────────┘ │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────────────────┘
```

### Data Flow

1. **User Application** opens `/dev/integrated_driver` and initiates a `read()` call
2. **Kernel Module** reads temperature and pressure from BMP280 via I2C
3. **OLED Display** is updated with sensor readings via I2C
4. **UART Loopback** sends and receives data through serial port
5. **SD Card** writes and reads a data block via SPI
6. **Aggregated Data** is returned to userspace containing all peripheral outputs

---

## 💡 Key Skills Demonstrated

### Linux Kernel Development
- Writing loadable kernel modules (LKM) with `module_init`/`module_exit`
- Implementing character device drivers with `cdev`, `file_operations`
- Device node creation with `class_create`, `device_create`
- Kernel memory management and userspace data transfer (`copy_to_user`)

### Device Driver Subsystems
- **I2C Driver Development**: Probe/remove callbacks, SMBus operations, multi-device handling
- **SPI Driver Development**: Full-duplex communication, command sequences, block operations
- **Serial (Serdev) Driver**: Receive buffer handling, asynchronous communication

### Hardware Protocol Implementation
- **BMP280 Sensor**: Calibration data parsing, temperature/pressure compensation algorithms
- **SSD1306 OLED**: Display initialization sequences, font rendering, cursor positioning
- **SD Card SPI Mode**: Complete initialization sequence (CMD0, CMD8, ACMD41, CMD58), block read (CMD17), block write (CMD24)

### Device Tree Configuration
- Device Tree Overlay (DTO) syntax and structure
- Multi-bus peripheral binding
- Fragment-based hardware configuration

### Build System
- Kbuild integration for out-of-tree kernel modules
- Device Tree Compiler (DTC) integration
- Cross-compilation ready Makefile

---

## 📁 Project Structure

```
integrated-device-driver/
├── integrated_Driver.c       # Main kernel module source (1100+ LOC)
│   ├── BMP280 Functions      # I2C sensor driver implementation
│   ├── SSD1306 Functions     # I2C OLED display driver
│   ├── UART Functions        # Serdev-based serial driver
│   ├── SPI SD Card Functions # SPI-based SD card driver
│   └── Device File Ops       # Character device interface
│
├── integrated_driver.dts     # Device Tree Overlay source
│   └── Defines I2C, SPI, UART device bindings
│
├── Makefile                  # Build system
│   ├── module: Builds .ko kernel module
│   ├── dt: Compiles .dtbo overlay
│   └── clean: Removes build artifacts
│
├── user_app.c                # Basic userspace test application
│   └── Continuous sensor reading with 1s interval
│
├── user_app2.c               # Enhanced userspace application
│   └── Live terminal display with cursor control
│
└── README.md                 # Project documentation
```

### File Details

| File | Description | Size |
|------|-------------|------|
| `integrated_Driver.c` | Core kernel module implementing all drivers | ~33KB |
| `integrated_driver.dts` | Device Tree Overlay for hardware configuration | ~1KB |
| `Makefile` | Build automation for module and DTB | ~300B |
| `user_app.c` | Simple userspace reader application | ~1KB |
| `user_app2.c` | Enhanced userspace app with live display | ~1KB |

---

## 🚀 Building and Running

### Prerequisites

```bash
# Install kernel headers and device tree compiler
sudo apt-get install raspberrypi-kernel-headers device-tree-compiler
```

### Build the Module

```bash
# Build both kernel module and device tree overlay
make all

# Or build separately
make module   # Builds integrated_Driver.ko
make dt       # Builds integrated_driver.dtbo
```

### Load the Driver

```bash
# Load the device tree overlay
sudo dtoverlay integrated_driver.dtbo

# Insert the kernel module
sudo insmod integrated_Driver.ko

# Verify module is loaded
lsmod | grep integrated

# Check kernel messages
dmesg | tail -20
```

### Run Userspace Application

```bash
# Compile user application
gcc -o user_app user_app.c

# Run (requires root for device access)
sudo ./user_app
```

### Unload the Driver

```bash
sudo rmmod integrated_Driver
```

---

## 📚 What I Learned

### Deep Understanding of Linux Kernel Internals
- How the Linux kernel manages hardware through subsystem abstraction layers
- The probe/remove lifecycle model for device drivers
- Kernel APIs for memory allocation, sleeping, and synchronization

### Multi-Protocol Embedded Systems
- Differences between synchronous (I2C, SPI) and asynchronous (UART) protocols
- Protocol-specific initialization sequences and timing requirements
- Integrating multiple communication buses in a single cohesive driver

### Hardware-Software Interface
- Reading datasheets and implementing sensor compensation algorithms
- Display controller programming with command/data modes
- SD card initialization in SPI mode with proper command sequences

### Device Tree and Hardware Abstraction
- How Device Tree separates hardware configuration from driver code
- Writing overlay fragments for different bus types
- The binding between `compatible` strings and driver probe functions

### Character Device Development
- Creating user-accessible device files in `/dev`
- Implementing `open`, `read`, `release` file operations
- Safe data transfer between kernel and userspace

### Build System Integration
- Kbuild system for out-of-tree kernel module compilation
- Device Tree Compiler (DTC) workflow
- Managing kernel module dependencies and symbols

> *This project demonstrates practical skills in embedded Linux driver development,  
> showcasing multi-bus peripheral integration on the Raspberry Pi platform.*
