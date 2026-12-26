<h1 align="center">📐 ADXL335 Accelerometer with ESP32</h1>

<p align="center">
  Measure tilt, movement and g-force on 3 axes with an analog accelerometer.<br>
  No library needed, just <code>analogRead()</code> and a little math.
</p>

<p align="center">
  <img alt="Board" src="https://img.shields.io/badge/Board-ESP32-3C4A5E?logo=espressif&logoColor=white">
  <img alt="Framework" src="https://img.shields.io/badge/Framework-Arduino-00979D?logo=arduino&logoColor=white">
  <img alt="Sensor" src="https://img.shields.io/badge/Sensor-ADXL335%20%C2%B13g-0b5f7e">
  <img alt="License" src="https://img.shields.io/badge/License-MIT-E8720C">
  <a href="https://www.youtube.com/@iotbhai"><img alt="YouTube" src="https://img.shields.io/badge/Watch-IoT%20Bhai-FF0000?logo=youtube&logoColor=white"></a>
</p>

<p align="center">
  <img src="circuit_diagram/interfacing_adxl335_esp32.png" alt="Fritzing wiring diagram: ADXL335 breakout connected to an ESP32 DevKit" width="800">
</p>

<p align="center">
  Editable Fritzing file: <a href="circuit_diagram/interfacing_adxl335_esp32.fzz"><code>interfacing_adxl335_esp32.fzz</code></a>
</p>

## ✨ What it does

- Reads the X, Y and Z axes and averages 10 samples per axis to reduce noise
- Converts raw ADC → voltage → **g-force**
- Calculates **roll** and **pitch** in degrees with `atan2`
- Prints readable values to the Serial Monitor, with an optional Serial Plotter output

## 🧰 Hardware

| Qty | Part | Buy |
|:--:|---|---|
| 1 | ESP32 DevKit (30-pin) | [AliExpress](https://s.click.aliexpress.com/e/_c2IAMVUX) · [Amazon](https://amzn.to/493Wv5A) |
| 1 | ADXL335 module, 3-axis analog, ±3 g (the video uses a 5-pin module) | [AliExpress](https://s.click.aliexpress.com/e/_c3PWecsa) · [Amazon](https://link.amazon/B00BzJhDx) |
| 5 | Jumper wires | – |
| 1 | USB data cable | – |

<sub>Some of these are affiliate links. I may earn a small commission if you buy through them, at no extra cost to you. As an Amazon Associate I earn from qualifying purchases.</sub>

## 🔌 Wiring and pin map

<p align="center">
  <img src="circuit_diagram/pin_map.svg" alt="Pin map between the ADXL335 and the ESP32" width="700">
</p>

| ADXL335 | ESP32 | Wire in diagram | Purpose |
|---|---|---|---|
| **VCC** / **Vin** (see note) | `3V3` | 🔴 Red | 3.3 V power |
| **GND** | `GND` | ⚫ Black | Common ground |
| **Xout** | `D34` (GPIO34) | 🟠 Orange | X axis |
| **Yout** | `D35` (GPIO35) | 🟡 Yellow | Y axis |
| **Zout** | `D32` (GPIO32) | 🔵 Blue | Z axis |
| **ST** / **Test** (if present) | not connected | – | Self-test |

> [!NOTE]
> **Your board may look different from the diagram.** The video uses a 5-pin module with a single power pin (`VCC` or `Vin`). Connect that pin to `3V3`. The Fritzing diagram shows the 7-pin Adafruit board, which also has a `3Vo` pin. On that board, [Adafruit recommends](https://learn.adafruit.com/adafruit-analog-accelerometer-breakouts/arduino-wiring) connecting **3Vo** to the supply of a 3.3 V microcontroller, as drawn. Use only one power pin, and follow the labels printed on your board because the pin order can differ.

> [!TIP]
> GPIO34, 35 and 32 are all **ADC1** pins, so they keep working if you add Wi-Fi later. On the classic ESP32, `analogRead()` on ADC2 pins is unreliable while Wi-Fi is on.

## 🚀 Getting started

1. Clone this repo, or use **Code → Download ZIP**:

   ```bash
   git clone https://github.com/ittipu/ADXL335-Accelerometer-ESP32.git
   ```

2. In the Arduino IDE, install **esp32 by Espressif Systems** from the Boards Manager.
3. Open [`ADXL335_Accelerometer_with_ESP32.ino`](ADXL335_Accelerometer_with_ESP32/ADXL335_Accelerometer_with_ESP32.ino).
4. Select **DOIT ESP32 DEVKIT V1** (or your board) and the correct port, then upload.
5. Open the Serial Monitor at **115200 baud**.

Lying flat and still, an ideal sensor would print:

```text
X: 0.00g | Y: 0.00g | Z: 1.00g | Roll: 0.0° | Pitch: 0.0°
```

Yours will be slightly off. That is normal, see [Calibration](#-calibration).

### 📈 Serial Plotter

In `loop()`, comment out the Serial Monitor block and uncomment these lines:

```cpp
Serial.print(xG); Serial.print(",");
Serial.print(yG); Serial.print(",");
Serial.println(zG);
```

Then open **Tools → Serial Plotter** and tilt or shake the sensor.

## ⚙️ How it works

**1. ADC to voltage.** The ESP32 reads 0–4095 over a nominal 0–3.3 V range:

```text
voltage = (raw / 4095) × 3.3
```

**2. Voltage to g-force.** At 3.3 V, the sensor outputs about 1.65 V at 0 g and changes by about 330 mV per g:

```text
g = (voltage − 1.65) / 0.330
```

| Acceleration | Voltage | Ideal raw ADC |
|:--:|:--:|:--:|
| −3 g | 0.66 V | 819 |
| −1 g | 1.32 V | 1638 |
| 0 g | 1.65 V | 2048 |
| +1 g | 1.98 V | 2457 |
| +3 g | 2.64 V | 3276 |

**3. g-force to tilt.** Gravity always pulls with 1 g, so how it splits across the axes gives the angle:

```text
roll  = atan2(Y, Z) × 180 / π
pitch = atan2(−X, √(Y² + Z²)) × 180 / π
```

## 🎯 Calibration

The 1.65 V and 330 mV/g values are typical, and the ESP32 ADC is not perfectly linear, so expect a small offset on each axis. To remove it:

1. Point one axis straight up, hold it still and note its reading (about +1 g).
2. Point the same axis straight down and note its reading (about −1 g).
3. Calculate `offset = (up + down) / 2`.
4. Repeat for the other two axes, then subtract the offsets in `loop()`:

   ```cpp
   float xG = readAxis(X_PIN) - 0.05;   // use your own offsets
   float yG = readAxis(Y_PIN) - (-0.03);
   float zG = readAxis(Z_PIN) - 0.08;
   ```

## ⚠️ Good to know

- **Tilt is only accurate when the sensor is still.** Movement adds acceleration on top of gravity.
- **Vibration:** the 100 ms delay gives just under 10 readings per second. That is enough to see shakes and knocks, but not to measure vibration frequency above about 5 Hz. For that, you need to sample much faster.
- **No yaw.** Rotating the sensor flat on a table does not change gravity, so an accelerometer can't detect it.

## 🩺 Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| All axes stuck near −5 g | ADC is reading 0 V. Check power, GND and the signal wires. |
| All axes stuck near +5 g | ADC is reading 3.3 V. Check that the signal wires are not on a power pin. |
| Values drift randomly and ignore movement | A signal wire is loose or on the wrong pin. |
| Z reads about −1 g when flat | The sensor is upside down. |
| Tilting one axis changes another | X, Y or Z wires are swapped. Check the pin map. |
| Strange characters in Serial Monitor | Set the baud rate to 115200. |

## 📁 Project structure

```text
├── ADXL335_Accelerometer_with_ESP32/
│   └── ADXL335_Accelerometer_with_ESP32.ino   # Arduino sketch
├── circuit_diagram/
│   ├── interfacing_adxl335_esp32.fzz          # editable Fritzing file
│   ├── interfacing_adxl335_esp32.png          # wiring diagram image
│   └── pin_map.svg                            # pin map
├── LICENSE
└── README.md
```

## 📚 References

- [ADXL335 datasheet (Analog Devices)](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl335.pdf)
- [Adafruit analog accelerometer guide](https://learn.adafruit.com/adafruit-analog-accelerometer-breakouts)
- [Adafruit Fritzing parts library](https://github.com/adafruit/Fritzing-Library)

## 📄 License

[MIT](LICENSE). Use it, change it and share it in your own projects.

---

<p align="center">
  Made by <b>Tipu · IoT Bhai</b> · <a href="https://www.youtube.com/@iotbhai">YouTube</a> · <a href="https://iotbhai.io">iotbhai.io</a><br>
  If this helped, give it a ⭐
</p>
