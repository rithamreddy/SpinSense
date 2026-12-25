# SpinSense

<img src="assets/front.png" width="700">

SpinSense is a custom LIDAR mapping module that maps out any room you need. It uses a single point LIDAR sensor which rotates on a custom PCB board while measuring the distance of every object and turning those readings into a 2D point cloud.

## Features

- 360 degree view with 1 second revolutions
- Motor speed control using a magnet and a hall sensor with auto adjusting code
- Live 2D point cloud maps made using constant readings from the LIDAR Sensor
- Twist on cover for easy access to inside without any other hardware needed
- 2 custom PCBs

## CAD

<img src="assets/cad.png" width="700">

| Inside | Back |
|---|---|
| <img src="assets/inside.png"> | <img src="assets/back.png"> |

[Full CAD in Onshape](https://cad.onshape.com/documents/2f5628866c11399225e63c82/w/9f1fccc70c48d269ff80913b/e/53551c14ec877a8bb3578c7a?renderMode=0&uiState=6b2dfd98ac813d967e97758f)

## PCB

### Base Board
<img src="assets/main_pcb.png" width="600">
<img src="assets/schematic.png" width="700">

### Spinner Board
<img src="assets/spinner_pcb.png" width="500">
<img src="assets/spinner_schematic.png" width="400">

## BOM
| Item | Purpose | Price | Source |
|---|---|---|---|
| TF-Luna LiDAR | Measures the distance to whatever it's pointing at | $24.00 | Amazon |
| Main PCB + Spinner PCB | Main board runs everything and the spinner board holds the LiDAR | $37.99 (with shipping) | JLCPCB |
| Slip Ring (6 wires) | Lets the LiDAR spin without twisting wires | $1.17 | AliExpress |
| N20 Motor (6V, 500RPM) | Spins the LiDAR | $4.64 | AliExpress |
| GT2 Belt (166mm) | Connects the motor to the 56 tooth gear | $2.04 | AliExpress |
| GT2 Pulley (16 teeth) | Goes on the motor and powers the belt | $3.30 | AliExpress |
| 6802-2RS Ball Bearing | Lets the gear spin smoothly | $3.88 | AliExpress |
| M3 Heat Set Inserts | Gives the screws metal threads in the 3D prints | $3.29 | AliExpress |
| M1.6, M2 and M3 Screws | Holds the motor, gear, LiDAR and main PCB in place | $6.81 | AliExpress |
| M2 Hex Nuts | Goes on the ends of the M2 screws | $2.77 | AliExpress |
| Flux | Makes soldering the ESP32 easier | $4.99 | AliExpress |
| ESP32-S3-WROOM-1-N4 | Runs the code and sends the readings to the computer | $5.52 | DigiKey |
| Hall Sensor (DRV5023) | Detects the magnet once every turn | $0.87 | DigiKey |
| Magnet | Marks the start of each turn | $0.19 | DigiKey |
| 10uF and 100uF Capacitors | Keeps the power steady | $0.62 | DigiKey |
| 3D Printer + Filament | Prints the case, gear and LiDAR bracket | Owned | |
| Soldering Iron + Solder | Solders the parts that JLCPCB doesn't | Owned | |
| | | | **Total: $102.08** |
