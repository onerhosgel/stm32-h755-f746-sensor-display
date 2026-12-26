# STM32H755 Sensor Node + STM32F746G TouchGFX Display

A two-board embedded system. An STM32H755 reads temperature, humidity, pressure and color sensors over I2C and sends the measurements over UART to an STM32F746G-DISCO board, which shows them live on its LCD with a TouchGFX interface.

[![Demo](docs/images/demo.webp)](docs/video/demo.mp4?raw=true)

The preview is sped up 3x. [Download the full video (8 MB)](docs/video/demo.mp4?raw=true)

## System overview

```text
TH09C    (temperature, humidity) --+
BMP180   (pressure)              --+-- I2C1 --> STM32H755 -- UART --> STM32F746G-DISCO --> TouchGFX LCD
TCS34725 (RGB color)             --+
```

## Wiring

| From | To |
| --- | --- |
| Sensors SCL | STM32H755 PB8 (I2C1_SCL) |
| Sensors SDA | STM32H755 PB9 (I2C1_SDA) |
| STM32H755 PB6 (USART1_TX) | STM32F746G PC7 / D0 (USART6_RX) |
| STM32H755 GND | STM32F746G GND |

The I2C bus uses pull-up resistors on SDA and SCL.

| Sensor | 7-bit I2C address |
| --- | --- |
| TH09C | 0x43 |
| BMP180 | 0x77 |
| TCS34725 | 0x29 |

## UART protocol

115200 baud, 8N1. A new packet is sent after each sensor read, followed by a 500 ms delay:

```text
$TEMP,HUM,PRESS,R,G,B,CLEAR*\r\n
```

Temperature, humidity and pressure are sent as integers multiplied by 10. Example:

```text
$254,522,10030,31,41,32,101*   ->  25.4 °C, 52.2 %RH, 1003.0 hPa
```

## How it works

**STM32H755 (Cortex-M7 core)**: `sensor_manager` reads the three sensors through separate I2C drivers. If the BMP180 or TCS34725 fails to initialize, it is tried again on the next cycle. `main.c` builds and transmits the packet.

**STM32F746G**: USART6 is configured at register level. A receive interrupt parses the packet byte by byte and accepts it only if all seven fields are present. The TouchGFX view refreshes when a new packet arrives.

**Color detection**: the dominant RGB channel is shown as red, green or blue (`Kirmizi`, `Yesil`, `Mavi`). If the light is too low, or the difference between the highest and lowest channel is under 35% of the highest, the screen shows `--`.

## Code structure

```text
STM32H755_SensorNode/CM7/Core/   sensor drivers, sensor_manager, packet transmission
STM32F746G_Display/Core/         USART6 receiver and packet parser (main.c)
STM32F746G_Display/TouchGFX/gui/ screen code
```

`uart_packet` (a DMA-based sender) and `frequency_meter` (timer input capture) are also in the H755 project but are not used by the current main loop.

## Building

1. Open `STM32F746G_Display/TouchGFX/HelloWorld.touchgfx` in TouchGFX Designer (4.26.1) and generate the code. The generated files and the TouchGFX library are not stored in this repository.
2. Build and flash each project with STM32CubeIDE.

## Tools

STM32CubeMX, STM32CubeIDE, STM32 HAL, TouchGFX Designer, FreeRTOS, Git

## Author

Öner Hoşgel, Electrical-Electronics Engineering
