---
title: "PaceBot"
github: "https://github.com/maxmocarski/PaceBot"
description: "Pacebot will be an autonomous pacing robot designed for 400m outdoor running tracks to pace runners in workouts and maybe even races. Currently, many pro runners use TrackPacer or Phantom Pacer, which is a light rail around the inner circle of a track with over 12,000 lights that light up at a specific set pace, giving them a perfect pacer at whatever pace they need without any human error. Unfortunately, these systems are shockingly expensive, as there is a lot of material and they are specialized for every track. Not all tracks are made the same; some have longer straights, some have shorter straights, with the light rings being $15,000 to $25,000 depending on track size and brand. Some elite tracks even opt for renting the pace lights for one or two meets a year. My robot allows runners to cheaply get their own running lights improving workouts and races without the need to spend thosands to do so."
created_at: "2026-12-01"
total_time: "28h"
---

# December 1, 2026: Got the base plan down and the parts list together
<!-- fabricate:entry 4348 -->

I planned a pacing robot around a question I’ve had at track practice: could I give runners a moving target to chase for each 400 m repeat?
I picked a small RC rally car as the base and worked out how an ESP32 could steer it by following the edge of a white lane stripe. A row of green lights on the back gives runners something to follow through the curves.
I put together the parts budget and planned how to power the electronics from the car’s battery. My first test will be seeing whether the sensor can stay on the stripe when it crosses the start line.
![](https://fabricate.hackclub-assets.com/694f5ba6cdf5f98f4638230d97b077a668ac31913c3033c68c3dfda6051387d2/image-png/image.png)

**Total time spent: 4h 30m**

# December 2, 2026: Made code, hoped in Freecad
<!-- fabricate:entry 4472 -->

## CAD modeling for all of the mounting brackets:

1. Top plate for the electronics
2. Removable cover
3. Bracket for the line sensor, made sure that it was ajustable so I can calibrate it later.
4. Rear mount for the five green lights to make the car stand out even more.

I used what I could find online and I am pretty sure this would all fit on the stock chassis. If i get the chassis I am not 100% sure if the top plate will fit, but I can cut and sand it down if it bothers the wheels turning radius.

I used open FreeCAD to do the modeling with a simlar interface to blender because that is what I am used to.

The first brackets I made were not ajustable and I had the idea to make them ajustable later in my session. So I dediced to mae them all ajustable to a degree the line senor bracket the most, but I elongated all of the mounting holes so that it would be easier to have things work nd not have to drill any new holes.

I might add water proofing later so that the robot can be used in the rain, so I left space for possible splash gaurds.

![](https://fabricate.hackclub-assets.com/b0f888a7a30afedd02be36bf28c540a7d838e71cc97dc4527114273820cc217c/image-png/image.png)

![](https://fabricate.hackclub-assets.com/03a4510e5a2392cb8d96af0cc1e028472b1ce0284a6ddcf3fed56910b3feea08/image-png/image.png)

![](https://fabricate.hackclub-assets.com/7011d837945ef043363ba9eef9dc93507e273101c2051e589d7a55319b18e6a4/image-png/image.png)

![](https://fabricate.hackclub-assets.com/aa9f55424f6eaa89845a42d7f1d5dca098fe38963abea312d65a9445baf8817c/image-png/image.png)

The next step is to set up the firmware.

**Total time spent: 4h**

# December 3, 2026: 180 degree turn, new simpler idea
<!-- fabricate:entry 4611 -->

## Todays Overview
While I was wrintign the firmware and figuring out the wiring for the robot car, I realized that this is a little overcomplicated. So I took a step back, and follow KISS. I still want to solve this pacing problem, and for cheap, but it would be nice if this was a little simpler. So I changed my idea to what I have now.

## New Idea
Instead of havign a robot car that could slip, needs to have preciser measurements, has to follow a faded line goign very fast, why not recreate the actual thing, but not have as many lights. Sort of like a airplane runway, have lights that are more spread out and brighter rather than many small fragile lights encased in expoxy and being rigid and not flexible.

I decided to pivot the idea and have a whoel bunch of modular lights, with one main controller. You set the time on the conttoller and the lights will blink blue for ahead of pace, green for on pace and yellow for slower and red for at least 5 seconds of/lap. then it will hold red untill the blue light need to flash.

## How it would work
You get the controller, you pair each light and each light changes a different color for where it shoudl be and depending on how many lgihts you have it tells you how far apart to space them (ex. 20 lights every 20m or for 16 lights evrey 25m (400m track))
You have either an app or a phycial main cormotler baord with a small touch screen, a dial and a button. You input either use equal distance and measure out every x meters and put a light or, you put a custom distance between each light, for example if you wanted to focus on the last 100 meters the lights woudl be more dense over there. You put the pace and your rep distance (200m's @ 40secs or 600m's at 1:30's etc.). A math algorthim will then calculate the lights timign and activate each light when its tme for it to start its cycle.
If the main controller cannot reach each light duirng testing, I could add LoRa modules but i think that might be overkill. I plan to use esp32 c-3's as i have experance with them and they are reletivly cheap. For the controler since it could be contacting up to 20 nodes, I will use a bigg beefy-er esp32 Wroom-32U.

Comapred to the Original idea this should cheaper, less parts intensive and I think ahs a better shwo at working as so many variables I can manage more easily, like water, wind, heat etc..

## Checklist for new idea
~~Finalize the Idea~~
2, Get the parts list
3. CAD the enclosure for the lights/esp32-c3 and the controler
4. Write the code (HTML, Java, C++)

## Work Done Today
I attached the finsihed firmware for the PacerCar, I dont know if I will proceed with the pace car or change it to the idea I described above. 
I had some probled remebering to make the code in C++... coded for 20 mins in python, then had to restrt and spend 2 hours relearning and coding in C++. 
![](https://fabricate.hackclub-assets.com/08051f62a924c505f49a8ff10043075d1ed2bfcee4f0700345ce68b4483d29a4/image-png/image.png)

**Total time spent: 4h**

# December 4, 2026: Contintuation of the Pace Robot and Lights
<!-- fabricate:entry 4715 -->

## Todays Overview
Ok so i have decided to go back to the origonal idea for now, I spent some time thinking about it and the pace robot will be cool and it might even be comperable in price to the lights, allthough I am not 100% sure, I will ask me teacher on Monday for some advice and the track coaches for thier 2 cents. For now I will just try and do both at the same time, therefore I will split this journal into 2 sections; Pace Bot and Pace Lights.

### PaceBot
## What was done
For pacebot I finalized the BOM, I knwo what I need for it and I double checked that I have everything. I realzied the LED lights are a little small, but bright lgihts arenet needed when you are following a car. I also finalized the wiring mapping it out using a mermaid diagram. I used AI to check the Voltages and I did a manual check to see if the regulator I put on the BOM was comaptable, which it was, I am highlighting this because it took a long time to find a actaul schematic that explictly said that it woudl make the correct voltage for the ESP32 Wroom (5v).

## Mermaid/Wiring Diagram
![](https://fabricate.hackclub-assets.com/26a527a1415162adc31ae9f9c0aa521f895dbe86491d1402717c75c627d5cfb2/image-png/wiring.png)

### Pace Lights

With the pace lights I have made a BOM, and it is significatly less in price to the PaceBot, if i print everything at school. The list took a while to make, and then I tried to use only one site to cut down on shippign costs, which i have not calcuatled but should be signifcatly less than if i got it from many different vendors. 

started on the CAD models for the individual lights. I at first was thinking to use christmas lights, btu I realsied they would be hard to see in the sun. So i swhcied to LEDs with a diffuser, which I at first I tohugh I would 3-d print a long with the case, however this would just make things excedingly complicated with my schools 3-d printer set up. So I decided to cut pingpong balls in half and use those instead, both cost effective and easier to install.

**Estimated Grand Total:** `$98.90` (No taxes + shipping)

## Light Nodes (16 Units)

| Component (Vendor) | Qty | Price | Total | Notes |
| :--- | :---: | :---: | :---: | :--- |
| [ESP32-C3 Mini](https://electropeak.com) (ElectroPeak) | 16 | $2.25 | $36.00 | Check board pinout and footprint. |
| [WS2812 8-bit RGB LED](https://electropeak.com) (ElectroPeak) | 16 | $0.36 | $5.76 | — |
| [WS2812 7-bit RGB LED](https://electropeak.com) (ElectroPeak) | 16 | $0.62 | $9.92 | — |
| [3×AA battery holder](https://electropeak.com) (ElectroPeak) | 16 | $0.23 | $3.68 | Verify 3-slot variant price. |
| [3×7 cm prototype PCB](https://electropeak.com) (ElectroPeak) | 20 | $0.24 | $4.80 | 20 units to meet pack qty. |
| [MT3608 boost converter](https://electropeak.com) (ElectroPeak) | 20 | $0.33 | $6.60 | Verify idle power for standby. |
| [Ping pong ball diffusers](https://amazon.com) (Amazon) | 1 | $7.69 | $7.69 | Verify pack has ≥16 balls. |
| 3D-printed enclosures (*Owned*) | 16 | $0.00 | $0.00 | Filament not priced. |

---

## Main Controller

| Component (Vendor) | Qty | Price | Total | Notes |
| :--- | :---: | :---: | :---: | :--- |
| [MTS-102 panel toggle](https://electropeak.com) (ElectroPeak) | 10 | $0.14 | $1.40 | 2-position; 10 min. Verify DC rating. |
| [AMS1117-3.3V breakout](https://electropeak.com) (ElectroPeak) | 1 | $0.09 | $0.09 | Needs 4.5–9V input (not 3.7V cell). |
| [3.5" SPI ILI9488 LCD](https://electropeak.com) (ElectroPeak) | 1 | $10.19 | $10.19 | — |
| [KY-040 rotary encoder](https://electropeak.com) (ElectroPeak) | 1 | $0.39 | $0.39 | — |
| [12 mm pushbutton](https://electropeak.com) (ElectroPeak) | 5 | $0.17 | $0.85 | Replaces original 16 mm button. |
| [ESP32 WROOM-32U](https://electropeak.com) (ElectroPeak) | 1 | $4.95 | $4.95 | — |
| [TP4056 charger module](https://electropeak.com) (ElectroPeak) | 1 | $0.20 | $0.20 | With current protection. |
| [U.FL to SMA female cable](https://electropeak.com) (ElectroPeak) | 1 | $0.38 | $0.38 | Standard SMA female (not RP-SMA). |
| [3.7V 2000mAh LiPo](https://ydlbattery.com) (YDL Battery) | 1 | $3.50 | $3.50 | 103450 cell; verify specs/price. |
| [2.4 GHz 5 dBi dipole](https://data-alliance.net) (Data Alliance) | 1 | $2.50 | $2.50 | Standard SMA male (A2D5SRA). |

![](https://fabricate.hackclub-assets.com/88cee2997e5286017342b5167aac79f05869d470f471b34cda31877518bb2cef/image-png/Screenshot%202026-12-05%20001247.png)
![](https://fabricate.hackclub-assets.com/ed2411603c350e881dd6642cfa5674d098ae226d220fec9bab256648d03bf2f3/image-png/Screenshot%202026-12-05%20001252.png)

**Total time spent: 5h**

# December 5, 2026: Pacebot troubles, Pace lights BOM checking
<!-- fabricate:entry 4837 -->

## Todays overview

Dove deep and was in VS code for a while, I was tring to make the interface for the pacebot, where the user can input thier desired pace and distance. I was trying to figure out if I could write the code for automatic pacing yet, and I realzied that I have no idea how to track the speed of the car. Simialrly I was doing the same coding with the pace lights and just fixing up the CAD designs.

## Speed tracking 

I thought about what to use long and hard, and there are two things that I can do, either use a GPS module, or more interestingly a hall effect sensor, with a mangent in one of the tires. I knwo that i can use a optical sensor but becasue the track is a loop at somepoint the Sun will get in the way and cause problems with the optical sensor I am going to go over the pros and the cons of both.

## GPS
Pros: 
Its easy to install, 
Tracks are always open with no trees obstructing so it always has a clear line,
Wheel slip does not happen.

Cons:
For the cheaper GPS modules at 10hz it only updates every 100 miliseconds so it wont have as accurate of a speed measurement
Needs to now incorporate an antenna.
More expensive ~30-40$

## Hall Effect Sensor

Pros: 
Cheaper, only 2-3$ total
Much faster feedback, evey tire spin is a metric, meaning a 80sec 400m with a 50mm tire, which is 31.8 rotations a second, ~3x faster than the GPS.
Works in day or night

Cons:
Need to be precise with mounting, using a feeler gauge to make sure that there is a goldilocks amount of space in my case .50mm.
Same with Calibration, I need to know exactly how far one wheel and recheck if I ever decide to change the tires. because as the tires get worn down, the travel distance per one rotation changes ever so slightly but at 34 checks a second this adds up.
Tire slipage, if the tire spins or slips when it is wet, the sensor reads that as the car is going faster than it actually is.

I will come to a consensus on this tommorow most likely.



Other than that debacle, I realised what ever I add I will also now have to integrate into the wiring and the CAD model, which while I wont be adding much, maybe a hole in the case, I will be adding something and I just want to keep that in mind.

## New Learning
Trying to take my physical schematics and put them online using software. I am currently trying to use easy EDA to do it but I still find using pen and paper is easiest. Although its similar, I feel like its hard looking for the exact parts you want, where as on pen and paper you can just draw exactly the schematic you have infront of you. Although the lack of smudge marks is quite nice.
Here is what I have so far for the pace light.
![](https://fabricate.hackclub-assets.com/c860cfbeb0b184f28d15e86073dcc17e43c343b11da7e50775c56a51565ce9fe/image-png/image.png)

## BOM
I finaly revised it and made sure each part is compatable. I will be buying more stuff on the electro peak website to hit the free shipping limit, I did disclose what but I will be paying for that myself. 
https://docs.google.com/spreadsheets/d/1WQIULzz7Z7hXfTzwygvs7v3rbXC2CraAGPWdcOEiyvQ/edit?usp=sharing 

![](https://fabricate.hackclub-assets.com/37a1b2b6515d08aca191a1f5fb8f8d8376d76a2f36475763fb6163636ed65fc5/image-png/image.png)

**Total time spent: 4h**

# December 6, 2026: Schematics,Schematics,Schematics
<!-- fabricate:entry 5007 -->

## Todays overview
Short on time today, unfortunately I couldn't get a lot done. However what I did do was finish the schematics for the pace lights. 

## Pacebot 

After a long and hard though I decicded to go with the Halle Effect sensor to monitor the speed of the car. Its cheaper, slippage can happen, but it is pretty unlikely as I am not ripping the car to spin its tires off the line, it will get up to speed in a efficent manner. To mitigate improper readign even more and a possible wheel inbalance that my brother brought up, I will be ading 4 magents to one wheel so that there is more data per rotation and the car can detect its speed more frequently. So I added the nessecary materials here:
https://docs.google.com/spreadsheets/d/1_GIZoX3ZbRk-uZIJ3zdek55WloswfTGbniKmXISMEYM/edit?gid=0#gid=0

I will have to recheck the componets compatability, revise the BOM, then finally I will make a new schematic for the Pacecar I will do all three tommorow.


##  Pacelights

I decided to just go and hand draw them, its easier for me beacuse I know what parts I have and how they work (mostly) and I can get their exact specs from the spec sheets provided online. This also allows me to see if everythign is comptable, for instance, I saw that my screen for the controler was not 5v input but a 3.3v input, so i changes the wiring for it to get its power from ther 3v3 on the esp, not from the 5v Mt3608 boost converter.

![](https://fabricate.hackclub-assets.com/d95e677b5a1cfe2fddd2ff4d227f9963c51bbf3662eb20537f162906285f349c/image-jpeg/IMG_4647.jpg)
![](https://fabricate.hackclub-assets.com/3972d49eee1ead5eab1344d188d1e513f99bbb5b3653b2fd2485b006495f7542/image-jpeg/IMG_4646.jpg)

**Total time spent: 3h**

# December 7, 2026: BOM Pacebot
<!-- fabricate:entry 5157 -->

## Todays Overview:
Re-did the BOM for pace bot, I learned that ordering from one place decreases the cost of shipping and so I re did the BOM so it would lower the cost of shipping, I then added the Hall effect to the BOM which I did yesterday. Took a while to find the right parts again unfortunately some substitutions has to be made.
https://docs.google.com/spreadsheets/d/1_GIZoX3ZbRk-uZIJ3zdek55WloswfTGbniKmXISMEYM/edit?usp=sharing
I continues with the schematic drawign but i got cut short, this sechmatic is the PacerRobot so far.
![](https://fabricate.hackclub-assets.com/427affbc11d8394b81452ccbd7de18250225c6e9038955272bb19581de8e4eb9/image-jpeg/Untitled%20design.jpg)

**Total time spent: 1h 30m**

# December 8, 2026: Furfulling goals
<!-- fabricate:entry 5519 -->

## Todays overview
Today I jsut finished up the Pacebot schematic.

## The process 
Had to make multiple schematics again. As always I made my first one sloppy, not worring abotu line straightness or very good organization, the goal is to connect everything so that it would work. Although once I started to try to refine it with my second draft, the ESP was in an odd place, and i had to restart, and on the third draft the same thing happend, with me getting around a third though and again having to restart. On the fianl draft (Image 3) I got the ESP orentaion and position correct and was able to hook up all of the wires in a somewhat organized way, there is still some jumbo, but nothing that is unreadable or indecipherable.

## Goals
CAD CAD CAD!!!
Fix the Cad model for pacecar add hall effect sensor, plus add the RC car into the workspace to hone in where everything goes and especially where to place the magents and hall effect sensor. Also add a light bar to house the LEDS, instead of using a permanent glue, incase I want to move them around/take them out later.
Fix/redo CAD model for pacelights (adding new stuff)- better light cup, more stable and pritable base, better walls, fix the problem that the case might open up by accident due to it getting knocked over.

![](https://fabricate.hackclub-assets.com/de892476af60486c1b9e9eef15aba3824af146e472aaf4f3aeeb61e3eac0b278/image-jpeg/Untitled%20design%20%283%29.jpg)
![](https://fabricate.hackclub-assets.com/1056015234a91199e558ddbaadc8d0f428a2a1e752b117e239ffb5073d33d7c2/image-jpeg/Untitled%20design%20%282%29.jpg)
![](https://fabricate.hackclub-assets.com/31cb61770d6cc30680af594c62fe2555b1697384646b03bca6b8366750646732/image-jpeg/Untitled%20design%20%281%29.jpg)

**Total time spent: 2h**
