# Arduino EV Motor Control with 3S BMS Simulation

An Arduino UNO and L293D-based DC motor-control simulation with a potentiometer-operated bidirectional motor and an educational 3S lithium-ion battery-monitoring/protection demonstration. Designed and tested in Tinkercad Circuits.

## Features

- Bidirectional DC motor control using one potentiometer:
  - Turn left: anticlockwise
  - Centre: motor stopped
  - Turn right: clockwise
  - Distance from centre controls PWM speed
- Simulated 3S battery-pack voltage input with low- and high-voltage limits
- Manually simulated current input with overcurrent shutdown
- TMP36 temperature monitoring with overtemperature shutdown
- Approximate voltage-based state-of-charge (SOC) display
- 16x2 LCD status and fault messages
- Serial Monitor telemetry

## Hardware / Tinkercad components

- Arduino UNO
- L293D H-bridge motor driver
- DC motor
- 16x2 LCD
- TMP36 temperature sensor
- Four potentiometers: motor control, simulated battery voltage, simulated current, and LCD contrast
- 220 ohm LCD backlight resistor
- External motor supply and common ground

## Pin connections

| Arduino pin | Connection / purpose |
|---|---|
| A0 | Motor speed and direction potentiometer wiper |
| A1 | Simulated battery-voltage potentiometer wiper |
| A2 | Simulated-current potentiometer wiper |
| A3 | TMP36 output |
| D5 | L293D enable (pin 1) |
| D7 | L293D input 1 (pin 2) |
| D8 | L293D input 2 (pin 7) |
| D2 | LCD RS |
| D3 | LCD Enable |
| D4 | LCD D4 |
| D6 | LCD D5 |
| D9 | LCD D6 |
| D10 | LCD D7 |

### L293D power and motor connections

- L293D pin 16 (logic supply) to Arduino 5V.
- L293D pin 8 (motor supply) to the external motor supply positive.
- L293D pins 3 and 6 to the two motor terminals.
- L293D pins 4, 5, 12 and 13 to common GND.
- Arduino GND, motor-supply negative and L293D GND must be common.
- Do not connect the external motor-supply positive to Arduino 5V.
- Tie unused L293D channel enable/input pins to a defined logic-low level; leave unused outputs disconnected.

### LCD connections

LCD uses 4-bit mode. Connect RS to D2, Enable to D3, and LCD data pins D4-D7 to Arduino D4, D6, D9 and D10 respectively. Connect RW to GND, VO to the wiper of the LCD contrast potentiometer, and the backlight anode through a suitable resistor.

### TMP36

With the flat face toward you and leads pointing down, connect left to 5V, middle to A3, and right to GND.

## Simulation inputs and protection settings

| Parameter | Simulation / threshold |
|---|---:|
| Simulated battery-voltage range | 8.0-13.0 V |
| Low-voltage motor cutoff | Below 9.0 V |
| High-voltage motor cutoff | Above 12.6 V |
| Simulated current range | 0-5.0 A |
| Overcurrent motor cutoff | Above 3.0 A |
| Temperature sensor | TMP36 |
| Overtemperature motor cutoff | Above 45 °C |
| SOC calculation endpoints | 9.0 V = 0%; 12.6 V = 100% |

The voltage and current potentiometers are **manual simulation inputs**, not physical sensors. The current potentiometer does not measure actual motor current. The pack voltage input represents total pack voltage and cannot identify an individual weak or overcharged cell.

SOC is a simplified linear voltage-based estimate for demonstration only; it is not a calibrated lithium-ion fuel gauge.

## How to run

1. Open the circuit in Tinkercad Circuits and wire the components as described.
2. Open `EV_BMS_Motor_Control.ino` and upload the sketch to the Arduino UNO.
3. Use the motor potentiometer on A0 to command direction and PWM speed.
4. Adjust the battery-voltage potentiometer on A1 to simulate pack voltage.
5. Adjust the current potentiometer on A2 to simulate current.
6. Adjust the TMP36 temperature in the simulator to test thermal protection.
7. Observe live values and fault messages on the LCD and Serial Monitor (9600 baud).

When any configured protection condition is active, the sketch disables the motor output. In this version, operation resumes automatically once all simulated readings return to the permitted range.

## Safety and scope

This is an **educational software-and-circuit simulation**, not a complete or safety-certified battery management system. It does not implement individual cell-voltage monitoring, cell balancing, coulomb counting, a real current sensor, contactor/MOSFET battery isolation, short-circuit protection, or independent hardware safeguards. Do not use this sketch as protection for a real lithium-ion battery pack or connect a real pack on the assumption that the Arduino code provides safe BMS protection.

For a physical battery system, use a properly rated dedicated 3S BMS/protection board and appropriately rated motor driver, wiring, fuse and sensors.
