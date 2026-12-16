# Grip and toe consent interface

Two wireless body interfaces that measure how strongly a person tenses their **hand** or their **toes**. They were
built for a master's thesis in human-computer interaction, where people used them to negotiate the touch of an
inflatable robot.

This repository has everything to rebuild them: firmware, wiring, 3D models, and a notebook that reads the data.

| Hand: squeeze a handle | Toe: curl the toes |
|---|---|
| ![Hand interface in use](images/hand_in_use.jpg) | ![Toe sensor with its straps](images/toe_sensor.jpg) |

## How it works

```
hand: load cell → HX711 → ESP32 ──┐
                                  ├─ ESP-NOW (wireless) ─→ receiver ESP32 ── USB ─→ laptop
toe:  flex sensor ──────→ ESP32 ──┘
```

Each sensor board broadcasts every reading. The receiver prints them all as text lines over USB. There is no pairing
and no Wi-Fi network: any receiver in range gets every packet.

**Hand**

![Hand interface: box with XIAO ESP32 and amplifier, handle based on Edraki et al., load cell connected by a metal rod, and the interface in use](images/hand_overview.png)

**Toe**

![Toe interface: box with XIAO ESP32, flex sensor, TPU straps, and the sensor worn on a foot](images/toe_overview.png)

## Folders

| Folder | What is in it |
|---|---|
| [firmware/](firmware/) | PlatformIO project for the three boards |
| [models/](models/) | 3D models to print, print settings, credits |
| [notebook/](notebook/) | `read_sensors.ipynb`: read, plot and scale the data |

## Parts

- 3 × Seeed Studio XIAO ESP32C3 with antenna (hand, toe, receiver)
- 2 × USB power bank, one per sensor box
- Hand: 50 kg load cell (half bridge, 3 wires), HX711 amplifier, 2 × 1 kΩ resistor, M3 threaded rod and nuts
- Toe: flex sensor, 47 kΩ resistor
- Breadboards or perfboard, wires, the [printed parts](models/)

## Wiring

The receiver needs no wiring, only USB.

**Hand**

| From | To |
|---|---|
| HX711 DT | XIAO D2 (GPIO4) |
| HX711 SCK | XIAO D3 (GPIO5) |
| HX711 VCC | XIAO 3V3 |
| HX711 GND | XIAO GND |
| load cell white | HX711 E+ |
| load cell black | HX711 E− |
| load cell red | HX711 A+ |
| 1 kΩ resistor | between E+ and A− |
| 1 kΩ resistor | between E− and A− |

A single 3-wire load cell is only half a measuring bridge. The two resistors are the other half
([explanation with a drawing](https://circuitjournal.com/50kg-load-cells-with-HX711)). Wire colours can differ.

**Toe**

| From | To |
|---|---|
| flex sensor, one end | XIAO GND |
| flex sensor, other end | XIAO D0 / A0 (GPIO2) |
| 47 kΩ resistor | between D0 / A0 and 3V3 |

| Hand box | Toe box |
|---|---|
| ![Open hand box](images/hand_open_box.jpg) | ![Open toe box](images/toe_open_box.jpg) |

## Flash the firmware

Install [PlatformIO](https://platformio.org), plug in **one** board at a time and run in `firmware/`:

```
pio run -e hand -t upload
pio run -e toe -t upload
pio run -e receiver -t upload
```

| Environment | Source | Job |
|---|---|---|
| `hand` | `src/gripforce.cpp` | reads the load cell, about 11 readings per second |
| `toe` | `src/flex.cpp` | reads the flex sensor, about 20 readings per second |
| `receiver` | `src/sensor_rx.cpp` | prints every packet it receives |

`include/sensor_packet.h` is the message format. All three boards share it, so flash all of them again if you change it.

## Read the data

```
pip install -r requirements.txt
jupyter notebook notebook/read_sensors.ipynb
```

The notebook reads either the receiver or a sensor board plugged in directly. Both use 115200 baud.

**Through the receiver**

```
H,9666,901123,-9775,0.0000
│ │    │      │     └ value 0..1, scaled by the board
│ │    │      └ raw reading
│ │    └ board time in ms
│ └ packet number, a jump means lost packets
└ H = hand, T = toe
```

**Directly from a sensor board** (no receiver needed)

```
>raw:-9775       raw reading
>force:0.000     value 0..1 (toe: >bend)
>rest:-9614      raw value that counts as 0 (toe: >flat)
>full:470000     raw value that counts as 1 (toe: >bent)
```

The receiver also prints lines that start with `>`, such as `>hand.raw:`. They are for live plots in
[Teleplot](https://github.com/nesnes/teleplot) and can be skipped.

## Good to know

- **Use the raw reading, not the 0..1 value.** The board's own scaling adapts while it runs and is only meant for
  quick tests. Calibrate on the computer, for every person and every time the sensor is put on.
- **Direction:** the hand reading goes up when squeezed, the toe reading goes down when the toes curl.
- **Hand range:** relaxed was about −10,000 and a hard squeeze about 460,000 in our build. The relaxed value depends
  on the assembly and drifts slowly.
- **Toe range:** about 2900 relaxed and 2150 curled. The firmware treats readings of 500 or less and 3995 or more as a
  loose or shorted wire.
- **Hand, direct USB only:** send `z` to set the current grip as 0 and `m` to set it as 1. This is lost on restart.
- These are research prototypes, not medical or safety devices.

## Credits

The handle is the open-source design by Edraki et al.,
[A 3D-Printed Device for Unconstrained Grip Force Measurements](https://doi.org/10.1109/TOH.2025.3591300) (2025). The
toe interface is inspired by the [toe tracker by Haï](https://docs.hai-vr.dev/docs/research/toe-tracking).
All model sources and their licences are listed in [models/](models/README.md).

## License

© 2026 Niko Pallas. You can use, share and change this work, also commercially, as long as you give credit and share
your changed version under the same licence.

| Part | Licence |
|---|---|
| 3D models, images, documentation | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/), see [LICENSE](LICENSE) |
| `firmware/` and `notebook/` | [GPL-3.0](https://www.gnu.org/licenses/gpl-3.0.html), see [firmware/LICENSE](firmware/LICENSE) |

Parts made by others keep their own licences: the handle (`models/hand/grip_main_body`, MIT), the box (`models/box/`,
GPL-3.0) and the load cell holder that `models/hand/sensor_case_top` started from.
See [models/](models/README.md#sources-and-licences).
