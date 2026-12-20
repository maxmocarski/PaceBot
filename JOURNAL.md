---
title: "PaceBot"
github: "https://github.com/maxmocarski/PaceBot"
description: "Pacebot will be an autonomous pacing robot designed for 400m outdoor running tracks to pace runners in workouts and maybe even races. Currently, many pro runners use TrackPacer or Phantom Pacer, which is a light rail around the inner circle of a track with over 12,000 lights that light up at a specific set pace, giving them a perfect pacer at whatever pace they need without any human error. Unfortunately, these systems are shockingly expensive, as there is a lot of material and they are specialized for every track. Not all tracks are made the same; some have longer straights, some have shorter straights, with the light rings being $15,000 to $25,000 depending on track size and brand. Some elite tracks even opt for renting the pace lights for one or two meets a year. My robot allows runners to cheaply get their own running lights improving workouts and races without the need to spend thosands to do so."
created_at: "2026-12-01"
total_time: "59h 30m"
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

# December 9, 2026: CAD CAD CAD!!!
<!-- fabricate:entry 5701 -->

## Todays Overview.
Today, I was back in FreeCad.
I went back to fix a couple of things for the pace car. I reworked the lights, having a light bar to hold up the lights, I found an online model of the chassis I have on my BOM so I put it in. I also made a body to complete the car and to also put the light bar somewhere.
I added the hall effect monitor, near the tire in the electronic plate section.

I basically redrew the wheelbase and the rear and front axel, added a better sized battery pack area and I know where the motor will go. However, I also did not really touch the other suff I made last time, like the case and its mapped out electronics, not much changed in that.

![](https://fabricate.hackclub-assets.com/30b5225b8a7c6916937279d5f458f50ceb8ec90d3d1410ffb6d07d45cba1974c/image-png/Screenshot%202026-12-09%20230913.png)
![](https://fabricate.hackclub-assets.com/c2a4727bd4acc544035c8c2dddc580a3526e3fb7eab6ac28f7efab6a6be4facb/image-png/Screenshot%202026-12-09%20230855.png)
![](https://fabricate.hackclub-assets.com/3ef3c2a518239bfa68708a64597b5a59a54b748ac394518c52a4827f02f9d7f0/image-png/Screenshot%202026-12-09%20230832.png)

**Total time spent: 2h**

# December 10, 2026: GitHub+Fabricate update
<!-- fabricate:entry 5860 -->

## Todays overview
Went back and realised the stuff I have been doing has onyl been in my journals, So today I am putting everythign in git hub.

## What was done?
BOM- updated, added the hall effect stuff and streamlined the supplier across all parts to cut down on costs further.
CAD models- updated, added new files sepceifcally the car with the actual chassis size, wheels and cover, and removed old out-dated ones specifcally the step.
Refined the back light holder a little more and added the hall effect bracket. Tried to use sizes that would work in real life, although they might be a little bit off. I wone print the magent mount, but I am using it to be able to see where the magents would be placed.
Firmware- Left it the same, will fine tune once I actaully get the stuff but the skeleton and muscles are there.
ReadMe- updated, add a decription of the CAD files.


## Tommorows plan?
Update the firmware to add a RPM/ditance coutner and calibration. Forgot to do this entirely today and I am running low on time so I will do this.

![](https://fabricate.hackclub-assets.com/00aec60dbfbfbb5ffc5cd1b45a02c80e5ef401b45736507d3589e821f2939dce/image-png/Screenshot%202026-12-10%20193355.png)
![](https://fabricate.hackclub-assets.com/660f187aa319494537f3cb50a1dbf8281f6d76fecefadffad9042daeb26a96c7/image-png/Screenshot%202026-12-10%20193429.png)
![](https://fabricate.hackclub-assets.com/e435135fdfc1757972dbc4db98ea2fccb8e67746588a896bcccc79c3848ca56f/image-png/Screenshot%202026-12-10%20193519.png)
![](https://fabricate.hackclub-assets.com/d0618ea9e6222724cef9f0d8d20c47075567ac2192b5c3a4711f51aa68c88de3/image-png/Screenshot%202026-12-10%20193558.png)
![](https://fabricate.hackclub-assets.com/76490ec1bc4ce8b5b92da59896af5f2ec568190f90b6a545c4a7fbd1fed5ec51/image-png/Screenshot%202026-12-10%20193613.png)

**Total time spent: 2h 30m**

# December 11, 2026: Hall Effect coding
<!-- fabricate:entry 5975 -->

##Dove deep into Hall effect stuff.
##its not as easy as it sounds.
I though that I would be able to just code the firmware and make a simple calulation for the wheel size and the hall effect reading the magents, but at such a high RPM it makes things difficult to envision.
So I just made a struct that tracks the wheel with a variable that will be put into the main INO. I will be going into depth on this specific code because, one it took forever to figure out. It took a lot of thinking about how to do this in way that would make sense but not go around in circles for hours (no pun intended.). 

Basically first it has a calibration that counts the amount of pulses after a 10 meter roll that the user will do, this is to get the circumfrence of the tires right, beause even just a small size change adds up over 400m, just 1 CENTImeter off (circumfrense of 13cm thinking it 14cm) and you have added an additional 28.57meters PER LAP over a mile this can add up to 114.29 meters. a whole staightaway. 

In the pacer.ino I set it up so that you send b (begin) to start the calibration then you roll the car a measured 10m, then you send c (calculate) to calculate the circumfrence from the amound of hall effect triggers when off. You can send r to reset the trip distance or to cancel the calibration and v to see live telemtry which will help with troubleshooting. 

Also I went back now and redid the firmware to add in the Wheel_calcs.h document so that the pacer.ino and Wheel_calc work together but have the calulatons seperate incase I missed something. Also I added more serial monitor commands and I made a sheet to keep track of them all.
- d20: sets calibation distance to 20m
- d100: sets calibration distance to 100m (might be eaiser as the 100m marks are already traced on the track)
- U: Tire wear compensation, taske the differece of 2 calibations to get the msot accurate reading.
- M: Hall effect sensor failure monitoring
Condition | Response
No initial pulse within 1 second = Warning (never fired up.)
No subsequent pulse for 100 ms = Warning (Like a misfire)
No pulse for 500 ms = Return speed=0
Normal pulses received = Keep monitoring (running smooth)
Enter m again = Turn on/off monitoring and clear codes.
- B: begin calibration
- C: caluclate calibration
- R: reset trip or cancel calibration
- V: turn on/off live data

In the pacer.ino I also integreated a persistant storage of calibration so the car is always somewhat calibrated, if you just changes batteries or came back out later. I also added speed smoothing, so that if the magents are off, the data will average out instead of giving spikey readings. I know it sounds like I am downplaying this part and it was hard, but this entire day was a lot of coding and a lot of referancing W3 and youtube with syntax help from VScode copilot. 

## TODO
Update the readme
maybe an online simualtion somehow?

![](https://fabricate.hackclub-assets.com/12fb8e99f4d70ea08d4008ffdfef2bdd88f9456e7bf77940495589ef2e1cc624/image-png/Screenshot%202026-12-11%20220359.png)
![](https://fabricate.hackclub-assets.com/d432b544e2085feb2cb3bc874b41d551c936f0ad3e9f420e361307240174b510/image-png/Screenshot%202026-12-11%20220434.png)
![](https://fabricate.hackclub-assets.com/049608e76f8af445a21333e67ab240104c569b09295b8c2dce924499383fadb9/image-png/Screenshot%202026-12-11%20220441.png)

**Total time spent: 4h**

# December 12, 2026: grind.
<!-- fabricate:entry 6091 -->

Sat down on this chilly Saturday morning and decided to code all day; lots of learning, lots of failure.

## Constant speed dilemma

Initially, I thought I could have the ESP control the throttle: if it calculated the car was going too fast, it would decrease the throttle, and if it were going too slow, it would increase the throttle. However, I think this would give the car an uneven speed or cause it to constantly slow down and then speed up, which is unfortunately not good for a pacer. This was brought up to me yesterday by my teacher, and he used the analogy, “Imagine you are trying to maintain 55 mph on the highway by either only flooring the gas pedal or not touching it at all.” That is what I want to avoid, and I want to give the computer its own digital foot that can control the speed better.

## PID Controller

I implemented a PID controller, which is how a robot arm prevents itself from jerking around or lagging. I learned a ton from this video (https://www.youtube.com/watch?v=UR0hOmjaHp0&t=192s), which I think explained what a PID controller is very well, saying what it is, why it uses what it does, and why its simplicity makes sense. Here is how I would explain it: PID stands for Proportional, Integral, and Derivative. For non-math nerds, this means the computer is looking at the present (proportional), past (integral), and future (derivative).

## PID in more depth

1. Proportional—how far off is the car? For instance, if the car's target speed is 5 m/s and it is going 3 m/s, it needs a much larger throttle adjustment than if it were already going 4.9 m/s with the same target speed.
2. Integral—how far off have I been? For instance, if there is a headwind and the car is going 4.9 m/s instead of 5 m/s due to the wind pushing on the car. Although it may seem insignificant, like we saw yesterday, even a 0.1 m/s difference over the course of 80 seconds can create an 8-meter gap.
3. Derivative—how quickly am I approaching my desired speed? (Or in calculus, the slope of the slope.) If the car is going 4.9 m/s but is still accelerating quickly, it might make sense to ease off the throttle before reaching 5 m/s to prevent an overshoot.

Using the analogy my teacher gave me, the proportional part is looking at your speedometer, the integral part is seeing that you have been going under the speed limit for the past 20 seconds, and the derivative part is realizing that at the rate you are accelerating, you will be in speeding-ticket territory soon.

## Real-Life Problems

The car cannot start at 5 m/s; it must always start at zero at some point. If the car takes 3 seconds to accelerate to 5 m/s, it will have traveled approximately 7.5 meters in those first 3 seconds instead of the 15 meters it would have traveled if it were already moving at full speed (5 m/s). That puts the car 7.5 meters behind where it should be from the get-go.

To add this to the code, I made a new file called Workout.h, which handles the user's desired distance, time, acceleration, deceleration, and pacing corrections. For example, for an 80-second 400m, the car will aim for a cruising speed of 5.096 m/s to make up for the initial acceleration. I also made it so that the car compares where it currently is to where it should be based on elapsed time, so if the car does get slowed down somewhere during the workout—like due to a wind gust—it can make up for the lost distance gradually.

## Safety and Failsafes

If the Hall effect sensor stopped working, then the car might think that it has to go faster and push the pedal to the metal, making the car go full throttle, which would not be great for anyone else trying to use the track. So I put in some failsafes so that if anything does go wrong, the car will stop itself before anything bad can happen.

## New failsafes

* No initial Hall effect reading within 1 second = Cut throttle.
* No subsequent reading within 100 milliseconds while moving = Cut throttle.
* During startup, before getting a valid speed reading = Limit throttle to 15%.
* Emergency stop activated = Immediately cut throttle.
* Invalid workout parameters = Prevent the workout from starting.
* Desired distance reached = Gradually decrease throttle.
* Limits on how quickly the throttle can increase and decrease during normal operation to prevent jerking and wheel spinning.

All of these failsafes are currently implemented in the control algorithm and tested virtually. I am leaving the actual throttle connected to the stock radio until I can physically test everything.

## Failsafe Failures

Ironically, one of the biggest problems I had today came from something I made as a failsafe yesterday.
During testing in a virtual test simulator Gemini built for me, so I could actually see how the car will work in real life the 65 and 80 second 400m simulations worked perfectly fine, but the 100-second simulation failed almost immediately. You would think going slower would be easier since there is less of a sharp change.

Turns out that because the car was accelerating slower, the time between magnets passed the 100ms sensor limit I set yesterday. The car was shutting itself down for accelerating too slowly, so I increased that allowance to 200ms during startup and had the 100ms threshold kick in only once the car was up to speed.

## Firmware changes:

Added 2 new files:

1. SpeedController.h
2. Workout.h

Added 2 new serial monitor commands:

1. y - start a preview of the automatic throttle calculations for an 80-second 400m
2. x - exit the preview and center steering.

## Overview

Overall, I think today was very productive. I originally just wanted to get the automatic throttle calculations working and ended up finding problems with yesterday’s firmware, fixing them, creating new problems, and then fixing those as well. I am particularly happy with the simulator because I can actually visualize what changing a couple of numbers in the code does to the entire car without having to wait for the parts to arrive.

## Simulator and PID tuning
My first simulation of an 80-second 400m was almost perfect, until I looked at the graph. Although the car finished on time, it exceeded its desired cruising speed by approximately 15% during acceleration. I don't think my teammates would appreciate having to sprint the beginning of every repeat just to keep up with the car.

After adjusting the acceleration curve, implementing feedforward and experimenting with different PID coefficients, I managed to get the maximum overshoot in the changing wind simulations down to 4.78%, just under my goal of 5%.

My final simulated PID coefficients were:
- Kp = 1.5
- Ki = 0.26
- Kd = 0.12
I ran 28 automated tests simulating different conditions, including battery depletion, wind resistance, tire slippage and sensor failures. All 28 eventually produced their expected outcomes.

Obviously, I will have to revisit these numbers once I actually have the car because I know there are definitely more variables that I am not accounting for.

One other interesting thing I found was that during the 80-second tire slippage simulation, the car thought it had completed the entire 400m, but even after coming to a complete stop, it had only traveled 397.44 meters. Unfortunately, the Hall effect sensor has no way of knowing whether the wheel is actually propelling the car forward or just spinning. Something I will have to look into further.

## TODO

* Update GitHub and README.
* Develop the offline control interface.
* Add custom workouts, repetitions, and recovery periods.
* Figure out how to better account for wheel slippage.
* Eventually, physically test and recalibrate the PID coefficients.

Attahced image key:
1.Normal 400 with a 80 secodn target simulation
2.Simulation with wind- showing PID compensation
3.Hall effect sensor failure- showing failsafe "in action"

![](https://fabricate.hackclub-assets.com/3d9cba646bf56fb5673d58336f5699ea508bba982b3fccc9ceb69c14cce76774/image-png/PaceBot-normal.png)
![](https://fabricate.hackclub-assets.com/cf4eb8a9495c21db034500f0762a4a0e66141657c99e6858750868b1ddd97c1b/image-png/PaceBot-wind.png)
![](https://fabricate.hackclub-assets.com/2e4f2d4bb776935af4de224e0c3bf9acccd042ad009d6b2d7d62e2aefbde6a86/image-png/PaceBot-loss.png)

**Total time spent: 7h**

# December 13, 2026: Updating, Data and Calibrating + grind
<!-- fabricate:entry 6224 -->

## Today's Overview

Today I updated the firmware for the robot. Not as much as yesterday, just some tweaking and more polishing. I made a PI speed controller where you can adjust the target pace. I made sure to protect against excessive throttle corrections and added live speed correction data so you can actually see what the ESP would be telling the car to do at any given moment. I also started working on the offline web interface, which is something I have been putting off for a while.

## Throttle Calibration

Like everything, stuff has to be calibrated so that digital devices can understand the world and all the random variables around them. I knew I had to do this when I realized that I somehow had to tell the car to give enough throttle to go 5 m/s without it knowing how much throttle 5 m/s actually requires. Because the car isn't rolling yet, it can't use the Hall effect sensor to determine its speed from the get-go.

I could get a theoretical estimate, but that would take a lot of trial and error and would have to be adjusted whenever I made basically any changes to the car, especially considering that it is going to be used outside, where weather, temperature, motor wear, tire wear, battery depletion, and a multitude of other things are acting upon it.

So I made a throttle calibration system that can store up to 10 different throttle and speed combinations. I didn't want to do too many because it would just make the calibration process unnecessarily tedious. But basically, the idea is that I will drive the car manually using the RC remote control at a constant-ish speed and use the Hall effect sensor to determine how fast the car is actually traveling while at the same time recording the throttle signal.

I know thats a little hard to follow so here is an example, let's say that a throttle signal of 1620 microseconds gives me a speed of 4 m/s and a throttle signal of 1690 microseconds gives me a speed of 5.5 m/s (these numbers are completely made up).

If I wanted the car to travel at 4.75 m/s, the ESP could use linear interpolation, (basically finding the slope from one point to the next and plugging in the signal for x) to determine that it would need to send a throttle signal of approximately 1655 microseconds. From there, the PI controller can make the smaller corrections necessary to maintain the desired speed.

Thankfully you dont have to do this every single time, because of the persistent memory I added two or three days ago. Olny having to recalibrate it when there are significant changes to the car or if I notice that the original calibration is becoming inaccurate.

## Offline Web Interface

This project will not have access to Wi-Fi at my track, and therefore I can't use an already existing Wi-Fi network to connect the car to my phone, becasue there is none.

Originally, I was planning on having a secondary ESP32 or NodeMCU sitting somewhere on the side of the track acting as a wireless controller. However, after thinking about it some more, I realized that I could potentially eliminate an entire microcontroller from the project by having the ESP32-WROOM on the car host the website itself.

This also eliminates the need for another power supply, enclosure, and additional wiring, which is always nice considering that every time I work on this project, I somehow manage to find another component that I need to add to my BOM.

When the car turns on the ESP32-WROOM will broadcast a Wi-Fi network called "PaceBot" or "Pacewifibot" or something. I will connect to that network and type 192.168.4.1 into my browser's search bar, and from there I will configure the pace I want to run.

I tried to keep this website as simple as possible because I don't want to be scrolling through 25 different menus to set up a 400m rep, especially when I am already dying from the previous one.

I currently have two tabs on the website.

**1st Tab — Pace**

- Custom target times for a 400m.
- Automatic conversion to m/s and mph.
- Live speed and distance readings.
- Receiver and throttle signal readings.
- Line sensor and wheel calibration status.
- Stop button.

**2nd Tab — Calibration**

- Record the neutral throttle position.
- Record steady throttle and speed combinations.
- View previously recorded calibration points.
- Clear existing calibration data.

I used ChatGPT to help me develop the HTML, CSS, and JavaScript for the offline web interface, as well as create a demonstration version using simulated data so I could actually see how everything would look and function without having any of the physical components yet.

My only concern with this approach is whether the ESP32 will be able to maintain a connection with my phone when it is on the complete opposite side of the track. Unfortunately, this is something I will have to wait to physically test. Worst-case scenario, I can always revisit the secondary microcontroller idea, which i have a nodemcu which coudl work.

## Minimizing Pace Fluctuations

I revisited yesterday's acceleration problem and experimented with another way of making the robot more accurate.

Initially, I made it so that the ESP would constantly compare how far the car had traveled to how far it should have traveled based on the elapsed time.

For instance, if I were running an 80-second 400m, after 20 seconds the car should have traveled 100 meters. If it had only traveled 98 meters, the ESP would calculate that it was 2 meters behind schedule and temporarily increase its desired speed to make up for the lost distance.

I originally limited these corrections to 4% above or below the desired speed, which I thought was pretty reasonable until I actually converted it into running pace.

An 80-second 400m is equivalent to 5 m/s. Increasing that speed by just 4% would bring it up to 5.2 m/s, which is equivalent to running a 76.92-second 400m. Decreasing it by 4% would bring it down to 4.8 m/s, which is equivalent to running an 83.33-second 400m. That is over a 6-second difference between the two extremes, which is a pretty significant difference when you are running 400m repeats.

As a runner myself, I would much rather have the car finish a 400m in 80.5 seconds at a consistent pace than have it finish in exactly 80 seconds while constantly speeding up and slowing down throughout the rep. So I decided that I would allow myself a margin of error of ±0.5 seconds per 400m in exchange for more consistent pacing.

## Fixing the Problem I Just Created

I removed the continuous distance-based corrections and instead made it so that the ESP calculates a fixed cruising speed for the workout, accounting for the time it expects to lose during acceleration.

Once the car reaches its cruising speed, the PI controller's main job is to maintain that speed.

For example, if a gust of wind slows the car down, the controller will increase the throttle to return to its original cruising speed. Once it reaches that speed, it will continue cruising instead of intentionally going faster to make up for every centimeter it lost during the wind gust.

I also experimented with different PI coefficients to make the controller respond more effectively to disturbances.

Something else I changed today was removing the derivative component from yesterday's PID controller for this version of the speed controller. Since I am calculating speed using the time between magnets passing the Hall effect sensor, even small inconsistencies in the placement of the magnets could introduce noise into the speed calculations. Taking the derivative of an already noisy measurement could amplify those inconsistencies and cause unnecessary throttle corrections, which is exactly what I am trying to avoid.

## More Simulations

Similar to yesterday, I used AI to help me develop a virtual testing environment. This time, I used ChatGPT to help me build an interactive simulator that allowed me to compare the two different control algorithms side by side, visualize speed fluctuations, and simulate different environmental conditions without needing the physical car.

With ChatGPT's help, I ran another 198 simulations, comparing the two approaches across 11 different target lap times and nine different testing conditions.

The nine testing conditions were:

- Normal conditions.
- Headwind.
- Battery depletion.
- Incorrect wheel circumference (+1%).
- Hall effect sensor failure.
- Loss of connection to the web interface.
- Loss of radio signal.
- Loss of the track line.
- Releasing the throttle trigger.

For an 80-second 400m, the updated controller finished in 80.02 seconds under normal conditions, 80.02 seconds with a simulated headwind, and 80.04 seconds with simulated battery depletion.

Although the finishing times of both controllers were pretty similar, the interesting part is what happened throughout the actual workout.

During the headwind simulation, the original controller ran the following 100m splits:

- 0–100m: 20.11 seconds.
- 100–200m: 20.11 seconds.
- 200–300m: 19.57 seconds.
- 300–400m: 20.15 seconds.

The updated controller ran the following splits under the same simulated conditions:

- 0–100m: 20.54 seconds.
- 100–200m: 19.84 seconds.
- 200–300m: 19.80 seconds.
- 300–400m: 19.83 seconds.

The first 100m is obviously going to be slower because the car has to accelerate from a complete stop. However, look at the remaining three splits. There is only a 0.04-second difference between the fastest and slowest 100m with the updated controller.

Across the 33 simulated pacing conditions, I managed to reduce average speed fluctuations after the initial acceleration period by approximately 80%, while keeping every finishing time within my desired 0.5-second margin of error. The largest error was 0.46 seconds.

Taking this in with a grain of salt btw, becasue I know that there are prorobly many variables I am not accountng for.

## Firmware Changes

Added five new header files:

1. Hardware.h - Hardware configuration and throttle output limits.
2. Throttle.h - Throttle calibration, PI control, and pacing calculations.
3. Drive.h - Receiver readings and integration with the existing firmware.
4. TrackWeb.h - Offline web server and communication with the ESP32.
5. Page.h - HTML, CSS, and JavaScript for the website.

I also updated the existing Pacer.ino file to integrate the new functionality and added automated tests for the throttle controller.

Leaving the automatic throttle output disabled until I can physically verify the ESC, receiver, and all of the failsafes.

## TODO

- Develop a simulator for the line-following algorithm.
- Simulate the straights and curves of a standard 400m track.
- Add custom distances, repetitions, and recovery periods to the website.
- ***need to do*****Update GitHub and README.
- Eventually test the Wi-Fi range and recalibrate the PI controller.

## Overview

Overall, today was considerably shorter than yesterday, but I still managed to get a decent amount done. I am particularly happy with the improvements in pace consistency because that is arguably the most important aspect of this entire project.

I also find it somewhat funny that I spent a considerable amount of time yesterday trying to get the robot to finish as close to its desired time as mathematically possible, only to spend today intentionally giving it permission to be less accurate.

## Attached Image Key

1. Offline web interface - Pace tab.
2. Offline web interface - Calibration tab.
3. Normal 400m simulation with an 80-second target.
4. Headwind simulation comparing the original and updated controllers.
5. Incorrect wheel circumference simulation showing the difference between calculated and actual distance.
I want to say that the interface and the simaltion where made with the help of AI

![](https://fabricate.hackclub-assets.com/1c82eeaf3499776b26ec486b941837c9a26492e2808c3a39bdbb7c82dc7dcf54/image-png/PaceBot-04-headwind.png)
![](https://fabricate.hackclub-assets.com/4d7b3d63ebc627d31c03c99336105eb7500eb7b02e8db640326286356745f1bf/image-png/PaceBot-05-wheel.png)
![](https://fabricate.hackclub-assets.com/4e6d34406a5d00de52111521ef603f08f2359d5b702045d621fd4dedb688db70/image-png/PaceBot-02-calibration.png)
![](https://fabricate.hackclub-assets.com/941d847b81d615463b963265b66e7f6258ad6542aa06968e2be0eb12e265f175/image-png/PaceBot-03-normal.png)
![](https://fabricate.hackclub-assets.com/6e28d793d61771d011f8523732434a91c5c732d597e77b6d2cf2319629058154/image-png/PaceBot-01-pace.png)

**Total time spent: 7h**

# December 14, 2026: getting up to date
<!-- fabricate:entry 6340 -->

## Todays Overview:
Today, like I have been saying for the past two days, I should update the gituhb, so I will. Updated the readme, and worked on some other problems that I had realised when explain the code to my comp eng teacher. 
Also I want to make it easier to test the firmware when I make changes to it, another point my teacher pointed out, because when you fix one thing you sometimes break another.

## Coding problems I fixed today (in class)
Before, the ESP32 would get the desired lap time from the website and convert it into an integer using the .toInt(). This works well, if You enter an easy numbr like 80, or 40 or 65, but if I wanted to have a 80.5 or 80.75 second lap it owul just droip the decimal and over the course of a mile I could lose 2-3 seconds. 
For me to spend all of that time optimizing the cars speed calculations and distubance reaction just to be 3 seconds off a tempo workout mile would be frankly stupid. To Fix this what I did was I made another header file, I knwo there is a lot now but it makes my life eaiser. Its called Lap.h, what is basically does is it checks if the users 400m pace in seconds and sees if it fall between 53 and 223 (the maximm(17mph) and minimum (4mph) the car will pace). Now instead of just taking the number or what ever the input could be, it rejects anythign that is not in tht range and is not a number so you cant make your pace "qowiehffdv".

Added a "heartbeat" system that makes my phone ping the esp every 140ms and if the esp detects no activity after 600ms then it will jsut stop to not create a runaway car situation.

Added a prepare.py script, that preparetes the firmware for arduino IDE, so that I can easily slide my firmware into the esp. It also generates an HTML file so I can actually view the controller withour havign to go back and forth loading it up everytime I want to see it.

Added a .gitignore to stop the html files from clittering the repo. so now I jsut run python tools/prepare.py, when I make changes to the controler dash.

## Github Update rundown
When I redid my step assembiles I forgot to change the inlien citations in the read me to the new step, so I fixed all the CAD inline citations that were bad.

Also added another readme for the firmware so have all of the calibation stuff in ope palce the GPIO stuff in one place and the sercioal montor commands in one place.

basically Added five new files:
- Lap.h – Validates the desired lap time.
- pacing.cpp – Automated firmware and regression tests.
- prepare.py – Automatically prepares the Arduino sketch and generates the demonstration website.
- Firmware/README.md – Firmware documentation and setup instructions.
- .gitignore – Prevents automatically generated files from being uploaded to GitHub.
and also updated the readme.md nd TrackWeb.h and addded the new firmware readme.md

##TODO
- Add custom workout distances, repetitions and recovery periods.
- Somehow simulate the straights and curves of a standard 400m track.


![](https://fabricate.hackclub-assets.com/0b56ed8903c3c881d8cd57d499029205469518d7f6a247a37adbd71b86bf00c7/image-png/image.png)

**Total time spent: 2h**

# December 17, 2026: KiCad Learning
<!-- fabricate:entry 6727 -->

## Overview
Welp, to take a break from all of the coding I have been doing latly, I am going to be trying to make a PCB in KiCAD, using my already existing schematics. Decided that I would try to just take a whole bunch of picture today. 
But basically I learned how to use basic KiCAD pcb building. It was pretty fun, learned a lot abotu PCB making though this. I used this video for referance on how to actaully make a board https://www.youtube.com/watch?v=3FGNw28xBr0. 

This is for the pacelights by the way, as I wanted to just familarize myself today with soemthing easy, then I will make the PCB for the car, tommorow, or at least I will start.
## New Learning 
I made sure to make a zone for the esp32 so that its signal would have as little interferance as possible.
Also, I just realized how big the capacitor I have is on this board, its pretty funny to look at on the viewer and on the schematic. 
Doing the hand drawn sketch helped out a lot though, I was able to just put the pins i needed. wire them up, I made a module for the voltage conversion and that was pretty cool to see how I split up the voltages. I really can't wait for starting on the RC car tommorow.

![](https://fabricate.hackclub-assets.com/fc010a75e784a7edeb83744e941be6f5f3979923fe00a0c640dde3ac0193b2ec/image-png/Screenshot%202026-12-17%20205012.png)
![](https://fabricate.hackclub-assets.com/64082ff533ecc41a231daf0128d520c684aac3dbb78f4c609c6b708f597b9f65/image-png/Screenshot%202026-12-17%20213122.png)
![](https://fabricate.hackclub-assets.com/c4b344a98f349c783342b64e7c3b91e64fc5dc92a617311aa530e291c8b7a91b/image-png/Screenshot%202026-12-17%20220215.png)
![](https://fabricate.hackclub-assets.com/c396a3cc910999374c8dc776168e548a1249fdfee94c6cf4b5cc9ace3e9222cc/image-png/Screenshot%202026-12-17%20220919.png)
![](https://fabricate.hackclub-assets.com/f0f484a5d2268a641305f8667a901660a2462569fa11ffd3aea13abc2badc420/image-png/Screenshot%202026-12-17%20225054.png)
![](https://fabricate.hackclub-assets.com/afaf4ec02396f3eb463c59ddf1d9ba316993cbe97abdc628fff66b4085c4d9b6/image-png/Screenshot%202026-12-17%20225058.png)
![](https://fabricate.hackclub-assets.com/adf81c15899cef5bed4a1e0a9e75c1c45fbae816d404a68c7fdeb7d5920704c1/image-png/Screenshot%202026-12-17%20230038.png)

**Total time spent: 3h**

# December 19, 2026: Kicad Continuted
<!-- fabricate:entry 7043 -->

Today I finished designing the custom PCBs for PaceBot, the PaceLight nodes, and the handheld controller in KiCad. I assigned component footprints, routed the traces, added ground planes, and customized the silkscreen. I also ran electrical and design rule checks, reviewed component clearances, and generated the Gerber and drill files for manufacturing.

![](https://fabricate.hackclub-assets.com/2bb1f9f56091708529e6378b82485ea1d747b269fe17d32dbb2357e0d870e0b5/image-png/Screenshot%202026-12-19%20193309.png)
![](https://fabricate.hackclub-assets.com/f2b52e94e99134d43f3784b89edb83ef6e051cf583746d662963984768cef03f/image-png/Screenshot%202026-12-19%20193425.png)
![](https://fabricate.hackclub-assets.com/fa46e76869a1b15427bf54143023ef0e9706b641c08b741825fbd7c5b8649996/image-png/Screenshot%202026-12-19%20193452.png)
![](https://fabricate.hackclub-assets.com/ebef3f98e0170e0e9102a8805224e5752bfa74200e23feb1160dc1d5c46883e1/image-png/Front.png)
![](https://fabricate.hackclub-assets.com/c26e157d73eb7d9d21a2a01ab5ac920a665a5c3ba04ae24a483035b614c3d549/image-png/Screenshot%202026-12-19%20235204.png)
![](https://fabricate.hackclub-assets.com/3548198fce29a283bbcdc80b72b852bd29ed89910d84ae0b9ce13e140299932f/image-png/Screenshot%202026-12-19%20233122.png)

**Total time spent: 4h**
