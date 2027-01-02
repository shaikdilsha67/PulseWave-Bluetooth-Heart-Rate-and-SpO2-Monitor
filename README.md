# 🫀 PulseWave: Bluetooth Heart-Rate and SpO2 Monitor with Smart Alerts and Live Phone Logging

![DOMAIN](https://img.shields.io/badge/DOMAIN-EMBEDDED%20SYSTEMS-009688?style=for-the-badge&labelColor=2b2b2b)
![CONTROLLER](https://img.shields.io/badge/CONTROLLER-LPC2148%20ARM7-1976d2?style=for-the-badge&labelColor=2b2b2b)
![LANGUAGE](https://img.shields.io/badge/LANGUAGE-EMBEDDED%20C-2e7d32?style=for-the-badge&labelColor=2b2b2b)
<br>
![SENSOR](https://img.shields.io/badge/SENSOR-MAX30102%20HR%20%26%20SPO2-ef6c00?style=for-the-badge&labelColor=2b2b2b)
![DISPLAY](https://img.shields.io/badge/DISPLAY-SSD1306%20OLED-00838f?style=for-the-badge&labelColor=2b2b2b)
![IDE](https://img.shields.io/badge/IDE-KEIL%20UVISION-f9a825?style=for-the-badge&labelColor=2b2b2b)
<br>
![INTERFACES](https://img.shields.io/badge/INTERFACES-I2C%20%7C%20SPI%20%7C%20UART0-283593?style=for-the-badge&labelColor=2b2b2b)
![INTERRUPT](https://img.shields.io/badge/INTERRUPT-EINT0-6a1b9a?style=for-the-badge&labelColor=2b2b2b)
![INPUT](https://img.shields.io/badge/INPUT-4X4%20KEYPAD-d81b60?style=for-the-badge&labelColor=2b2b2b)
![ALERT](https://img.shields.io/badge/ALERT-BUZZER%20%26%20LED-c62828?style=for-the-badge&labelColor=2b2b2b)

> **Disclaimer:** Educational prototype only; not a certified medical device.

---

## Abstract

PulseWave is a portable, low-cost pulse oximeter and heart-rate monitor built around the LPC2148 ARM7 microcontroller. A MAX30102 optical sensor measures heart rate (BPM) and blood oxygen saturation (SpO2) from the fingertip. The values are shown on an SSD1306 OLED together with a `LOW`, `NORMAL`, or `HIGH` status for each parameter, judged against set points stored in an AT25LC512 SPI EEPROM. After the user raises an external interrupt with the EINT0 switch, a keypad-driven menu on the 4×4 keypad lets the user change the set points and also set the on-chip RTC (hour, minute, second, date, month, year, and day). Every value is typed with the digit keys, corrected with a Backspace key (`*`), and accepted with an Enter key (`#`). A buzzer and LED alert the user when a reading is `LOW` or `HIGH`.

An HC-05 Bluetooth module connected to UART0 sends the same readings, as plain-text lines, to the Serial Bluetooth Terminal app on an Android phone. The app shows the data live and saves it to a text (`.txt`) log file on the phone, so the readings can be reviewed later. The system keeps working on the OLED alone if no Bluetooth device is paired.

PulseWave shows how embedded sensing, signal processing, and wireless communication combine in a simple healthcare device. It is an educational prototype and not a certified medical device.

**Keywords:** LPC2148, ARM7, MAX30102, Heart Rate, SPO2, SSD1306, OLED, HC-05, Bluetooth, AT25LC512, SPI, EEPROM, 4×4 Keypad, EINT0, RTC, Menu, UART, I2C, Pulse Oximeter, Healthcare

---

## Problem Statement

A basic fingertip pulse oximeter shows heart rate and SpO2 only on its own small screen. The user cannot log readings, share them with a caretaker or doctor, or watch them from a distance. Many low-cost units also give no clear indication of whether a reading is low, normal, or high, and have no way to set the date and time or the limits. A compact system is needed that measures heart rate and SpO2, shows them clearly with a status indication, lets the user set the limits and the clock from a simple keypad menu, and sends the readings wirelessly to a phone or PC for monitoring and recording.

---

## Objectives

1. Measure heart rate and SpO2 using the MAX30102 sensor.
2. Display heart rate, SpO2, status, finger detection, and the RTC date and time on an SSD1306 OLED.
3. Classify each reading as `LOW`, `NORMAL`, or `HIGH` against the stored set points.
4. Reject invalid readings caused by no finger or excessive motion.
5. Sound a buzzer and light an LED when a reading is `LOW` or `HIGH`.
6. Store the heart-rate and SpO2 set points in an AT25LC512 SPI EEPROM so they are kept when the power is off.
7. Provide a keypad menu, started by raising the external interrupt (EINT0 switch), to change the set points and to set the RTC.
8. Enter every value with the digit keys, with an Enter key (`#`) to accept it and a Backspace key (`*`) to correct a mistake before it is accepted, and provide an Exit option (`C`) to leave the menu from any screen.
9. Keep the date and time using the on-chip RTC, and let the user set the hour, minute, second, date, month, year, and day of the week from the keypad.
10. Transmit each valid reading over Bluetooth, using the HC-05 module, as one readable text line.
11. Receive and display the data live in the Serial Bluetooth Terminal Android app.
12. Store the received data in a plain-text (`.txt`) log file, with timestamps, for future reference.
13. Keep the local display and alerts working when Bluetooth is not connected.
14. Build the firmware as modular, readable Embedded C with test-case validation.

---

## Existing System

Existing low-cost pulse oximeters show readings only on a built-in display. They usually have no wireless link, no way to record or share readings, and fixed internal limits. Users who want trends over time must write the values down by hand, and a remote caretaker cannot see the readings at all.

---

## Proposed System

PulseWave uses the LPC2148 to read raw red and infrared samples from the MAX30102 over I²C. The microcontroller filters the signal, detects pulse peaks to get heart rate, and computes SpO2 from the red-to-infrared signal ratio. Results go to the SSD1306 OLED, which shares the same I²C bus, and to the HC-05 over UART0.

Each reading is checked for validity first. Only valid readings are compared with the set points stored in the EEPROM and given a `LOW`, `NORMAL`, or `HIGH` status. The HC-05 sends one readable text line per valid reading, about once per second. The Serial Bluetooth Terminal app shows the lines live and saves them, with timestamps, to a text log file on the phone. The heart-rate and SpO2 set points are stored in an AT25LC512 SPI EEPROM. To change them, or to set the clock, the user presses the EINT0 switch, which raises an external interrupt, and then works through a menu shown on the OLED using the 4×4 keypad. Values are typed with the digit keys, corrected with Backspace (`*`), and accepted with Enter (`#`), and an Exit key (`C`) leaves the menu. A buzzer and LED alert the user when a reading is `LOW` or `HIGH`, and the on-chip RTC keeps the date and time shown on the OLED.

---

## System Overview

| Component | Function |
| :--- | :--- |
| **LPC2148 ARM7** | Main controller: sensor reading, signal processing, display, alerts, configuration menu, and Bluetooth output |
| **MAX30102** | Red and IR LED pulse-oximetry sensor with photodetector (I²C) |
| **SSD1306 OLED** | Local display of BPM, SpO2, status, date and time, and the keypad menu screens (I²C) |
| **AT25LC512 SPI EEPROM** | Non-volatile storage of the heart-rate and SpO2 set points (SPI) |
| **4×4 matrix keypad** | Menu navigation and entry of set points and RTC values, with Enter and Backspace keys (GPIO) |
| **EINT0 push button** | Raises the external interrupt that opens the configuration menu |
| **On-chip RTC** | Date and time; can be set from the keypad menu |
| **Buzzer and LED** | Local alert when a reading is `LOW` or `HIGH` (GPIO) |
| **HC-05 Bluetooth module** | Wireless serial link to the phone (UART0) |
| **Android phone with Serial Bluetooth Terminal** | Live display of received lines and a text log file on the phone |
| **Regulated power supply** | Power for the controller and peripherals |
---

## Block Diagram

 ![System Block Diagram](Docs/block_diagram.png)
 ---

### Block Diagram Connections

The MAX30102 and the SSD1306 OLED share a single I²C bus on the LPC2148 (SCL and SDA). The LPC2148 is the only master and the two devices are slaves at different addresses: `0x57` for the MAX30102 and `0x3C` for the OLED. The EINT0 switch is wired to the external interrupt input (`P0.16`), the 4×4 keypad and the buzzer/LED to general-purpose I/O pins, and the AT25LC512 EEPROM to the SPI interface. The HC-05 connects to UART0, with `TXD0` of the LPC2148 going to HC-05 `RXD` and HC-05 `TXD` going to `RXD0`. The on-chip RTC keeps the date and time. The HC-05 pairs with an Android phone running Serial Bluetooth Terminal, which shows the received lines and saves them to a text log file.

---

## Hardware Requirements

| Component | Purpose |
| :--- | :--- |
| **LPC2148 development board** | Main controller |
| **MAX30102 sensor module** | Heart rate and SpO2 sensing |
| **SSD1306 OLED (I²C)** | Local display |
| **AT25LC512 SPI EEPROM** | Storage of the heart-rate and SpO2 set points |
| **4×4 matrix keypad** | Menu navigation and entry of set points and RTC values |
| **EINT0 push button** | Opens the configuration menu through the external interrupt |
| **Buzzer and LED** | Audible and visual alert |
| **HC-05 Bluetooth module** | Wireless data link |
| **Pull-up resistors on SDA and SCL of the shared I²C bus** | Reliable I²C operation |
| **Level matching for the HC-05 RXD line** | The LPC2148 uses 3.3 V logic; check that the HC-05 RXD input is not driven above its rating |
| **Backup battery for the RTC** | Keeps the date and time when the main power is off |
| **Regulated power supply** | Stable 3.3 V and 5 V rails as required by each module |

---

## Software Requirements

1. Keil µVision IDE for LPC2148 Embedded C development.
2. Flash Magic for programming the LPC2148.
3. Serial Bluetooth Terminal (Android app) for live viewing and text logging of the received data.
4. Optional: a PC terminal tool such as PuTTY or RealTerm, with the HC-05 paired as a COM port, to log the same stream on a PC.
5. A text editor, or a spreadsheet import, to open and review the saved `.txt` log.

---

## Working Principle

1. **Initialization:** On power-up the LPC2148 initializes the shared I²C bus, MAX30102, SSD1306, SPI and EEPROM, keypad, RTC, UART0, EINT0, buzzer and LED, and timer.
2. **Set point retrieval:** The heart-rate and SpO2 set points are read from the EEPROM over SPI. If the EEPROM is blank or the stored data is invalid, the factory defaults are used and written back.
3. **Splash and ready screen:** The OLED shows the project name and then a `"Place finger"` prompt.
4. **Sampling:** The MAX30102 samples red and IR light reflected from the fingertip and stores the samples in its FIFO. The LPC2148 reads them over I²C.
5. **Finger detection:** If the IR level is below a set threshold, no finger is assumed and the display shows `"No finger"`. Nothing is sent as a valid reading.
6. **Filtering:** The IR signal is smoothed and its DC level removed so that the pulse waveform stands out.
7. **Heart rate:** Peaks in the filtered IR signal are detected, and the time between peaks gives the beat interval. Intervals are averaged over a short window to get BPM.
8. **SpO2:** The AC and DC components of the red and IR signals give a ratio, which is converted to SpO2 using a calibration formula.
9. **Validation:** Readings outside realistic ranges, or taken during heavy motion, are marked invalid and not classified.
10. **Status classification:** Valid HR and SpO2 are compared with the stored set points and labelled `LOW`, `NORMAL`, or `HIGH`.
11. **Alert:** If a `LOW` or `HIGH` status persists for a few consecutive valid readings (for example three), the buzzer and LED are switched on. They switch off when the readings return to normal.
12. **Display:** The OLED shows BPM, SpO2, both statuses, and the RTC date and time, and refreshes about once per second.
13. **Bluetooth transmission:** The values are formatted as one readable text line, for example `HR: 78 BPM (NORMAL) | SPO2: 98% (NORMAL)`, and sent through UART0 to the HC-05 with a `\r\n` line ending.
14. **Phone display and logging:** Serial Bluetooth Terminal shows each line live. With logging on, it stores each received line, with a timestamp, in a text file on the phone.
15. **Configuration request:** When the user presses the EINT0 switch, the external interrupt service routine sets a flag. The main loop sees the flag, pauses measurement, and opens the main menu on the OLED.
16. **Menu selection:** From the main menu the user chooses Set points or Set date and time, and then the exact item to change (for example heart-rate low, or minute). The Exit key (`C`) leaves the menu from any screen.
17. **Keypad entry, validation, and storage:** The user types the new value with the digit keys, uses Backspace (`*`) to remove a wrong digit, and presses Enter (`#`) to accept it. A valid set point is applied and saved in the EEPROM over SPI. A valid RTC value is written to the RTC registers. An invalid value is rejected with a message and the old value is kept. The user can then edit another item or press Exit (`C`) to leave the menu, and measurement resumes.
18. **Continuous operation:** The measurement, alert, display, and Bluetooth steps repeat. If no phone is paired, the local display and alerts continue unaffected.

### Flow Summary

`Power-up → Initialize peripherals → Load set points from EEPROM → Wait for finger → Read samples → Filter → Compute HR and SpO2 → Validate → Classify against set points → Alert if LOW or HIGH → Display on OLED → Send text line over Bluetooth → Phone shows and logs it (EINT0 pressed: open menu → change set points or RTC with digits, Backspace and Enter → save to EEPROM or RTC → Exit menu) → Repeat.`

---

## Keypad Menu: Set Points and RTC Settings

The values below are illustrative resting-adult examples and are the factory defaults. Limits for a particular person must be set by a qualified healthcare professional. The defaults are defined in one configuration header (`config.h`), and the active set points are held in the EEPROM and can be changed with the keypad.

| Parameter | Example limit | Status |
| :--- | :--- | :--- |
| **Heart rate** | Below 60 BPM | LOW |
| **Heart rate** | 60 to 100 BPM | NORMAL |
| **Heart rate** | Above 100 BPM | HIGH |
| **SpO2** | Below 94% | LOW |
| **SpO2** | 94% and above | NORMAL |

### Set Point Storage in the AT25LC512 EEPROM (SPI)

The heart-rate and SpO2 set points are stored in an AT25LC512 SPI EEPROM, so they are kept when the power is switched off. At start-up the firmware reads them from the EEPROM. If the EEPROM is blank or the stored data fails a check, the factory defaults from `config.h` are used and written back.

| Address | Content |
| :--- | :--- |
| `0x0000` | Validity marker |
| `0x0001` | Heart-rate low set point (BPM) |
| `0x0002` | Heart-rate high set point (BPM) |
| `0x0003` | SpO2 low set point |
| `0x0004` | Checksum of the bytes above |

The EEPROM is accessed over SPI with the standard read, write-enable, and write instructions. The firmware writes only when a set point actually changes, to limit wear, and waits for each write cycle to finish before the next access. The RTC values are not stored in the EEPROM, because the RTC keeps running on its own backup battery.

### Opening the Menu with EINT0

The menu is started by raising the external interrupt with the EINT0 switch. The interrupt service routine only sets a flag; the main loop then opens the menu, so no long work is done inside the interrupt.

1. Press the EINT0 switch. The interrupt service routine sets a configuration-request flag.
2. The main loop sees the flag, pauses measurement, and shows the main menu on the OLED.
3. Choose Set points or Set date and time with the keypad.
4. Choose the item to change, type the value, correct it with Backspace (`*`) if needed, and press Enter (`#`) to accept it.
5. The firmware validates the value. A valid value is applied (saved in the EEPROM for a set point, or written to the RTC for date and time). An invalid value is rejected with a message and the old value is kept.
6. After a value is accepted, the main menu is shown again so another item can be changed. Press `C` (Exit) on any menu screen to leave the menu. Normal measurement resumes.

EINT0 is taken on pin `P0.16`, because `P0.1` is used as `RXD0` by the HC-05 link. The switch should be debounced, either with a small capacitor or by ignoring further requests for a short time in software.

### Menu Structure

The menu has a main menu and two item menus. There is no Back key: the only way out is the Exit key (`C`). After a value is accepted with Enter (`#`), the firmware returns to the main menu, so the user can pick another item without leaving. Each screen is drawn on the OLED and the keypad keys have a fixed meaning on every screen.

| Screen | Keys and result |
| :--- | :--- |
| **Main menu** | `A` = Set points, `B` = Set date and time, `C` = Exit menu |
| **Set points menu** | `1` = Heart-rate low, `2` = Heart-rate high, `3` = SpO2 low, `C` = Exit menu |
| **Date and time menu** | `1` = Hour, `2` = Minute, `3` = Second, `4` = Date, `5` = Month, `6` = Year, `7` = Day of week, `C` = Exit menu |
| **Value entry screen** | Shows the item name, the current value, and the digits being typed. Keys: `0` to `9` enter digits, `*` Backspace, `#` Enter, `C` Exit menu. After Enter the main menu is shown again. |

**Exit option:** the `C` key is the only Exit key and works on every menu screen, including the value entry screen. It closes the menu at once and returns to the measurement screen. Values already accepted with Enter stay saved. A value that is still being typed when Exit is pressed is discarded and the old value is kept.

### Entering Values: Enter and Backspace

| Key | Function on the value entry screen |
| :--- | :--- |
| `0` to `9` | Append a digit to the entry buffer. Extra digits beyond the maximum length for that item are ignored. |
| `*` (Backspace) | Delete the last digit typed, so a mistake can be corrected without starting again. If the buffer is empty, nothing happens. |
| `#` (Enter) | Accept the typed value. It is validated, applied, and saved. An empty entry is ignored and the old value is kept. |
| `C` (Exit) | Leave the menu without changing the value being typed. The old value is kept and measurement resumes. |

The OLED shows the entry buffer as it is typed, with a cursor, so the user sees each digit and each Backspace immediately. The entry buffer holds at most four digits (the year needs four). Keys are debounced and a key is accepted once per press.

### RTC Settings from the Keypad

The date and time shown on the OLED come from the on-chip RTC of the LPC2148. From the Date and time menu the user can set each field separately, so a single wrong field (for example only the minute) can be corrected without re-entering the rest.

| Field | Digits | Allowed range (example) | Validation |
| :--- | :--- | :--- | :--- |
| **Hour** | 2 | 0 to 23 | Range check |
| **Minute** | 2 | 0 to 59 | Range check |
| **Second** | 2 | 0 to 59 | Range check |
| **Date (day of month)** | 2 | 1 to 31 | Checked against the current month and year, including leap years (for example 30 February is rejected) |
| **Month** | 2 | 1 to 12 | Range check; rejected if the current date would become invalid (for example month 2 while the date is 31) |
| **Year** | 4 | 2000 to 2099 | Range check; 29 February is accepted only in a leap year |
| **Day of week** | 1 | 1 to 7 (1 = Monday to 7 = Sunday) | Range check; the OLED shows the day name |

When the user presses Enter on a valid value, the firmware stops the RTC clock, writes the new value to the matching RTC register (`SEC`, `MIN`, `HOUR`, `DOM`, `MONTH`, `YEAR`, or `DOW`), and restarts the clock. Writing the second field restarts the seconds count from the new value. The RTC keeps the date and time while the main power is off only if the backup battery is fitted.

---

## Bluetooth Transmission and Text Logging

PulseWave sends each valid reading as one plain-text line through UART0 to the HC-05. The Serial Bluetooth Terminal Android app receives the lines and can save them to a text (`.txt`) file on the phone, which gives a log for future reference.

### HC-05 and Link Settings

| Setting | Value |
| :--- | :--- |
| **HC-05 mode** | Slave, data mode (SPP) |
| **UART0 baud rate** | 9600, matching the HC-05 data-mode baud rate (check your module) |
| **Frame** | 8 data bits, no parity, 1 stop bit |
| **Pairing** | Pair in Android Bluetooth settings first; the PIN is commonly `1234` or `0000` |
| **App connection** | Connect to the HC-05 as a classic Bluetooth (SPP) device, not BLE |
| **Line ending** | `\r\n` after every line, because the app is line-oriented |

### Text Line Format

Each valid reading is one human-readable line, so the saved `.txt` log makes sense on its own:

```text
HR: 78 BPM (NORMAL) | SPO2: 98% (NORMAL)
```

The status words are `LOW`, `NORMAL`, and `HIGH`. When no finger is detected, the firmware sends `No finger` instead, so idle periods are visible in the log.

### Logging with Serial Bluetooth Terminal

1. In the app settings, set the folder where saved files and logs are stored (`Save + log folder` under Settings → Misc). Menu names can differ between app versions, so confirm them in your version.
2. Turn on timestamps in the app settings, so every received line is stored with its date and time (timestamps with date are available from app version 1.39).
3. Connect to the HC-05 and start logging before placing the finger on the sensor.
4. Stop logging when the measurement session is finished.
5. Copy the `.txt` file from the phone to a PC for later review.

The log timestamps come from the phone. The on-chip RTC keeps the device date and time shown on the OLED, and it can be set from the keypad menu. If the log must not depend on the phone clock, the RTC time can also be added as a time field in each line.

### Example Log File

```text
[2026-11-20 10:30:01] HR: 78 BPM (NORMAL) | SPO2: 98% (NORMAL)
[2026-11-20 10:30:02] HR: 80 BPM (NORMAL) | SPO2: 97% (NORMAL)
[2026-11-20 10:30:03] HR: 108 BPM (HIGH) | SPO2: 96% (NORMAL)
```

The log is plain text, so it opens in any text editor. It can also be imported into a spreadsheet by splitting on the `|` and `:` characters.

### Optional PC Logging

The HC-05 can also pair with a PC as a COM port. A tool such as PuTTY or RealTerm can then record the same stream to a text file.

### Example Readings

These are illustrative values, not real patient measurements.

| Time (s) | HR | SpO2 | HR status | SpO2 status |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 78 | 98% | NORMAL | NORMAL |
| 2 | 80 | 97% | NORMAL | NORMAL |
| 3 | 108 | 96% | HIGH | NORMAL |
| 4 | 55 | 95% | LOW | NORMAL |
| 5 | 84 | 91% | NORMAL | LOW |

---

## Proposed Firmware Architecture

| Layer | Module | Responsibility |
| :--- | :--- | :--- |
| **Application** | `main`, `oxybeat_app`, `config_menu` | Top-level loop, state handling (idle, measuring, configuring), keypad-driven menu for set points and RTC with Enter and Backspace handling |
| **Middleware** | `hr_SPO2_algo`, `status`, `setpoints`, `rtc_set`, `bt_format` | Filtering, peak detection, SpO2 calculation, `LOW`/`NORMAL`/`HIGH` classification, loading, validating and saving set points with a checksum, validating and writing RTC fields, and building the readable text line for Bluetooth |
| **Drivers** | `i2c`, `max30102`, `ssd1306`, `spi`, `at25lc512`, `keypad`, `eint0`, `rtc`, `uart0`, `hc05`, `buzzer_led` | Hardware access for each peripheral |
| **Support** | `timer`, `delay`, `config.h`, `types.h` | Timing, constants (default set points, thresholds, RTC ranges, baud rate, addresses), and shared types |

**Coding practices:** one header and one source file per module; a module prefix on every public function; no magic numbers; a buffer-based OLED driver so the screen is drawn in memory and sent in one transfer; input validation on all computed and typed values; and timer-driven scheduling instead of long blocking delays.

---

## Proposed Test Cases

| ID | Area | Test | Expected result |
| :--- | :--- | :--- | :--- |
| **TC01** | Startup | Power on | Splash screen, then `"Place finger"` prompt |
| **TC02** | I²C | Read the MAX30102 part ID and write to the OLED | Correct ID returned; OLED also responds on the same bus |
| **TC03** | Finger detection | No finger on sensor | `"No finger"` on the OLED; No finger line sent over Bluetooth |
| **TC04** | Measurement | Finger placed and held still | Stable BPM and SpO2 within a few seconds |
| **TC05** | Validation | Move the finger heavily | Reading marked invalid and not classified |
| **TC06** | Classification | HR above the high set point | Status `HIGH` |
| **TC07** | Classification | HR below the low set point | Status `LOW` |
| **TC08** | Classification | SpO2 below the low set point | Status `LOW` |
| **TC09** | Classification | Values exactly on a set point | Boundary handled as defined in `config.h` |
| **TC10** | Alert | `LOW` or `HIGH` status persists for the required number of readings | Buzzer and LED switch on |
| **TC11** | Alert | One abnormal reading, then normal | No alert is raised |
| **TC12** | Alert | Readings return to normal | Buzzer and LED switch off |
| **TC13** | EEPROM | Power on with a blank EEPROM | Factory defaults are used and written back |
| **TC14** | EEPROM | Change a set point, then power-cycle | The new set point is restored from the EEPROM |
| **TC15** | EEPROM | Corrupt the checksum | Defaults are loaded instead of invalid data |
| **TC16** | EINT0 | Press the EINT0 switch during measurement | Main menu opens; the ISR only sets a flag |
| **TC17** | EINT0 | Press the switch with contact bounce | Menu opens once only |
| **TC18** | Keypad | Press every key | Each key is detected correctly |
| **TC19** | Menu | Open the set points menu and the date and time menu from the main menu | Each screen opens as described; there is no Back key and the only way out is Exit (`C`) |
| **TC20** | Menu exit | Press `C` (Exit) on the main menu, the set points menu, and the date and time menu | Menu closes each time and the measurement screen returns |
| **TC21** | Menu exit | Accept a value with Enter, then press `C` (Exit) | Menu closes and the accepted value is kept after exit |
| **TC22** | Menu exit | Type digits on the entry screen, then press `C` | Typed value is discarded, old value kept, menu closes |
| **TC23** | Menu | Accept a value with Enter | Main menu is shown again so another item can be changed |
| **TC24** | Menu | Press `D` on every menu screen | No effect; `D` is not used in the menu |
| **TC25** | Menu exit | Exit the menu, then press EINT0 again | Menu reopens at the main menu; measurement resumed in between |
| **TC26** | Keypad | Select a set point and enter a valid value, then press Enter | Value is applied and saved |
| **TC27** | Keypad | Enter an out-of-range value, then press Enter | Rejected with a message; old value kept |
| **TC28** | Keypad | Enter a heart-rate low value at or above the high value | Rejected; old value kept |
| **TC29** | Backspace | Type a wrong digit, press Backspace, type the correct digit, press Enter | Only the corrected value is accepted |
| **TC30** | Backspace | Press Backspace on an empty entry | Nothing happens; no error or corruption |
| **TC31** | Enter | Press Enter with no digits typed | Ignored; old value kept |
| **TC32** | Entry length | Type more digits than the item allows | Extra digits ignored; display does not overflow |
| **TC33** | Set points | Lower the HR high set point below the current HR | Status becomes `HIGH` with the new set point |
| **TC34** | RTC set | Set the hour, minute, and second one at a time | Each field changes on the OLED and the clock keeps running from the new value |
| **TC35** | RTC set | Set the date, month, year, and day of week one at a time | Each field changes correctly and the day name is shown correctly |
| **TC36** | RTC set | Enter 30 for the date while the month is February | Rejected with a message; old value kept |
| **TC37** | RTC set | Enter 29 February in a leap year and in a non-leap year | Accepted in the leap year; rejected otherwise |
| **TC38** | RTC set | Enter out-of-range values (hour 24, minute 60, month 13, day 8) | Each is rejected; old value kept |
| **TC39** | RTC set | Set the time, then switch the power off and on with the backup battery fitted | The date and time are still correct after power-up |
| **TC40** | RTC | Run the device for several minutes | Date and time on the OLED advance correctly |
| **TC41** | Text format | Capture one transmitted line | Matches the documented line format and ends with `\r\n` |
| **TC42** | Bluetooth | Pair the phone and connect in Serial Bluetooth Terminal | Connection succeeds as a classic (SPP) device |
| **TC43** | Bluetooth | Keep the finger on the sensor | A new line appears in the app about once per second |
| **TC44** | Logging | Turn on timestamps and start logging | Each line in the saved file has date and time |
| **TC45** | Logging | Stop logging and open the saved file | File is plain text and opens in a text editor |
| **TC46** | Bluetooth | No device paired | OLED display and alerts continue normally |
| **TC47** | Bluetooth | Disconnect and reconnect the phone | Lines resume without resetting the device |
| **TC48** | Display | Run for 30 minutes | No flicker, corruption, or freeze |
| **TC49** | Comparison | Compare with a commercial fingertip oximeter | Readings agree within a reasonable tolerance for a prototype |

---

## Advantages

1. Low-cost, compact, and easy to build.
2. Clear local display with `LOW`, `NORMAL`, and `HIGH` status.
3. Local buzzer and LED alert for abnormal readings.
4. Set points are kept in the EEPROM when the power is off and can be changed from the keypad without reprogramming.
5. The date and time can be set from the keypad menu, field by field, without reprogramming.
6. Simple, consistent key use: digits to type, Backspace (`*`) to correct a mistake, Enter (`#`) to accept, `C` to exit the menu.
7. Wireless data transfer to a phone over Bluetooth.
8. Works standalone when no Bluetooth device is connected.
9. Simple text data format that works with the Serial Bluetooth Terminal app and gives a text log file.
10. Modular firmware that is easy to extend and test.
11. Good learning project for I²C, SPI, UART, interrupts, RTC, and signal processing on ARM7.

---

## Applications

1. Home health monitoring and fitness tracking.
2. Educational demonstrations of biomedical sensing.
3. Basic remote monitoring of an elderly person or patient.
4. Academic mini-projects and final-year projects.
5. Physiological data logging experiments.

---

## Limitations

1. Readings are affected by contact, ambient light, cold fingers, and nail polish.
2. SpO2 accuracy depends on calibration and is lower than in certified devices.
3. Bluetooth range is limited to roughly 10 metres in open space.
4. Readings are not stored on the device. The log exists only in the phone's text file, so readings are lost if logging is not running in the app.
5. Log timestamps come from the phone clock, not from the device.
6. Measurement is paused while the menu is open.
7. The 4×4 keypad has no dedicated Backspace or Enter keys, so `*` and `#` are used for them, and a mistake can only be corrected one digit at a time.
8. The RTC must be set by the user after the first power-up or after the backup battery has been removed.
9. The EEPROM has a limited number of write cycles, so set points are written only when they change.
10. The RTC keeps the date and time only while a backup battery or main power is present.
11. The system is an educational prototype and not a certified medical device, so it must not be used for diagnosis or treatment decisions.

---

## Future Scope

1. A custom Android app with graphs and history.
2. Storing readings with RTC timestamps in the external EEPROM.
3. Setting the RTC automatically from the phone over Bluetooth.
4. Battery operation with a charging circuit and low-battery indication.
5. Heart-rate variability analysis and live pulse waveform display.
6. Wi-Fi or cloud upload for remote review.

---

## Conclusion

PulseWave combines the LPC2148, MAX30102, SSD1306 OLED, HC-05, AT25LC512 SPI EEPROM, 4×4 keypad, EINT0 switch, RTC, and buzzer/LED into a compact pulse oximeter and heart-rate monitor with wireless output. It measures heart rate and SpO2, validates each reading, shows the values with a clear status, and alerts the user when a reading is `LOW` or `HIGH`. A keypad menu, opened through an external interrupt, lets the user change the set points stored in the EEPROM and set the RTC hour, minute, second, date, month, year, and day, with an Enter key to accept each value and a Backspace key to correct mistakes. The readings are sent over Bluetooth to Serial Bluetooth Terminal, where they are viewed live and saved in a text log file. The design is simple, modular, and affordable, and it provides a practical base for further healthcare IoT work.

## Hardware outputs
 ![System Block Diagram](Docs/Components_imege.jpg.jpeg)
  ![System Block Diagram](Docs/Components_imege.jpeg)

---

## Abbreviations

| Abbreviation | Full Form |
| :--- | :--- |
| **SPO2** | Peripheral Oxygen Saturation |
| **BPM** | Beats Per Minute |
| **LPC2148** | Low Power Controller 2148 Microcontroller |
| **ARM7** | Advanced RISC Machine 7 |
| **MAX30102** | Pulse Oximetry and Heart-Rate Sensor Module |
| **OLED** | Organic Light Emitting Diode |
| **SSD1306** | Solomon Systech 1306 OLED Controller |
| **HC-05** | Bluetooth serial (SPP) module |
| **UART** | Universal Asynchronous Receiver Transmitter |
| **I²C** | Inter-Integrated Circuit |
| **SPI** | Serial Peripheral Interface |
| **EEPROM** | Electrically Erasable Programmable Read-Only Memory |
| **AT25LC512** | 512-kilobit SPI serial EEPROM |
| **RTC** | Real-Time Clock |
| **EINT0** | External Interrupt 0 |
| **ISR** | Interrupt Service Routine |
| **GPIO** | General-Purpose Input/Output |
| **FIFO** | First In First Out |
| **IR** | Infrared |
| **LED** | Light Emitting Diode |
