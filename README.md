# FileDrop
This is a Filedrop project. It was really helpful when there is no internet connection. A 400 rupees esp32 chip is enough to transfer your file. 
# FileDrop

Offline phone-to-phone file transfer using a single ESP32. No internet, no cloud and no third-party apps.

## How it works

The ESP32 creates its own Wi-Fi network and serves a web page. Both phones join that network, and the board relays the file from one to the other over WebSocket. Nothing is stored on the ESP32.

```
Phone A  ──WebSocket──▶  ESP32  ──WebSocket──▶  Phone B
```

## Features

- Works fully offline
- Runs in the browser, with nothing to install
- Files pass through the board without being saved on it

## Requirements

- One ESP32 development board
- A USB data cable and a power source
- Arduino IDE (or PlatformIO) with ESP32 board support
- Two phones with Wi-Fi and a modern browser

## Setup

1. Clone or download this project.
2. Open the sketch in your IDE and install any libraries it includes.
3. Select your ESP32 board and port.
4. Upload the sketch.

## Usage

1. Power the ESP32.
2. Connect both phones to its Wi-Fi network. If a phone warns that there is no internet, choose to stay connected.
3. Open the ESP32's address in both browsers (usually `http://192.168.4.1`).
4. Pick a file on one phone and send it.
5. Save it on the other phone.

## Troubleshooting

- **Page doesn't load:** turn off mobile data and check that the phone is still on the ESP32 network.
- **Transfer stops:** keep both screens on and the browser in the foreground, and stay close to the board.


## Author

Harish
