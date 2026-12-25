---
title: "SpinSense"
github: "https://github.com/rithamreddy/SpinSense"
description: "SpinSense is a custom LIDAR mapping sensor module that uses a single point LIDAR sensor which rotates on a custom PCB board in order to map out any room you take the puck into will map out the entire room on a 2D point cloud using SLAM."
created_at: "2026-12-03"
total_time: "20h 30m"
---

# December 3, 2026: December 3rd: Initial Research Pt.1
<!-- fabricate:entry 4615 -->

I mostly spent today researching exactly what parts and software I would need in order to make this project. Specifically, my main goal was figuring out how to incorperate the LIDAR sensor and the motor together, in order to make SLAM mapping work.

## Lidar Module

I first decided to figure out which LIDAR module I would use and ended up picking the TF-Luna single point sensor since its pretty budget friendly, compact, and its measurement accuracy was pretty good for the sensing range I was going for. After reviewing the datasheet for it I got these specifications:

- Measurement Range: 0.2-8m depending on the measurement surfaces reflectivity.
- Measurement Rate: 1-250HZ (so about 0.01 - 0.0004 seconds which is perfect for mapping out coordinates)
- Accuracy: +- 6cm up to 3m

![](https://fabricate.hackclub-assets.com/f46714c453d64cb8012e1dfe4e4a9cd61ae4cc3875729c370127ded9eac62be3/image-png/image.png)

## Rotating LIDAR w/ SLAM Mapping

I found similar uses of using LIDAR for SLAM mapping on many different self driving car projects online and researched more on the actual math on how using a stepper motor and Lidar sensor can together collect different distance measurements and angles. The measurments are plotted into coordinates by using this formula:


- x = Rcos(theta), y = Rsin(theta) 
- With R = measurement distance, and theta = measurement angle
![](https://fabricate.hackclub-assets.com/c68d5e0be5810b4545bde056b05c7b378237f9cad1434a061e88dc3d40f95577/image-png/image.png)


By using the formula for every different LIDAR point reading, It is able to create a 2D point cloud which maps out different surfaces it detects and plots them by converting polar coordinates into cartesian coordiantes.

## Next Steps

- Decide appropriate microcontroller for the project
- Figure out continuous rotation method and design

Timelapse: https://lapse.hackclub.com/timelapse/MfZmjtWmbBHZ

**Total time spent: 36m**

# December 5, 2026: December 4th: Initial Research Pt.2
<!-- fabricate:entry 4841 -->

After yesterday, I wanted to focus more on that actual driving mechanisms that will allow the sensor to capture everything around it (so mainly just making it spin really fast). So I started looking for a few differnt methods the entire data collection system could work and heres what I found:

## Design Frame

I started mapping out a very rough design of the entire frame to first get a good idea of what my design will incorperate and how everything will fit in based on my findings from my research yesterday:

![](https://fabricate.hackclub-assets.com/785aacafad0d6fdd22d6976e608d92fcf639db0bdb17d13e65b4eefc86a77480/image-png/Screenshot%202026-12-05%20at%209.34.25%E2%80%AFPM.png)

I figured it would be best to have 2 seperate pcbs, One for all the enviornment sensory stuff, and one for all the actual driving and computing componenets, like the micrcontroller, motors, etc.

## Motor Driver and Electronics

I started off by figuring out arguably one of the most important parts of making my project functional: the motors. I learned that motor drivers allow certain microcontrollers to supply current needed for motors, and control the motors speed and direction. 

I also learned about H-Bridges and their main purpose is to allow motors to be able to switch spin direction so I felt it was another important component to include as part of my motor.

## Belts and Pulleys

After finalizing all the motor stuff, I decided to look more into how im going to transfer my motors spin to the pcb. A few ideas I had were just directly connecting the motor to the pcb, using gears to drive it, or the idea I chose: using belts and pulleys to drive the pcb. By using belts and pulleys, it will allow me to easily modify the torque and speed I need while also being able to place the motor pretty much anywhere on the base so it will be a lot easier to arrange stuff around later.

## Slip Rings

However, after further research, I realized that spinning 2 different componenets, that will also be connected together by some wires, is definetely not ok because then my wires are just going to be a jumbled mess and twist up in a knot when spinning. In order to solve this, I decided I would need to rely on slip rings, which allow me to transfer signal between the 2 pcbs while also allowing the sensor to spin at high speeds.

A negative to this choice however, is that slip rings do have some limitations to stuff like max RPM, and the number of electrical circuits they can actually support so it will defnetely be something I have to plan around

## Position Tracking

After realizing that motors do not directly track position, I figured I would need some sort of method to track position that way my 2D point cloud output would be as accurate as possible. For this reason, I decided to use a hall sensor which is able to record every single revolution the sensor makes and also create references points for the motor to follow

## Firmware

Finally, I looked into the programming behind spin and any last things I should probably implement so the tracker has an easy time recording. I learned about PID loops for motor control and how it uses feedback loops to make the motor stay at a consistent speed. This will allow the LIDAR sensor to scan with a constant speed, without any jumps.

## Next Steps:
- Start BOM with the main base parts
- Compare different motors and find one that will suit my needs
- Calculate different ratios of belts and pulleys to get my desired RPM and Torque
- Begin desinging the base of the module

Timelapse: https://lapse.hackclub.com/timelapse/CzsxTYHIYdBo

**Total time spent: 1h**

# December 6, 2026: December 5th: Initial Research Pt.3
<!-- fabricate:entry 4993 -->

Today I mainly decided to go out and find the parts I looked at last time and get a rough estimate on the cost and also find out the exact dimensions all my parts would need so I could actually start designing out the entire base.

![](https://fabricate.hackclub-assets.com/2348530bb99cbba1feafeceb726d6dd540dc738ab84dc266b56dfaaa89179e5e/image-png/Screenshot%202026-12-06%20at%207.39.25%E2%80%AFPM.png)

## Next Steps
- Work on schematic for base PCB

Timelapse: https://lapse.hackclub.com/timelapse/a6TS7nZ0F7uW

**Total time spent: 1h 6m**

# December 6, 2026 (entry 2): December 6th: Schematic Design Pt.1
<!-- fabricate:entry 4995 -->

Today I started to work on the actual schematic for the base pcb in KiCad. I decided to start off with wiring up my microcontroller and power source first before wiring any of the motors and LIDAR connections

I first added the ESP32 module and assigned differnt pins for the sensors i'm going to use including the hall sensor, LIDAR sensor, and the motor driver.

I then decided to work more on the power module and for the ESP32. Since the ESP32 needs a stable 3.3V power supply, I added an AP112K voltage regulator so the power supplied by the USB-C can be converted from 5V to 3.3V. 

After that, I started working the actual USB connection in which I added an ESD protection IC to protect the USB lines.

Finally, I added a boot and reset button so I can reset the microcontroller whenver I need to. I also organized the schematic into their seperate sections so its a lot easier to read.

![](https://fabricate.hackclub-assets.com/924eb1cc88f9ce16eeff374e5e6eeea6808baa922bcf0ac5c16f781b5fe5bb91/image-png/Screenshot%202026-12-06%20at%207.43.52%E2%80%AFPM.png)

## Next steps:
- Continue and finish the schematic

PS: My lapse kept pausing and I lwk didn't realize until like 10 min after so my lapse time may be shorter than the time I put in

Timelapse: https://lapse.hackclub.com/timelapse/rKjvh9nYaf52

**Total time spent: 1h 30m**

# December 7, 2026: December 7th: Schematic Design Pt.2
<!-- fabricate:entry 5145 -->

Today I finished up the schematic for the base pcb by adding the Hall Sensor, Motor Driver, and the connector components and cleaning up a few things I did yesterday.

## Motor Driver

Since I'm using an ESP-32 as my microcontroller, I added a motor driver so that way, I can supply enough power to my motor and added the capacitors I needed using the datasheet. A few mistakes I made when doing this tho was misplacing a few capacitors once in a while (oops) and my ERC kept going haywire but I managed to fix it in the end.

## Hall Sensor

I then added the hall sensor so that way, I can detect position and number of revolutions by tracking the magnetic rotations of the motor. This will be really useful later when I'm making the interface to display accurate data and mapping out a 2D point cloud map.

![](https://fabricate.hackclub-assets.com/e391cbed4238d8bb0e4ef8c9bed69889ac4d35ac692186bf380a4f4f093b624b/image-png/Screenshot%202026-12-07%20at%208.36.21%E2%80%AFPM.png)

## Next Steps
- Start on the spinning pcb schematic

Timelapse: https://lapse.hackclub.com/timelapse/4RHHZHKALOyf

**Total time spent: 2h**

# December 7, 2026 (entry 2): December 7th: Schematic Design Pt.3
<!-- fabricate:entry 5164 -->

I decided to just get the spinner pcb schematic done tdy as well since I finished up with my work pretty early. The schematic was very simple cuz I mostly just planned it to only have the actual LIDAR sensor, and the slip ring connections from which the LIDAR sensor connects its wires to.
![](https://fabricate.hackclub-assets.com/8b04beb415047a0e93c08ca582cc733da179f045dbf9ecb25aec119e54818506/image-png/Screenshot%202026-12-07%20at%2011.59.24%E2%80%AFPM.png)
## Next Steps:
- Start with both PCBs!!!

Timelapse: https://lapse.hackclub.com/timelapse/GzGZHdxZx7jP

**Total time spent: 18m**

# December 8, 2026: December 8th: Base PCB Design Pt.1
<!-- fabricate:entry 5533 -->

Today I started with the design of my base PCB. I designed the board in a donut shape so that way, I would have space in the middle for the motors and slip rings components. After running the DRC, I noticed I had a few errors, such as a few components being too close to the edge, and also I did have an error in my schematic in which a few of my components arent properly connected to the 3.3v supply so I'll probably have to fix those later.

![](https://fabricate.hackclub-assets.com/3435cc3d4f02dbdfe5526b39a5cbefbf44f65bdbabfcf8aae6540a48aeecea5c/image-png/Screenshot%202026-12-08%20at%2011.08.52%E2%80%AFPM.png)

![](https://fabricate.hackclub-assets.com/1c939827a4171b35b11a34958ee275a907a6accd0a0efc1d956aa69184e0f68f/image-png/Screenshot%202026-12-08%20at%2011.09.28%E2%80%AFPM.png)

## Next Steps:
- Fix base PCB schematic
- Fix the DRC errors
- Start routing the base PCB

Timelapse: https://lapse.hackclub.com/timelapse/t0f-eh0tOCHK

**Total time spent: 1h**

# December 19, 2026: December 11th: Base PCB Design Pt.2
<!-- fabricate:entry 7035 -->

I finished routing the base PCB in kicad and fixed up some slight schematic issues that popped up. One of the biggest challenges i faced while routing this PCB was definetely routing around other traces which was really tedious and time consuming to just get all the traces right on the board without any DRC errors. using different vias definetely helped a ton and using a ground pour as well gave me an easy common ground to connect all my components to. I did have a few problems with the pour in my DRC reports as some parts of the PCB weren't getting a connection so I had to switch to direct connections for those components.

![](https://fabricate.hackclub-assets.com/347b1e810894c06d9623919fedebc0f0d6c53bbf1ea45ed28d503d6db463ec76/image-png/Screenshot%202026-12-19%20at%209.47.53%E2%80%AFPM.png)

![](https://fabricate.hackclub-assets.com/6ff3f8652728c0ad2ecd51bc2e51f1a78cf18bbeb6cc91d5c617a8828b7e2e88/image-png/Screenshot%202026-12-19%20at%209.48.17%E2%80%AFPM.png)

![](https://fabricate.hackclub-assets.com/cd9de2eaf5900ac9701ec8ad490777b07358d6b5fc790d396895b695749e0cd2/image-png/Screenshot%202026-12-19%20at%209.48.40%E2%80%AFPM.png)

## Next Steps:
- Start Spinner PCB Design
- Pick out part numbers in JLCPCB

Timelapse: https://lapse.hackclub.com/timelapse/2g_i5W3UYGk-

**Total time spent: 2h 48m**

# December 21, 2026: December 20th: PCB Design Pt.3
<!-- fabricate:entry 7327 -->

Today I finished a lot of stuff including the Spinning PCB design, half of the CAD base puck, and getting all the components matched up in JLCPCB. However, when I got the quote from JLCPCB, it was more than 100 bucks (yikes) which is js wayy out of my budget so I decided I would just get the bare boards and solder all the components myself to save money. I was able to get the motor mount and slip ring mount in the CAD and made a custom pulley gear that is able to be screwed along the slip ring so it can spin without any interference

![](https://fabricate.hackclub-assets.com/96480bddbf65dbbc7d337544341f02ce74aa6759a92432428735cb031919992c/image-png/Screenshot%202026-12-21%20at%208.34.26%E2%80%AFPM.png)

## Next Steps:
- Finish the CAD

Timelapse: https://lapse.hackclub.com/timelapse/A-ovCWLFzdFC

**Total time spent: 2h 42m**

# December 22, 2026: December 22nd: CAD Work
<!-- fabricate:entry 7464 -->

Today I decided to finish up the entire housing for both of my PCBs. I first started with the motor mount. Originally, what I was going to do, was js create a little box for it to sit in. However, when looking at the N20 motor I was going to use, I realize I would have to wire it from the bottom, so insted, I created a hanging shelf from the inner base shell wall. After then realizing that the shelf would be too flimsy, I added support ribs and adjusting slots so I can adjust the belt tension accordingly.

![](https://fabricate.hackclub-assets.com/240c3b6579a7eaa5b89ed6d8ff8644eb2ddfddf48607c8ee436153e244311856/image-png/Screenshot%202026-12-22%20at%207.35.08%E2%80%AFPM.png)

I then started the entire rotation mechniasm which the spinning PCB relies on. Once I realized that I had no feasible way to attach the LIDAR sensor onto the current pins, I decided to make a mount that uses the current middle 3 holes to mount the LIDAR sensor onto the middle of the spinning PCB.

![](https://fabricate.hackclub-assets.com/19dfef332328cca7ab044c2bfefc2dbb9859e00a9f01e2862ca2b074ab0ed800/image-png/Screenshot%202026-12-22%20at%207.30.12%E2%80%AFPM.png)

I also had to change the previous gear I made since before, I used the default spur gear maker onshape tool, but since the belt I am using doesnt have the same groove spacing, I modified the teeth spacing to match. I also created rails on either side to make sure that the pulley will mesh properly onto the gear and added holes to match the spinning PCB holes so the gear and the PCB can mesh together. I finally added a magnet placeholder at the bottom of the gear, so that way, the hall sensor on the base pcb can detect rotations every time the magnet crosses the hall sensor as well as a bearing slot in the middle, so the gear can free spin on the middle mount.

![](https://fabricate.hackclub-assets.com/6a7245c23a7d21cf700dee059944ed45f4b12119c18e0729137d2b349e833c4f/image-png/Screenshot%202026-12-22%20at%207.41.39%E2%80%AFPM.png)

for the cover, I came up with 3 different design choices which were either using magnets, screws, or creating my own twist and lock mechanism. I decided to go with the twist and lock mechanism because I wouldn't have to buy extra parts, and also deal with extra assembly when im making the build. It would also allow me to easily access the internal components of the puck anytime something breaks.

![](https://fabricate.hackclub-assets.com/9cee6d8c3a4cc82a27dc080987e9e9dd14b522ff4c75fe85328146540ed4f836/image-png/Screenshot%202026-12-22%20at%207.45.44%E2%80%AFPM.png)

Finally, I finished off with designing a seperate roof to make the design fully enclosed. However, when I was thinking about a design for the roof, I realized that there really wouldn't be a feasible design that wouldn't block some part of the LIDAR sensors scanning view unless I mounted it on the PCB itself. This would however create extra weight on the PCB so I instead opted for 3 posts and figured I could just program the scanner to ignore those 3 specific areas.

![](https://fabricate.hackclub-assets.com/abf23df54a547b38847c58157863306451e730ae208bf70335384d0056cafd9b/image-png/Screenshot%202026-12-22%20at%207.57.12%E2%80%AFPM.png)

## Next Steps:
- Update BOM with the new parts
- Start programming and making the SLAM software

Timelapse: https://lapse.hackclub.com/timelapse/M3wuMjQoadgL

**Total time spent: 3h 30m**

# December 24, 2026: December 24th: Code / BOM Updates
<!-- fabricate:entry 7723 -->

Today is probably my final day of working on this project. I finished a lot of stuff including some finishing touches on the CAD (mostly js cosmetic stuff), finished the entire firmware and tracking system, and updated the BOM I started with at the beginning to get a final cost on everything.

Below are some of the designs I added on my design:
![](https://fabricate.hackclub-assets.com/98a4076b4a4d872fc3fe062bc09289cf1831e66c94e35131f6667677340d2783/image-png/Screenshot%202026-12-24%20at%209.31.19%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/d8755c8681300a7039cc5136ab43f2ad19314fda2feaadc91762fe7d0f15ce80/image-png/Screenshot%202026-12-24%20at%209.31.45%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/a8d3b5093b9b7db2b088038be57cf2c8dde6a5c598667dea7a5d1c04f9894ff6/image-png/Screenshot%202026-12-24%20at%209.31.58%E2%80%AFPM.png)

The BOM was pretty tough to get under $110 but in the end, I decided I should just get most of my components off of Aliexpress even with the month of shipping time. I also decided to order the assembled PCB with only the hard to solder parts and I would just solder the rest of the parts on myself to reduce some of the cost. Here is my finalized BOM:

![](https://fabricate.hackclub-assets.com/297e09ada519ebb551bd36fbcdaebb182ed149252013854caadf13a4881486d0/image-png/Screenshot%202026-12-24%20at%209.34.29%E2%80%AFPM.png)

Finally moving onto the firmware, I used PlatformIO in VSCode because I'm using an ESP32 as my main microcontroller. I mainly split my code into 4 different files which was motor.cpp which controlled motor speed, hall.cpp which detects position and rotations, lidar.cpp which read distances and angles from the LIDAR sensor, and main.cpp which compiles all the differnt data points into a 2D point cloud which is visualized and mapped using viewer.py.

Honestly, during the entire programming process, the most difficult part was figuring out how to calculate the angles of each measurement because my design doesnt really have a gyroscope to rely on and the TF-LUNA module can only track distance. In order to find the angle, I decided to rely on the combination of getting the motor speed, and the hall sensor measurements of rotation. By setting one rotation as reseting back to 0 degrees, and using the motor speed to figure out how long 1 rotation will take, the program converts both of those inputs as an angle and so it can calculate where exactly to place the point in the 2D point cloud. 

![](https://fabricate.hackclub-assets.com/e8ebeed5107d01f364569b7317833dbebeb05dc6f839eb4776178ade6b5c7c28/image-png/Screenshot%202026-12-24%20at%209.46.49%E2%80%AFPM.png)

![](https://fabricate.hackclub-assets.com/93af82da44f171310bf7283699cfc248f91ce45c7ea92704259f0185f0458fd9/image-png/Screenshot%202026-12-24%20at%209.47.44%E2%80%AFPM.png)


## Next Steps:
- Submit everything for design review

Timelapse: https://lapse.hackclub.com/timelapse/Ewj8NdQfYeIS

**Total time spent: 4h**
