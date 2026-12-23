
# ESP8266 LED Matrix Studio

A Wi-Fi-controlled LED Matrix Display project powered by the ESP8266 and MAX7219 LED Dot Matrix modules.

LED Matrix Studio provides a web-based dashboard to control scrolling text, display animations, brightness, scrolling speed, direction, emojis, live clock and date without requiring a physical control panel.

---

## Project Overview

LED Matrix Studio is an embedded electronics project that combines an ESP8266 Wi-Fi microcontroller with MAX7219 LED matrix modules to create a customizable scrolling LED display.

The ESP8266 creates its own Wi-Fi access point and hosts a web dashboard. Users can connect to the device using a smartphone, tablet or computer and control the display through a web browser.

The project supports custom text, uppercase and lowercase letters, numbers, symbols, emoji bitmap graphics, clock and date display modes.

## Features

### 1. Custom Text Display

- Display custom messages.
- Scrolling text animation.
- Uppercase letters (A–Z).
- Lowercase letters (a–z).
- Numbers (0–9).
- Supported special characters and symbols.
- Adjustable scrolling speed.
- Horizontal mirror control.

### 2. Emoji Display

Built-in bitmap emoji library with shortcode support.

| Shortcode | Emoji |
|---|---|
| `:smile:` | 😀 |
| `:heart:` | ❤️ |
| `:cool:` | 😎 |
| `:laugh:` | 😄 |
| `:sad:` | 🙁 |
| `:fire:` | 🔥 |
| `:star:` | ⭐ |
| `:music:` | 🎵 |
| `:sun:` | ☀️ |
| `:moon:` | 🌙 |

Example:

```text
Hello :smile:
I Love ESP8266 :heart:
Welcome :star:
```

The ESP8266 converts supported emoji shortcodes into custom 8×8 bitmap graphics.

### 3. Clock Display

Display a live digital clock on the LED matrix.

**Format:**

```text
HH:MM:SS
```

The device receives the local time from the connected phone through the dashboard's time synchronization mechanism.

### 4. Date Display

Display the current date.

**Format:**

```text
DD-MM-YYYY
```

### 5. Clock + Date

Display both the current time and date.

```text
HH:MM:SS DD-MM-YYYY
```

### 6. Display Controls

| Control | Description |
|---|---|
| Text | Custom scrolling message |
| Speed | Adjust scrolling speed |
| Brightness | Adjust LED intensity |
| Direction | Change scrolling direction |
| Mirror | Horizontally mirror display |
| Mode | Select text, clock or date |
| Emoji | Insert supported emoji shortcodes |

### 7. Wi-Fi Web Dashboard

- ESP8266-hosted web interface.
- Smartphone and tablet support.
- Browser-based display controls.
- Custom text input.
- Emoji selection panel.
- Display presets.
- Real-time setting updates.

### 8. Animation and Transition Effects

The animation system can support multiple visual effects and transitions.

The original project includes the following planned effect categories:

- Scrolling effects.
- Text entrance and exit effects.
- Display transitions.
- Custom animation controls.

*The exact available effects depend on the installed firmware version.*

---

## Hardware Requirements

| Component | Quantity |
|---|---:|
| ESP8266 development board | 1 |
| MAX7219 8×8 LED Matrix module | 4 |
| Jumper wires | As required |
| USB cable | 1 |
| Suitable power supply | 1 |

### Hardware Configuration

| Parameter | Configuration |
|---|---|
| Microcontroller | ESP8266 |
| Display Driver | MAX7219 |
| Display Type | LED Dot Matrix |
| Module Type | FC16 |
| Modules | 4 |
| Display Width | 8 LEDs |
| Display Height | 32 LEDs |
| Total LEDs | 256 |
| Communication | SPI |
| Interface | Wi-Fi Web Dashboard |

### Display Layout

```text
       MAX7219 LED MATRIX

    ┌────────┬────────┬────────┬────────┐
    │        │        │        │        │
    │  8×8   │  8×8   │  8×8   │  8×8   │
    │        │        │        │        │
    └────────┴────────┴────────┴────────┘

              8 × 32 LEDs

             Total: 256 LEDs
```

---

## Circuit Connections

### ESP8266 to MAX7219

| ESP8266 Pin | GPIO | MAX7219 Pin |
|---|---:|---|
| D7 | GPIO13 | DIN |
| D5 | GPIO14 | CLK |
| D8 | GPIO15 | CS / LOAD |
| GND | GND | GND |
| Suitable supply | — | VCC |

**Important:** Check the voltage and current requirements of your specific matrix modules. Use a suitable regulated supply and ensure the ESP8266 and display share a common ground.

### Pin Configuration

```cpp
#define DATA_PIN 13
#define CLK_PIN  14
#define CS_PIN   15

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MODULES 4
```

---

## Software Requirements

### Development Environment

- Arduino IDE
- ESP8266 board package
- ESP8266WiFi library
- ESP8266WebServer library
- MD_MAX72XX library
- SPI library

### Required Libraries

Install the following library through Arduino IDE Library Manager:

```text
MD_MAX72XX
```

The ESP8266 Wi-Fi, web server and SPI libraries are supplied by the ESP8266 Arduino core.

---

## Installation and Setup

### Step 1: Install Arduino IDE

Download and install Arduino IDE.

https://www.arduino.cc/en/software

### Step 2: Install ESP8266 Board Support

Add the ESP8266 board package through Arduino IDE Boards Manager.

Official project:

https://github.com/esp8266/Arduino

### Step 3: Install the Display Library

Open:

```text
Arduino IDE
    ↓
Library Manager
    ↓
Search: MD_MAX72XX
    ↓
Install
```

### 1. MD_MAX72XX
- **Purpose:** Controls the MAX7219 LED matrix modules.
- **GitHub:** https://github.com/MajicDesigns/MD_MAX72XX




### Step 4: Connect Hardware

Connect the ESP8266 to the MAX7219 matrix modules according to the circuit connection table.

### Step 5: Upload Firmware

1. Open the `.ino` firmware file.
2. Select your ESP8266 board.
3. Select the correct COM port.
4. Verify the sketch.
5. Upload the firmware.

### Step 6: Connect to Wi-Fi

After uploading, the ESP8266 creates a Wi-Fi access point.

Default credentials:

| Setting | Value |
|---|---|
| Wi-Fi Name | `LED-MATRIX` |
| Password | `12345678` |
| Dashboard IP | `192.168.4.1` |

### Step 7: Open Dashboard

1. Connect your phone or computer to the ESP8266 Wi-Fi network.
2. Open a web browser.
3. Enter:

```text
http://192.168.4.1
```

4. The LED Matrix Studio dashboard will open.
5. Enter a message and configure the display.

---

## Web Dashboard

The dashboard is designed to provide convenient access to the display features.

### Main Control Sections

**Display Mode**
- Custom Text
- Live Clock
- Date
- Clock + Date

**Emoji Studio**
- Emoji selection.
- Shortcode insertion.
- Emoji combinations.

**Display Settings**
- Scrolling speed.
- Brightness.
- Scrolling direction.
- Horizontal mirror.

**Presets**
- Welcome messages.
- Custom text.
- Emoji messages.
- Quick display commands.

---

## Project Architecture

```text
             Smartphone / Computer
                       |
                       |
                  Web Browser
                       |
                       |
                Wi-Fi Connection
                       |
                       |
                  ESP8266
                       |
              ESP8266 Web Server
                       |
             Display Control Logic
                       |
           ┌───────────┼───────────┐
           |           |           |
        Text       Emoji       Clock/Date
        Engine     Engine        Engine
           |           |           |
           └───────────┼───────────┘
                       |
                 MAX7219 Driver
                       |
                LED Matrix Modules
                       |
                  8 × 32 Display
```

---

## How It Works

### 1. Wi-Fi Communication

The ESP8266 operates in Access Point mode and creates a wireless network.

### 2. Web Server

The ESP8266 hosts a web interface and receives user settings through HTTP requests.

### 3. Text Processing

The firmware processes input text and identifies supported characters, numbers, symbols and emoji shortcodes.

### 4. Bitmap Rendering

Character fonts and emoji bitmaps are converted into LED pixel positions.

### 5. Display Scrolling

The display engine updates the matrix to produce scrolling text and other supported display effects.

### 6. Clock and Date

The firmware uses synchronized local time to generate clock and date strings.

---

## Customization

The following settings can be modified in the firmware:

### Wi-Fi Credentials

```cpp
const char* AP_SSID = "LED-MATRIX";
const char* AP_PASSWORD = "12345678";
```

### Matrix Module Count

```cpp
#define MODULES 4
```

### Default Brightness

```cpp
uint8_t brightness = 5;
```

### Default Scrolling Speed

```cpp
uint16_t scrollSpeed = 45;
```

### Hardware Type

```cpp
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
```

---

## Troubleshooting

| Problem | Possible Solution |
|---|---|
| Matrix does not turn on | Check power and ground connections |
| Incorrect display orientation | Verify FC16 hardware configuration |
| ESP8266 cannot connect | Check Wi-Fi credentials |
| Dashboard does not open | Verify connection to the ESP8266 network |
| Characters appear incorrectly | Check font bitmap and display orientation |
| Emoji does not display | Verify shortcode spelling and bitmap definition |
| Clock is not synchronized | Check the time synchronization request |
| Display flickers | Check power stability and display update timing |
| Some modules do not work | Check module connections and module count |

---

## Future Improvements

Potential improvements for future firmware versions:

- More character fonts.
- Additional emoji bitmap graphics.
- More animation effects.
- Custom transition effects.
- Adjustable text spacing.
- Multiple display layouts.
- Automatic time synchronization.
- Custom animation editor.
- Improved mobile dashboard.
- Multiple text presets.
- Display preview in the browser.
- Saved user settings.
- OTA firmware updates.

---

## Applications

LED Matrix Studio can be used for:

- DIY electronics projects.
- Scrolling message boards.
- Desk information displays.
- Digital clocks.
- Date displays.
- Educational electronics demonstrations.
- IoT experiments.
- STEM and robotics projects.
- Custom notification displays.

---

## Technologies Used

| Technology | Purpose |
|---|---|
| ESP8266 | Wi-Fi microcontroller |
| MAX7219 | LED matrix driver |
| Arduino C++ | Embedded firmware |
| HTML | Dashboard structure |
| CSS | Dashboard styling |
| JavaScript | Dashboard interaction |
| SPI | Display communication |
| HTTP | Web dashboard communication |


---

## Safety and Hardware Notes

- Use a regulated power supply suitable for the matrix modules.
- Do not overload the ESP8266 power output.
- Check wiring before powering the circuit.
- Ensure a common ground between the ESP8266 and display.
- Keep the Wi-Fi password private when deploying the project.
- Verify pin assignments for your specific ESP8266 board.

---

## License

This project can be distributed under the MIT License.

If using the MIT License, include a `LICENSE` file in the repository.

---

## Acknowledgements

- ESP8266 Arduino Core
- MD_MAX72XX Library
- Arduino Community
- Open-source electronics community

---

## Local IP Address

The ESP8266 creates a Wi-Fi Access Point (AP)
for wireless communication.

Connect your device to:

- **Wi-Fi Name:** LED-MATRIX
- **Password:** 12345678
- **Local IP:** 192.168.4.1
- **Port:** 80

Open the following URL in your browser:

http://192.168.4.1

The web dashboard allows you to control the
LED matrix wirelessly from your smartphone,
tablet or computer.

**Note:** The default ESP8266 SoftAP IP address
is 192.168.4.1. If the IP configuration changes,
check the Serial Monitor using:

WiFi.softAPIP()

---

**LED MATRIX STUDIO**

*Create. Customize. Display.*

A Wi-Fi-controlled LED matrix display built with ESP8266 and MAX7219.
