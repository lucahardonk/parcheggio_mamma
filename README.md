# Parcheggio Mamma: Laser Parking Assistant

A laser beam and a small traffic light that tell you when to keep driving and when to stop, so the car is always parked in the right spot in a narrow garage.

![Type: Personal project](https://img.shields.io/badge/Type-Personal%20project-blue)
![Status: In use](https://img.shields.io/badge/Status-In%20use-brightgreen)
![Category: Embedded](https://img.shields.io/badge/Category-Embedded-purple)
![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)

![Parcheggio Mamma poster: the traffic light on the garage wall, the planned 4-laser version and the snow-effect time filter](project_poster.png)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [Project structure](#structure)
- [File guide](#files)
- [Installation and setup](#setup)
- [Project photos](#photos)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)
- [Future work](#future)

<a id="project-description"></a>
## 🎯 Project Description

This was one of my **first professionally deployed embedded systems**: a very simple, yet useful, solution for parking a car in a **narrow garage**.

The real installation uses **one laser barrier**, placed so that the car stops at the right distance from the front door and from the rear end of the garage.

<a id="operation"></a>
## ⚙️ How It Works

1. **Nothing in the way:** both lights are off.
2. **The car interrupts the laser beam:** the sketch starts counting. Only if the beam stays interrupted for about **3 seconds** does the light turn **green**: keep going.
3. **The car is in position:** when the beam state changes again, the light turns **red**: stop here.
4. **Reset:** the red light stays on for a while (a counter of 5000 × 10 ms) and then the system resets for the next parking.

I call the 3-second wait the **"snow effect"**: if someone walks through the beam for a moment, nothing happens. Only a long interruption, like a car, triggers the signal.

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| Arduino | Reads the beam and drives the light | Wrote the sketch and the timing logic |
| Laser + receiver (digital output) | Detects the car crossing the beam | Mounted and aligned it in the garage |
| Red/green traffic light | Tells the driver to go or stop | Installed it on the garage wall, in view from the driver's seat |

### 🔍 Engineering Spotlight: The "snow effect" time filter

**Why I used it:** a single beam is easy to interrupt by mistake: a person walking by, or anything passing in front of it. Without a filter, every short interruption would switch the light on.

**Implementation:** while the beam is interrupted, the sketch increments a counter every 100 ms (`conta()`). The green light only turns on when the counter goes over **30**, so about 3 seconds of continuous interruption. A short walk-through never reaches the threshold. See [`prove_sensori_analogici_in_uscita_digitale.ino`](parcheggio_mamma/prove_sensori_analogici_in_uscita_digitale/prove_sensori_analogici_in_uscita_digitale.ino).

<a id="structure"></a>
## 🔧 Project Structure

```
Laser ─ ─ beam ─ ─▶ receiver ──(pin 8)──▶ Arduino ──(pin 2)──▶ green light
                                             └────(pin 3)──▶ red light
```

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`parcheggio_mamma/prove_sensori_analogici_in_uscita_digitale/prove_sensori_analogici_in_uscita_digitale.ino`](parcheggio_mamma/prove_sensori_analogici_in_uscita_digitale/prove_sensori_analogici_in_uscita_digitale.ino) | The whole logic: beam reading, snow-effect filter, green/red light |
| `media/` | Photo of the installation |
| `project_poster.png` | Project poster |

<a id="setup"></a>
## 🚀 Installation and Setup

**Requirements:** Arduino IDE, an Arduino board, a laser with a receiver module that has a digital output, a red and a green light.

1. **Prepare:** mount the laser and the receiver across the garage, at the point where the car must stop.
2. **Configure:** receiver output to pin 8, green light to pin 2, red light to pin 3.
3. **Run:** upload the sketch.
4. **Verify:** interrupt the beam with your hand for a moment: nothing happens. Keep it interrupted for more than 3 seconds: the light turns green.

<a id="photos"></a>
## 🖼️ Project Photos

![Red and green traffic light mounted on the garage wall next to the door](media/garage_traffic_light.jpg)

*The traffic light installed on the garage wall, next to the sectional door, where the driver can see it while parking.*

<a id="hardware"></a>
## 🧩 Hardware and Components

| Component | Quantity | Function |
| --- | ---: | --- |
| Arduino | 1 | Controller |
| Laser + receiver with digital output | 1 | Beam that the car interrupts |
| Red/green traffic light | 1 | Go / stop signal |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** designed, wrote, built and installed the system.

<a id="future"></a>
## 🔭 Future Work

- **What I'd add:** more lasers on the sides, so the system also tells whether the car is correctly aligned, not only how far in it is.
