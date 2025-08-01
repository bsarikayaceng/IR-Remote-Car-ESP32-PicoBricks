# IR Remote Controlled Car using ESP32 PicoBricks

This is a simple IR remote-controlled car project built using the [PicoBricks](https://picobricks.com/) platform and an ESP32 microcontroller. The car can move forward, backward, left, right, and stop using an IR remote.

## 🚗 Features
- IR remote-controlled movement
- Obstacle detection using HC-SR04
- Emergency stop when obstacle is within 15 cm
- Serial feedback with direction and distance

## 🧰 Hardware Used
- PicoBricks with ESP32
- IR Receiver (connected to GPIO 17)
- HC-SR04 Ultrasonic Sensor (TRIG: GPIO 26, ECHO: GPIO 27)
- 2 DC Motors with built-in motor driver
- IR Remote (NEC Protocol)

## 📥 How to Use

1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/IR-Remote-Car-ESP32-PicoBricks.git
   ```
2. Open `IR_Remote_Car.ino` in Arduino IDE.
3. Select the correct board: `ESP32 Dev Module` and port.
4. Upload the code.
5. Control your car with the IR remote!

## 🎮 Remote Buttons Mapping

| Button     | Action          |
|------------|-----------------|
| ⬆️ Up       | Move forward    |
| ⬇️ Down     | Move backward   |
| ⬅️ Left     | Turn left       |
| ➡️ Right    | Turn right      |
| OK         | Stop            |

> Unknown IR codes will be printed in the Serial Monitor.

## 🧾 License

This project is licensed under the MIT License.

---

**Made with ❤️ using PicoBricks**
