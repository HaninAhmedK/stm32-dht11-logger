# STM32 Temperature Data Logger

A robust, data logging system built from scratch for the STM32F401RE Nucleo-64. This project features a completely non-blocking architecture, custom hardware drivers, persistent flash storage, and interactive data extraction via UART.

## 🚀 Features

* **Custom Bare-Metal Drivers:** Zero reliance on external community libraries. Features custom-written drivers for the W25Q64 SPI Flash, DHT11 proprietary single-wire protocol, and HD44780 LCD (4-bit parallel mode).
* **Non-Blocking Scheduler:** Utilizes the STM32 SysTick (`HAL_GetTick()`) to execute precise 1-minute logging intervals without freezing the CPU, allowing for continuous LCD updates and responsive UART polling.
* **Microsecond Precision Timing:** Configures a dedicated hardware timer (`TIM10` running at 16MHz) for the strict microsecond pulse-width measurements required by the DHT11 sensor.
* **Non-Volatile Boot Recovery:** Automatically scans the 8MB external flash memory on startup to locate the first empty memory block (`0xFFFFFFFF`), preventing data overwriting after a power loss or physical reset.
* **UART CSV Data Extraction:** Includes a lightweight serial command listener. Sending the character `d` over the ST-LINK Virtual COM Port instantly streams the entire flash memory history back to the terminal as a cleanly formatted `.csv` file.

## 🛠️ Hardware Requirements

* **Microcontroller:** STM32F401RE Nucleo-64
* **Sensor:** DHT11 Temperature and Humidity Sensor
* **Storage:** W25Q64 8MB SPI Flash Memory
* **Display:** 16x2 Character LCD (Standard HD44780)
* **Misc:** 10k Potentiometer (for LCD contrast), Jumper Wires

## 🔌 Pinout & Wiring Guide

### W25Q64 SPI Flash (SPI1)
| W25Q64 Pin | STM32 Pin | Note |
| :--- | :--- | :--- |
| CS / CE | PA4 | GPIO Output (Active Low) |
| CLK | PA5 | SPI1_SCK |
| DO / MISO | PA6 | SPI1_MISO |
| DI / MOSI | PA7 | SPI1_MOSI |
| VCC | 3.3V | **DO NOT USE 5V** |
| GND | GND | |
| WP / HOLD | 3.3V | Pulled HIGH to disable |

### DHT11 Sensor
| DHT11 Pin | STM32 Pin | Note |
| :--- | :--- | :--- |
| Data | PA0 | Dynamically toggles Input/Output |
| VCC | 3.3V / 5V | |
| GND | GND | |

### 16x2 LCD (4-Bit Parallel Mode)
| LCD Pin | STM32 Pin | Note |
| :--- | :--- | :--- |
| 1 (VSS) | GND | |
| 2 (VDD) | 5V | |
| 3 (V0) | Potentiometer | Wiper pin of 10k pot |
| 4 (RS) | PC0 | GPIO Output |
| 5 (RW) | GND | Tied to ground (Write only) |
| 6 (EN) | PC1 | GPIO Output |
| 11 (D4) | PC2 | GPIO Output |
| 12 (D5) | PC3 | GPIO Output |
| 13 (D6) | PC4 | GPIO Output |
| 14 (D7) | PC5 | GPIO Output |
| 15 (A) | 5V | Backlight Anode |
| 16 (K) | GND | Backlight Cathode |

### Serial Interface (Virtual COM)
| UART Pin | STM32 Pin | Note |
| :--- | :--- | :--- |
| USART2_TX | PA2 | Routed via USB ST-LINK |
| USART2_RX | PA3 | Routed via USB ST-LINK |

## 💻 Building and Flashing

1.  Clone this repository to your local machine.
2.  Open the project folder using **STM32CubeIDE**.
3.  Ensure the `.ioc` file is present to load the hardware configuration.
4.  Build the project (`Project -> Build All` or the Hammer icon).
5.  Connect your STM32 Nucleo board via USB and click **Debug** or **Run** to flash the firmware.

## 📊 Using the CLI (Command Line Interface)

Once the board is running, the LCD will immediately begin displaying live telemetry. To extract the stored historical data:

1.  Open a Serial Terminal (PuTTY, Tera Term, VS Code Serial Monitor).
2.  Connect to the **STMicroelectronics STLink Virtual COM Port**.
3.  Set the Baud Rate to **115200** (8 data bits, 1 stop bit, no parity).
4.  Type the letter `d` to trigger the CSV dump. The board will output:

```csv
--- BEGIN CSV DATA DUMP ---
Log_Index,Temperature_C,Humidity_%,Status
1,24,45,0x00
2,24,46,0x00
3,25,46,0x00
--- END OF DATA ---
