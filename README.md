# Arduino EV

Arduino-based EV motor-control and battery-monitoring simulation projects.

## Projects

### EV Motor Control with 3S BMS Simulation

A Tinkercad-based Arduino UNO project featuring bidirectional DC motor control with one potentiometer, L293D motor driver, simulated 3S battery-voltage and current inputs, TMP36 temperature monitoring, approximate SOC estimation, and a 16x2 LCD.

**Project files:** [EV_BMS_Motor_Control](EV_BMS_Motor_Control/)

**Main sketch:** [EV_BMS_Motor_Control.ino](EV_BMS_Motor_Control/EV_BMS_Motor_Control.ino)

**Documentation:** [Project README](EV_BMS_Motor_Control/README.md)

> **Simulation scope:** Battery voltage and current are manually simulated using potentiometers. This is an educational BMS demonstration, not a complete or safety-certified battery protection system. It does not provide individual cell monitoring or balancing, and must not be used to protect a real battery pack.
