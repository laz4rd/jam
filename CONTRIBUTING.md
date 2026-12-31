# Contributing to ESP32 Bluetooth Monitor & Jammer

Thank you for your interest in contributing to this educational project!

## Code of Conduct

Please note that this project aims to remain respectful and constructive. When contributing:

- Be kind and considerate in discussions
- Focus on constructive feedback
- Assume good intentions
- Respect differing technical approaches

## How to Contribute

### Reporting Bugs

If you find a bug:

1. Check existing issues first
2. Provide:
   - ESP32 variant (e.g., ESP32-WROOM-32, ESP32-S3)
   - TFT display model and pin configuration
   - nRF24L01 modules (2.4GHz or 915MHz)
   - Steps to reproduce the issue
   - Expected vs. actual behavior

### Feature Requests

Suggestions are welcome! Please include:

- What problem does it solve?
- Why would it be useful for educational purposes?
- Any technical constraints to consider

### Pull Requests

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Make your changes
4. Test thoroughly on actual hardware
5. Update documentation if needed
6. Submit a pull request

### Commit Messages

Use clear, descriptive commit messages:

```
Add LCD backlight PWM control

- Implement smooth dimming
- Add brightness presets
- Update wiring guide
```

## Style Guidelines

- Follow existing code formatting
- Comment hardware-specific sections
- Keep comments in English
- Include test hardware details in PR descriptions

## Hardware Compatibility

When testing contributions, please document:

- ESP32 board/model
- TFT display model and pinout
- nRF24L01 modules and frequency

This helps ensure contributions work across different hardware configurations.

## Questions?

Open an issue with your question - we'll respond as soon as possible.

---

*Remember: This is an educational project. Always verify RF transmission compliance in your jurisdiction.*
