# LiFi Transmitter

> A hands-on LiFi (Light Fidelity) communication system built with Arduino - transmitting text data over a **Laser** using visible light modulation and receiving it on a 16x2 LCD display.

***

## Overview

This project demonstrates **data transmission via a laser beam** using two Arduino units acting as a transmitter and receiver. It was developed as an interactive learning contribution to the **Optics Laboratory of [IIIT Ranchi](https://iiitranchi.ac.in)**, giving students a physical, working model to complement theoretical optics and communication concepts from their curriculum.

Instead of reading about free-space optical communication in a textbook, students can now **build it, see it fail, debug it, and understand it from first principles**.

![Working Model](Assets/images/Working%20Model.jpg)

***

## How It Works

```
[PC Serial Input]
       |
  [Arduino TX]
  SoftwareSerial @ 100 baud
  Drives Laser Diode ON/OFF (modulated)
       |
  [ ~ Laser Beam ~ ]
       |
  [Photodiode / LDR Receiver]
       |
  [Arduino RX]
  SoftwareSerial @ 100 baud
  Decodes signal → displays on 16x2 LCD (with scrolling)
```

The transmitter reads a string from the Serial Monitor, buffers it, then sends it character-by-character over SoftwareSerial, which drives the laser. The receiver reconstructs the string and renders it on an I2C LCD - including marquee scrolling for messages longer than 32 characters.

***

## Components Required

| Component | Qty | Notes |
|-----------|-----|-------|
| Arduino Uno (or Nano) | 2 | One TX, one RX |
| Laser Diode Module (5mW) | 1 | ~650nm red, 5V |
| LDR or Photodiode | 1 | With voltage divider |
| 16x2 I2C LCD | 1 | Address `0x27` default |
| Jumper Wires | - | Standard breadboard kit |
| 5V Power Supply / USB | 2 | One per Arduino |

***

## Wiring

### Transmitter (TX Arduino)
```
Arduino Pin 11 (TX) → Laser Diode signal pin
GND                 → Laser GND
5V                  → Laser VCC
```

![Transmitter Setup](Assets/images/Transmitter.jpg)

### Receiver (RX Arduino)
```
Arduino Pin 10 (RX) → LDR/Photodiode output (with pull-up enabled in code)
SDA (A4)            → LCD SDA
SCL (A5)            → LCD SCL
5V / GND            → LCD VCC / GND
```

![Receiver Setup](Assets/images/Reciever.jpg)

***

## Software Setup

### Prerequisites

Install the following libraries via Arduino Library Manager (`Sketch → Include Library → Manage Libraries`):

- `SoftwareSerial` (built-in)
- `LiquidCrystal_I2C` by Frank de Brabander
- `Wire` (built-in)

### Flash the Arduinos

1. Clone this repository:
   ```bash
   git clone https://github.com/adysingh5711/LiFi-Transmitter.git
   cd LiFi-Transmitter
   ```

2. Open `Lifi_Transmiter.ino` in Arduino IDE, select the **TX Arduino**, and upload.

3. Open `Lifi_Receiver.ino` in Arduino IDE, select the **RX Arduino**, and upload.

### Usage

1. Power both Arduinos.
2. Align the laser beam directly at the LDR/photodiode on the receiver.
3. Open Serial Monitor on the TX Arduino (`9600 baud`).
4. Type any string and press **Enter**.
5. Watch the message appear on the receiver's LCD - messages over 32 characters will auto-scroll.

***

## Code Structure

```
LiFi-Transmitter/
├── Lifi_Transmiter.ino   # TX: reads Serial, sends via SoftwareSerial @ 100 baud
├── Lifi_Receiver.ino     # RX: receives string, renders on I2C LCD with scrolling
└── README.md
```

**Key design decisions:**
- Baud rate is set to `100` (very low) to maximize signal integrity over the optical channel - higher rates cause bit errors due to LDR response time.
- The transmitter sends a clean `\n` terminator (not `println`) to prevent double-newline artifacts.
- The receiver filters printable ASCII (`32–126`) to discard noise characters from light interference.
- LCD display handles three cases: fits row 1, fits both rows, or marquee scrolls for long text.

***

## Concepts Demonstrated

- Free-space optical (FSO) communication
- On-Off Keying (OOK) modulation
- UART / SoftwareSerial protocol
- Baud rate vs. channel capacity trade-offs
- Signal integrity and noise filtering
- I2C protocol (LCD communication)

***

## Limitations & Future Scope

- **Line-of-sight only** - any obstruction breaks transmission
- **No error correction** - bit flips from ambient light are not detected
- **Low throughput** - 100 baud is ~10 bytes/sec; upgradeable with a faster photodiode and lower LDR response time

Possible extensions:
- Add CRC / checksum for error detection
- Replace LDR with a PIN photodiode for higher bandwidth
- Bidirectional communication using two laser pairs
- Encode images or audio over the optical link

***

## Contributing

Contributions are welcome. This project is intended as an open educational resource.

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/your-idea`
3. Commit your changes: `git commit -m "Add: description of change"`
4. Push to your branch: `git push origin feature/your-idea`
5. Open a Pull Request

Please keep contributions focused on clarity, educational value, and hardware reproducibility.

***

## License

This project is licensed under the **MIT License** - see [LICENSE](LICENSE) for details.

You are free to use, modify, and distribute this project for educational and non-commercial purposes with attribution.

***

## Acknowledgements

This project was developed as a contribution to the **Optics Laboratory, IIIT Ranchi**, to enable students to experience optical data transmission hands-on, beyond theoretical knowledge.

**Mentor:** [Dr. Nishit Malviya](https://www.linkedin.com/in/nishit-malviya-66903a54/) - Assistant Professor, IIIT Ranchi

**Mentee:** [Aditya Singh](https://www.linkedin.com/in/singhaditya5711/) - B.Tech, Electronics & Communication Engineering, IIIT Ranchi

***

*Built with the belief that the best way to understand a concept is to build it, break it, and rebuild it.*