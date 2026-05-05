# ESPHome HLK-LD2451 External Component

This is a first-pass ESPHome external component for the Hi-Link HLK-LD2451
vehicle radar module.

The LD2451 is similar in spirit to the LD2450, but it uses a different UART
reporting protocol and defaults to `115200` baud, `8N1`.

## Example

```yaml
external_components:
  - source:
      type: local
      path: .
    components: [ld2451]

uart:
  id: ld2451_uart
  tx_pin: GPIO17
  rx_pin: GPIO16
  baud_rate: 115200
  parity: NONE
  stop_bits: 1

ld2451:
  id: ld2451_radar
  uart_id: ld2451_uart
  throttle: 1000ms

binary_sensor:
  - platform: ld2451
    ld2451_id: ld2451_radar
    has_target:
      name: LD2451 Target
    approaching_target:
      name: LD2451 Approaching Target

sensor:
  - platform: ld2451
    ld2451_id: ld2451_radar
    target_count:
      name: LD2451 Target Count
    approaching:
      name: LD2451 Approaching Alarm
    target_1:
      angle:
        name: LD2451 Target 1 Angle
      distance:
        name: LD2451 Target 1 Distance
      speed:
        name: LD2451 Target 1 Speed
      snr:
        name: LD2451 Target 1 SNR
    target_2:
      angle:
        name: LD2451 Target 2 Angle
      distance:
        name: LD2451 Target 2 Distance
      speed:
        name: LD2451 Target 2 Speed
      snr:
        name: LD2451 Target 2 SNR
    target_3:
      angle:
        name: LD2451 Target 3 Angle
      distance:
        name: LD2451 Target 3 Distance
      speed:
        name: LD2451 Target 3 Speed
      snr:
        name: LD2451 Target 3 SNR
    # target_4 and target_5 use the same keys if your module reports them.

text_sensor:
  - platform: ld2451
    ld2451_id: ld2451_radar
    target_1:
      direction:
        name: LD2451 Target 1 Direction
    target_2:
      direction:
        name: LD2451 Target 2 Direction
    target_3:
      direction:
        name: LD2451 Target 3 Direction

button:
  - platform: ld2451
    ld2451_id: ld2451_radar
    restart:
      name: LD2451 Restart
    factory_reset:
      name: LD2451 Factory Reset
```

## Reported Values

Each LD2451 target, `target_1` through `target_5`, reports:

- `angle`: degrees, calculated as raw angle byte minus `0x80`
- `distance`: meters
- `direction`: `Approaching`, `Moving away`, or `NA`
- `speed`: km/h
- `snr`: signal-to-noise ratio, 0 to 255

## Notes

- The module should be powered from `5V` with enough current available.
- The UART logic level is `3.3V`.
- Use a hardware UART where possible.
- The parser is based on the published LD2451 serial protocol frame:
  `F4 F3 F2 F1`, 2-byte little-endian payload length, payload, `F8 F7 F6 F5`.
