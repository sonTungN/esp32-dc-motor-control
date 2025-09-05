## 04-DCMotorControl (ESP32 + 4x DC Motors w/ Encoders + 4x IBT-2)

This project runs on an ESP32 (Arduino framework) to control a mecanum-wheel robot with 4 DC motors, 4 IBT-2 H-bridge drivers, and 4 quadrature encoders. The ESP32 exposes a simple serial protocol so a Raspberry Pi 5 (or any host) can command wheel speeds.

### Hardware

- ESP32 DevKit (board: `esp32dev`)
- 4x DC motors with quadrature encoders
- 4x IBT-2 motor drivers (1 per wheel)
- Mecanum chassis (Front-Left, Front-Right, Back-Left, Back-Right)

### Software

- PlatformIO (Arduino framework)
- Libraries (declared in `platformio.ini`):
  - `madhephaestus/ESP32Encoder` (^0.11.7)
  - `br3ttb/PID` (^1.2.1)

### Pin and PWM mapping

All pin/channel assignments are placeholders for demo. Replace with real wiring in `include/MySetup.h`.

Encoders:

- `ENC_FL_A`, `ENC_FL_B`
- `ENC_FR_A`, `ENC_FR_B`
- `ENC_BL_A`, `ENC_BL_B`
- `ENC_BR_A`, `ENC_BR_B`

Motors (IBT-2 inputs):

- `MOTOR_FL_A`, `MOTOR_FL_B`
- `MOTOR_FR_A`, `MOTOR_FR_B`
- `MOTOR_BL_A`, `MOTOR_BL_B`
- `MOTOR_BR_A`, `MOTOR_BR_B`

PWM channels:

- `PWM_FL_A`, `PWM_FL_B`
- `PWM_FR_A`, `PWM_FR_B`
- `PWM_BL_A`, `PWM_BL_B`
- `PWM_BR_A`, `PWM_BR_B`

### Build and Upload

1. Install PlatformIO.
2. Connect the ESP32 via USB.
3. Open this folder in VS Code with the PlatformIO extension.
4. Build and upload the `env:esp32dev` target.

The project uses `monitor_speed = 115200`.

### Runtime overview

- Each wheel has its own `Encoder`, `Motor`, and PID `Controller` instance.
- The main loop reads encoder counts/velocity, computes PID outputs, and applies PWM to the IBT-2.
- PID tunings are currently placeholders in `src/MyController.cpp` and should be tuned in real tests.

### Serial protocol

Open a serial terminal at 115200 baud. Send newline-terminated commands.

- Legacy: `q<value>` applies to Front-Left (motor 1). Example: `q5` or `q-10`.
- New per-wheel commands:
  - `q1 <value>` → Front-Left reference (rad/s)
  - `q2 <value>` → Front-Right reference (rad/s)
  - `q3 <value>` → Back-Left reference (rad/s)
  - `q4 <value>` → Back-Right reference (rad/s)

Printed telemetry columns (tab-separated, repeating for FL, FR, BL, BR):

```
w, w_ref, cmd, encoder_ticks (for FL, FR, BL, BR)
```

### File layout

- `include/MySetup.h`: pins, PWM channels, global variables for 4 wheels
- `include/MyEncoder.h` / `src/MyEncoder.cpp`: encoder interface
- `include/MyMotor.h` / `src/MyMotor.cpp`: IBT-2 motor driver interface (PWM via `ledc`)
- `include/MyController.h` / `src/MyController.cpp`: PID controller wrapper
- `include/MySerial.h` / `src/MySerial.cpp`: serial I/O, command parsing, telemetry
- `src/main.cpp`: instantiates and runs the 4-wheel control loop

### Integrating with Raspberry Pi 5

- Connect over USB (or UART) to the ESP32 serial port at 115200.
- Send `q1..q4` commands to set wheel speed references in rad/s.
- Read back telemetry lines for closed-loop feedback/logging.

### Tuning and safety

- Start with low absolute speed references.
- Tune PID gains in small steps; ensure wheels are off the ground for initial tests.
- Confirm motor directions. If a wheel spins reversed, swap A/B wiring or invert logic in `Motor::send_pwm` if needed.

### License

MIT

# esp32-dc-motor-control
