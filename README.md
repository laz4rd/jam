# ESP32 Bluetooth Monitor & Jammer

Educational RF monitoring and jamming demonstration for ESP32-based hardware.

## ⚠️ Legal Notice

This project is provided for **educational purposes only**. Intentional RF transmission, especially in the 2.4GHz ISM band used by Bluetooth and WiFi, may be illegal in your jurisdiction without proper licensing. Always:

- Verify your local regulations before testing
- Use minimal transmit power (configured as `RF24_PA_LOW`)
- Limit jammer duty cycle (30% implemented)
- Never direct transmissions at critical infrastructure

## Features

- **Monitor Mode**: Sniffs 2.4GHz RF traffic via nRF24L01, displays packet hex dumps, and tracks CRC/frequency errors
- **Jammer Mode**: Controlled 3-second burst cycles with safety duty cycling
- **TFT Display**: Real-time statistics and operational feedback on 3.5" SPI display
- **Dual nRF24L01**: Separate modules for monitoring and jamming with hardware SPI multiplexing

## Hardware Requirements

| Component | Quantity |
|-----------|----------|
| ESP32 development board | 1 |
| SPI TFT 3.5" display | 1 |
| nRF24L01 module | 2 (2.4GHz frequency) |
| SPI cable or header adapter | Optional |
| 220Ω resistor | Optional (for TFT backlight) |

## Quick Start

1. **Wire your hardware** according to `bluetooth_monitor_jammer_wiring.md`
2. **Install Arduino IDE** and the required libraries:
   - `TFT_eSPI`
   - `nRF24L01` by Nordic
3. **Upload the sketch** to your ESP32
4. **Open Serial Monitor** at 115200 baud
5. **Press keys**:
   - `M` - Enter monitor mode
   - `J` - Enter jammer mode
   - `X` - Exit all modes

## Configuration

Edit `bluetooth_monitor_jammer.ino` to customize:

```cpp
// Monitor mode
#define MONITOR_INTERVAL_MS  100
#define MONITOR_WINDOW_MS    60000
#define PACKET_SIZE          32

// Jammer mode
#define JAMMER_CYCLE_MS      10000     // 10 second cycle
#define JAMMER_BURST_MS      3000      // 3 second burst
#define JAMMER_DUTY_CYCLE    0.30      // 30% duty cycle (safety)
#define JAMMER_TX_POWER_DBM  -1         // Low power
```

## Project Structure

```
jam/
├── LICENSE                      # MIT License
├── README.md                    # This file
├── bluetooth_monitor_jammer.ino # Main Arduino sketch
└── bluetooth_monitor_jammer_wiring.md # Complete wiring guide
```

## Troubleshooting

| Issue | Solution |
|-------|----------|
| "nRF init failed" | Check SPI pin connections, verify CE/CS pins are different |
| Display blank | Verify TFT_CS, DC, RST pins, check power voltage |
| No RF activity | Confirm nRF24L01 modules use 2.4GHz (not 915MHz) |
| Jammer not activating | Verify jammer CE/CS pins are correctly wired |

## License

This project is open-source and available under the [MIT License](LICENSE).

## Credits

- **Original Design**: laz4rd - Educational RF monitoring and jamming prototype
- **Contributors**: See [CONTRIBUTING.md](CONTRIBUTING.md)

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines on how to contribute to this project.

## Security

This firmware intentionally transmits RF signals. Users are responsible for ensuring compliance with all applicable radio frequency regulations in their region.
