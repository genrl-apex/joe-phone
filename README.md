# Joe Phone

## A phone pickup replacement

### About this project
i wanted to make this as a replacement for picking up your phone getting distracted and scrolling through TikTok for hours wasting time and brain cells (not me but definitely you). It has the time, date, server log capability and an inspirational quote

> **Notice**
> Some features require wifi or internet connection

## Links

>[parts-list](./README.md#parts-list)

>[setup](./README.md#setup)

>[wiring](./README.md#wiring)

>[server-logs](./README.md#server-logs)

## Parts List

### Screen Specs:
- 2.8"
- ILI9341
- 240 * 320
- TFT & SPI
- LCD colour screen

### Any Micro Controller:
- I used a Waveshare ESP32-S3-Zero
- Any micro controller should work as long as it can run compiled C

### Momentary Switches:
- You will need 3 momentary switches minimum but they usually come in larger amounts still at fairly cheap prices

---
## Setup
You will need to add in details in the arduino_secrets.h file that are missing
> These are necesarry for most functions of the device so are required for compilation

You will then need to add the file location of arduino_secrets.h at line 11 of [main.ino](src/main.ino)
> Copy the format of the example file and fill in your information

If you have a different pin configuration to mine you will need to change the pin numbers
> Pin numbers at lines 17-22 and 32-34 in [main.ino](src/main.ino)

Install (some may be pre-installed) the relevant packages
- stdio.h
- pthread.h
- Arduino_GFX_Library.h
- WiFi.h
- WiFiClientSecure.h

> Use the arduino IDE package manager for easier install and compiling

## Wiring

You need to wire your screen to the relevant pins on your microcontroller. Check your boards pinout diagram to see which the pins support SPI. See an exmple bellow


![example of circuit](assets/circuit-example.png)
>Just an example of the wiring not an acurrate pcb design


## Server Logs

This function is essentially the client in a tcp client-server connection. It will print whatever data it receives from a connection continuously. There is an example of a server you can use written in python [server.py](./server.py). You could edit the python file to read from a text file or send exceptions from another program so you can get your servers logs without needing a monitor.

## Credit 

I used [lopaka.app](https://lopaka.app) to make the gui's for this project and would highly recommend it as it provides a helpeful and easy interface to simply design gui's using lots of different packages and screen sizes. See an example below.

![example of lopaka.app](assets/lopaka-screenshot.png)

I would also like to thank all of the people on forums and github issue pages who helped me with troubleshooting.
