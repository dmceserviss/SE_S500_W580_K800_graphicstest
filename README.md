# Sony Ericsson K800i / S500i / W580i LCD Library for Arduino

Arduino library for **2.0" TFT LCD displays (240×320)** from Sony Ericsson **K800i, K790i, S500i, and W580i** phones based on the **Renesas R61505** driver (`ID = 0x1505`, compatible with the Renesas R615xx series).

To work with this, you need to install the Adafruit_GFX library.

Tested in the **Arduino IDE** using an **STM32F103C8T6 (Blue Pill)** board.

## Usage

To select your display model and orientation, uncomment the appropriate line in your sketch:

```cpp
// tft.begin(LCD_S500_NORM);   // S500i / W580i normal
// tft.begin(LCD_S500_MIRROR); // S500i / W580i mirror-like
// tft.begin(LCD_K800_NORM);   // K800i / K790i normal
tft.begin(LCD_K800_MIRROR);    // K800i / K790i mirror-like
```

## Wiring / Pinout

### Sony Ericsson S500i / W580i LCD

| LCD Pin | Signal | STM32 Pin | Notes |
| :---: | :--- | :---: | :--- |
| 1 | LED - | `GND` | |
| 2 | LED + | `12–13V` | ~150 mA |
| 3 | GND | `GND` | |
| 4 | RST | `PB0` | |
| 5 | RS | `PB10` | |
| 6 | RD | `PB12` | |
| 7 | WR | `PB11` | |
| 8 | FMARK | — | Not connected |
| 9 | D7 | `PA7` | |
| 10 | D6 | `PA6` | |
| 11 | D5 | `PA5` | |
| 12 | GND | `GND` | |
| 13 | GND | `GND` | |
| 14 | D4 | `PA4` | |
| 15 | GND | `GND` | |
| 16 | D3 | `PA3` | |
| 17 | D2 | `PA2` | |
| 18 | GND | `GND` | |
| 19 | D1 | `PA1` | |
| 20 | D0 | `PA0` | |
| 21 | GND | `GND` | |
| 22 | 1V8 | `3V3` | |
| 23 | CS | `PB1` | |
| 24 | 2V8 | `3V3` | |

### Sony Ericsson K800i LCD

| LCD Pin | Signal | STM32 Pin | Notes |
| :---: | :--- | :---: | :--- |
| 1 | ANODE | — | Backlight LED anode (external driver) |
| 2 | NC | — | Not connected |
| 3 | VDIG | `3V3` | |
| 4 | VDDE18 | `3V3` | |
| 5 | VSS | `GND` | |
| 6 | RESET | `PB0` | |
| 7 | CS | `PB1` | |
| 8 | WR | `PB11` | |
| 9 | D0 | `PA0` | |
| 10 | D2 | `PA2` | |
| 11 | D4 | `PA4` | |
| 12 | D6 | `PA6` | |
| 13 | VSS | `GND` | |
| 14 | VSS | `GND` | |
| 15 | D7 | `PA7` | |
| 16 | D5 | `PA5` | |
| 17 | D3 | `PA3` | |
| 18 | D1 | `PA1` | |
| 19 | RD | `PB12` | |
| 20 | RS | `PB10` | |
| 21 | VSYNC | — | Not connected |
| 22 | VSS | `GND` | |
| 23 | NC | — | Not connected |
| 24 | VDIG | `3V3` | |
| 25 | NC | — | Not connected |
| 26 | CATHODE | — | Backlight LED cathode (external driver) |

## Photos

### Sony Ericsson S500i / W580i LCD
<img src="SE_S500_W580_K800_graphicstest/images/LCD SE-S500.jpg" alt="Sony Ericsson S500i LCD" width="400">

### Sony Ericsson K800i LCD
<img src="SE_S500_W580_K800_graphicstest/images/LCD SE-K800.jpg" alt="Sony Ericsson K800i LCD" width="400">



https://youtu.be/YQ4JUdtDCLg

