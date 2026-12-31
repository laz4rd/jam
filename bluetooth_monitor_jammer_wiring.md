# ESP32 Bluetooth Monitor & Jammer - Wiring Guide

## Components Required
- ESP32 development board
- 3.5" SPI TFT Display
- 2x nRF24L01 Modules
- SPI cable (SPI-MOSI/SCLK) or header adapter for nRF24L01 modules
- 220Ω resistor for TFT LED backlight (if not built-in)

## Pin Configuration (Sketch Default)

### nRF24L01 A (Monitor)
| Signal | Pin | Function |
|--------|-----|----------|
| VCC    | 3.3V | Power |
| GND    | GND  | Ground |
| MOSI   | 26   | Data Out |
| MISO   | 27   | Data In |
| SCK    | 32   | Clock |
| CE     | 33   | Chip Enable |
| CSN    | 25   | Chip Select |

### nRF24L01 B (Jammer)
| Signal | Pin | Function |
|--------|-----|----------|
| VCC    | 3.3V | Power |
| GND    | GND  | Ground |
| MOSI   | 26   | Data Out |
| MISO   | 27   | Data In |
| SCK    | 32   | Clock |
| CE     | 35   | Chip Enable (different from A) |
| CSN    | 34   | Chip Select (different from A) |

> **Note:** Both nRF24L01 modules share SPI pins (MOSI, MISO, SCK). The sketch uses different CE, CSN, and CE pins to multiplex between them.

### SPI TFT 3.5" Display
| Signal | Pin | Function |
|--------|-----|----------|
| VCC    | 3.3V or 5V | Power (check display specs) |
| GND    | GND  | Ground |
| MOSI   | 23   | Data Out |
| SCLK   | 18   | Clock |
| CS     | 48   | Chip Select |
| D/C    | 47   | Data/Command |
| RST    | 49   | Reset |
| LED    | 17   | Backlight control (optional) |

## Wiring Diagram

```
                    +------------------+
                    |     ESP32        |
                    |                  |
    3.3V ──────────┬───────────────────┼───────────────────┐
                   │                   │                   │
                   │                   │                   │
    GND ───────────┼───────────────────┼───────────────────┼───────────────────┐
                   │                   │                   │                   │
                   │                   │                   │                   │
                   │                   │                   │                   │
              ┌────▼────────┐     ┌────▼────────┐     ┌────▼────────┐     ┌────▼────────┐
              │  nRF24L01 A  │     │  nRF24L01 B  │     │    TFT     │     │    TFT     │
              │   Monitor   │     │   Jammer     │     │    Display  │     │   Backlight│
              └─────────────┘     └─────────────┘     └─────────────┘     └─────────────┘
                   │                   │                   │                   │
                   │                   │                   │                   │
                   │                   │                   │                   │
    MOSI (26) ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    MISO (27) ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    SCK (32)  ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    CE (33)   ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    CS (25)    ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
                   │                   │                   │                   │
    CE (35)   ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    CS (34)    ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
                   │                   │                   │                   │
    MOSI (23) ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    SCLK (18) ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    CS (48)   ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    DC (47)   ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    RST (49)  ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
    LED (17)  ─────┼───────────────────┼───────────────────┤                   │
                   │                   │                   │                   │
                   │                   │                   │                   │
```

## Assembly Steps

1. **Mount the TFT Display:**
   - Secure the 3.5" display to your enclosure or breadboard
   - Solder wires to display pins or use a header adapter
   - Connect power and ground first

2. **Wire the nRF24L01 Modules:**
   - Use SPI cables (SPI-MOSI/SCLK) if available
   - If using direct wiring, ensure MOSI/MISO/SCK are solid connections
   - Label the CE and CS pins clearly to avoid confusion

3. **Connect ESP32:**
   - Connect all 3.3V and GND lines first
   - Double-check pin numbers before connecting
   - Verify no short circuits with a multimeter

4. **Test the Setup:**
   - Upload the sketch
   - Open Serial Monitor (115200 baud)
   - Press 'X' to see the boot menu

## Troubleshooting

| Issue | Solution |
|-------|----------|
| "nRF init failed" | Check SPI pin connections, ensure CE/CS pins are different |
| Display blank | Verify TFT_CS, DC, RST pins, check power voltage |
| No RF activity | Confirm nRF24L01 modules are connected to 2.4GHz (not 915MHz) |
| Packet count = 0 | Check antenna connections, try different channel |
| Jammer not activating | Verify CE/CS pins for jammer are correctly wired |

## Alternative Pin Mappings

If your ESP32 board has different available pins, here are compatible alternatives:

**For nRF24L01:**
- SPI pins can be: SCK=18, MOSI=23, MISO=19 (standard ESP32 SPI)
- CE/CS can be any GPIO not used by other peripherals

**For TFT:**
- CS can be: 4, 5, 15, 21, 22 (any available GPIO)
- DC can be: 2, 3, 12, 13, 14 (any available GPIO)

Just update the corresponding pin defines in `bluetooth_monitor_jammer.ino`.

---

*Created for educational RF monitoring and jamming demonstration*
