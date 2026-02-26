# Joe Phone

## A phone pickup replacement

### About this project
i wanted to make this as a replacement for picking up your phone getting distracted and scrolling through TikTok for hours wasting time and brain cells (not me but definitely you). It has the time, date, server log capability and an inspirational quote

> **Notice**
> Some features require wifi or internet connection


## Parts List

### Screen Specs:
-- 2.8"
-- ILI9341
-- 240 * 320
-- TFT & SPI
-- LCD colour screen

### Any Micro Controller:
-- I used a Waveshare ESP32-S3-Zero
-- Any micro controller should work as long as it can run compiled C

### Momentary Switches:
-- You will need 3 momentary switches minimum but they usually come in larger amounts still at fairly cheap prices

---
## Setup
You will need to add in details in the arduino_secrets.h file that are missing
> These are necesarry for most functions of the device so are required for compilation

You will then need to add the file location of arduino_secrets.h at line 11 of [`main.ino`](./main.ino)
> You can use exact or relative path

If you have a different pin configuration to mine you will need to change the pin numbers
> Pin numbers at lines 17-22 and 32-34

Install (some may be pre-installed) the relevant packages
-- stdio.h
-- pthread.h
-- Arduino_GFX_Library.h
-- WiFi.h
-- WiFiClientSecure.h

> Use the arduino IDE package manager for easier install and compiling

## Wiring

You need to wire your screen to your micro controller's GPIO pins. the pin order does not matter but there are standards/commonly used ones that make debug easier. See an exmple bellow


![example of circuit](assets/circuit-example.png)
>Just an example of the wiring not an acurrate pcb design








