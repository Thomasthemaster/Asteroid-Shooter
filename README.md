# Asteroid Shooter
An asteroid shooter game made with 4 daisy-chained MAX7219 LED Matrices, a GY-521 Module for movement control (pretty cool), and an LCD for score display.

---

## 🚀 How It Works

Tilt the device left or right to control the spaceship. Try not to get hit by the asteroids! You can either dodge the asteroids for one score point or blast them for two score points! Asteroids fall faster as your score increases. Blast an asteroid by pressing the big red button. With no cheats, the cooldown between each blast is 1 second. With Dev Cheat Tier 1 (activated by connecting Pin 4 to GROUND), pressing the red button releases a burst of 3 bullets instead of one, with a 1 second cooldown between each burst. With Dev Cheat Tier 2 (activated by connecting Pin 5 to GROUND), there is no cooldown at all (gives a machine-gun-like experience). Sound effects will occur from the Passive Buzzer when you blast an asteroid successfully, shoot, win the game (by surviving for 3 straight minutes), or losing (by getting hit by an asteroid). Your score will show on the I2C LCD. The entire game is portable, made possible by a Power MB V2.

### Hardware
- **Development Board:** Arduino Nano
- **Main Components:** MAX7219 LED Matrix + GY-521 Module + I2C LCD
- **Software:** Arduino IDE

### Cool Features
- Sound effects
- 2 different cheat tiers (enabled by connecting a pin to GND)
- Tilt-Controlled Movement (through the GY-521 Module)
- Portability

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **LedControl** library (version 1.0.6 used).
3. Install the **LiquidCrystal_I2C** library (version 2.0.0 used).
4. Connect the components according to the wiring diagram (or the simulation, which is easier to read) and pinout table.
5. Open `Asteroid_Shooter.ino`.
6. Select Arduino Nano (or other, but you'd have to change the wiring for the pins) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

[![Asteroid Shooter](Asteroid_Shooter.png)](Asteroid_Shooter.png)

Note: **This wiring diagram was made in Wokwi. Since Wokwi doesn't have a Power MB V2 in the actual build, the wiring diagram is an approximation of the physical build but retains the correct wiring and functionality.**
Extra note: **The 4 daisy-chained MAX7219 LED Matrix in the Wiring Diagram does not include labels of the pins VCC, GND, CLK, CS, or DIN, so it is recommended you open the simulation of Asteroid Shooter in Wokwi and hover over the pins so you can see their labels.**

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| MAX7219 LED Matrix `VCC` | `5V` | Power |
| MAX7219 LED Matrix `GND` | `GND` | Ground |
| MAX7219 LED Matrix `DIN` | `D11` | Connection |
| MAX7219 LED Matrix `CS` | `D10` | Connection |
| MAX7219 LED Matrix `CLK` | `D13` | Connection |
| I2C LCD `GND` | `GND` | Ground |
| I2C LCD `VCC` | `5V` | Power |
| I2C LCD `SDA` | `A4` | I2C Connection |
| I2C LCD `SCL` | `A5` | I2C Connection |
| GY-521 `GND` | `GND` | Ground |
| GY-521 `VCC` | `5V` | Power |
| GY-521 `SCL` | `A5` | I2C Connection |
| GY-521 `SDA` | `A4` | I2C Connection |
| GY-521 `EDA` | Disconnected | Leave Disconnected |
| GY-521 `ECL` | Disconnected | Leave Disconnected |
| GY-521 `ADO` | Disconnected | Leave Disconnected |
| GY-521 `INT` | Disconnected | Leave Disconnected |
| GY-521 `NCS` | Disconnected | Leave Disconnected |
| GY-521 `FSYNC` | Disconnected | Leave Disconnected |
| Pushbutton Leg 1 | `D2` | Connection |
| Pushbutton Leg 2 | `GND` | Ground |
| Passive Buzzer `+` | `A1` | Connection |
| Passive Buzzer `-` | `GND` | Ground |

### Schematic

*Schematic coming soon*

---

### 🕹️ Wokwi Simulation

[Click here to open the simulation](https://wokwi.com/projects/484136041116016641)

## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[![Asteroid Shooter Image](Asteroid_Shooter_Image.png)](Asteroid_Shooter_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](https://www.youtube.com/watch?v=DaUxV9Wj-JI)

---

## 📁 Repository Contents

- `Asteroid_Shooter.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `Asteroid_Shooter_Image.png` — Project photo
- `Asteroid_Shooter.png` — Wiring Diagram
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- 4 MAX7219 LED Matrices
- Pushbutton
- I2C LCD
- GY-521 Module
- Passive Buzzer
- Power MB V2 + Batteries
- Jumper wires

---

## 💡 What I Learned

I learned how to use the GY-521 Module and incorporate it into my projects. For example, I was able to incorporate it into this project by making the movement of the spaceship be controlled by tilting the device, instead of using a joystick or buttons.

---
## 📜 License

This project is licensed under the Apache License 2.0.
