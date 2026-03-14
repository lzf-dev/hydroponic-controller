# Hydroponics Controller - STM32F103C8T6

🌱 Environmental monitoring and control system for hydroponics

## Hardware

| Component | Interface | Pin(s) | Notes |
|-----------|-----------|--------|-------|
| DHT22 | 1-Wire | PA0 | Air temp & humidity |
| DS18B20 | 1-Wire | PA1 | Water temperature |
| TDS Meter | Analog | PA2 | Nutrient concentration |
| 4ch Relay | GPIO | PB12-PB15 | Pump, Light, Fan, Heater |

## Relay Assignments

| Relay | GPIO | Function |
|-------|------|----------|
| K1 | PB12 | Water Pump |
| K2 | PB13 | Grow Light |
| K3 | PB14 | Exhaust Fan |
| K4 | PB15 | Water Heater |

## Build

```bash
make clean
make
make flash   # Uses st-flash (ST-Link)
```

## Wiring Notes

### DHT22
- VCC → 3.3V
- DATA → PA0 (with 4.7kΩ pull-up to 3.3V)
- GND → GND

### DS18B20
- VCC (red) → 3.3V
- DATA (yellow) → PA1 (with 4.7kΩ pull-up to 3.3V)
- GND (black) → GND

### TDS Meter
- VCC → 3.3V (or 5V if module requires)
- Signal → PA2
- GND → GND

### Relay Module (Active LOW typical)
- VCC → 5V (from USB or external)
- IN1-IN4 → PB12-PB15
- GND → GND
- JD-VCC jumper: separate 5V for relay coils recommended

## Status

- [ ] DHT22 driver
- [ ] DS18B20 driver  
- [ ] TDS/ADC reading
- [ ] Relay control
- [ ] UART output
- [ ] Control logic
