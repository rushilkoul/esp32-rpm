# ESP32 Hall Sensor RPM Meter (WIP)

a simple real-time RPM measurement system using an ESP32 and a hall effect sensor

## hardware

* ESP32
* A3144 Hall Effect Sensor
* 10kΩ resistor (pull-up)
* 0.1µF capacitor (decoupling)
* Small magnet
* Breadboard + jumper wires
* DC motor (for physical testing, mouting the magnet onto a disk spinning by the motor brought near the sensor to estimate RPM)

## how it works

the hall sensor outputs a digital signal:

* **HIGH (1)** - No magnetic field
* **LOW (0)** - Magnet detected

Each time the magnet passes the sensor, the output toggles, so i can estimate the RPM of a spinning disk with a mounted magnet by applying some cool math to the frequency of the switching of this signal


## circuit

### A3144 pinout

with the flat face of the sensor facing you:

```
LEFT - OUT
MIDDLE - GND
RIGHT  - 3.3V
```

> NOTE: This is the pinout with the sensor that i have. I saw many references online with the OUT and 3.3V pins interchanged. not sure because im shit and more importantly very new to microcontrollers but flipping the hall sensor worked so ig these are the pins that this sensor has got

* VCC - ESP32 3.3V
* GND - ESP32 GND
* OUT - GPIO (D5 used here)

#### Pull-up resistor:

* Between **OUT and 3.3V**

#### Capacitor:

* Between **3.3V and GND**

## Software setup:
You need python and platformIO.

```bash
pipx install platformio
```
```bash
pio run -t compiledb # create compile_commands json
# NOTE: clangd wants to throw a fit with the platformIO vsc extension. 
# I had to fallback to Microsoft's C/C++ extension :( although 
# the program compiles fine with the pio CLI but vsc intellisence was crying so idk
# anyway i had issues with vsc until this command below

pio init --ide vscode  
```

After initial setup:
```bash
pio run # initially compile and download dependencies
pio run -t upload      # build & upload
pio device monitor -b 115200     # open monitor
```


## Expected Output
`192.168.4.1/` hosts a webpage with the live RPM count using *websockets* very cool



## next steps

- [x] implement pulse counting
- [x] Calculate RPM accurately
- [x] Build ESP32 web dashboard
 
All done! yay