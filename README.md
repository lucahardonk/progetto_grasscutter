# Progetto Grasscutter: Autonomous Lawn Mower Prototype

My first real robotics project: a wheeled robot meant to mow the lawn by itself.

![Type: Personal experiment](https://img.shields.io/badge/Type-Personal%20experiment-blue)
![Status: Unfinished](https://img.shields.io/badge/Status-Unfinished-red)
![Category: Robotics](https://img.shields.io/badge/Category-Robotics-red)
![Arduino](https://img.shields.io/badge/Arduino-00979D?logo=arduino&logoColor=white)
![ROS](https://img.shields.io/badge/ROS-rosserial-22314E?logo=ros&logoColor=white)

![Grasscutter poster: the prototype lawn rover on the grass](project_poster.png)

▶️ Videos: [clip 1](media/grasscutter_video_1.mp4) · [clip 2](media/grasscutter_video_2.mp4) · [clip 3](media/grasscutter_video_3.mp4)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [File guide](#files)
- [Project photos](#photos)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)

<a id="project-description"></a>
## 🎯 Project Description

I built this robot before university, with car wiper motors, lead batteries and an Arduino.

Keeping the lawn mowed was my job at home, so I wanted to **automate boring stuff**. This project is my way of doing it, and it's why I'm so interested in robotics.

The robot went through many stages: a **belt drive that wasn't effective**, a **frame that wasn't square**, so the robot turned on its own... All great learning experiences, mostly about **how software can compensate for hardware defects**.

The project **never entered service**: I didn't finish it in time for summer, then I moved out for college and my parents bought an off-the-shelf mower. This was before AI took over coding.

<a id="operation"></a>
## ⚙️ How It Works

- **Remote control:** I reused my RC car transmitter and receiver; the Arduino reads the receiver channels and drives the two wheels.
- **Speed control:** wheel encoders measure each wheel's speed and two PID loops (one per wheel) keep it at the target, for a differential drive.
- **ROS control:** a later sketch subscribes to `cmd_vel` (`geometry_msgs/Twist`) through rosserial and converts linear and angular speed into left and right wheel speeds.
- **Heading:** a QMC5883 compass gives the azimuth.
- **Autonomous navigation (attempts):** first a colour camera connected to the Arduino (no onboard computer), then visual servoing with LEDs on the mower corners and a stationary camera recording the perimeter. I stopped there because I hadn't learned roto-translation matrices yet.

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| 2 × 12 V car wiper motors | Drive wheels | Reused them from an old car |
| Own H-bridge (relays + 2 MOSFETs), later BTS7960 | Motor power and direction | Designed my own driver, then switched to the BTS7960 |
| Arduino + encoders + PID | Wheel speed control | Wrote the encoder interrupts and PID differential drive |
| RC transmitter and receiver | Remote control | Reused my RC car radio and calibrated the channels |
| QMC5883 compass | Heading | Tested the azimuth reading |
| rosserial | Velocity commands from ROS | Wrote the `cmd_vel` subscriber |

### 🔍 Engineering Spotlight: My own H-bridge

**Why I used it:** at the time I only understood DC power and H-bridges, and I wasn't sure how to connect a high-power motor driver.

**Implementation:** I built my own driver: **relays** set the direction and **one MOSFET per wheel** controls the power with PWM. When I revised the project I replaced it with a **BTS7960** driver.

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`verion_4/pid_e_diff_drive/`](verion_4/pid_e_diff_drive) | PID differential drive with encoders |
| [`verion_4/ros_controlled_grassmower/`](verion_4/ros_controlled_grassmower) | ROS `cmd_vel` control |
| [`verion_4/radio_reciver/`](verion_4/radio_reciver) | RC receiver reading and calibration |
| [`verion_4/results_encoder_practical_test.txt`](verion_4/results_encoder_practical_test.txt) | Encoder calibration over 400 cm (88 steps per metre) |
| [`azimuth/`](azimuth) | Compass test |
| [`version_3/`](version_3), [`Bode/`](Bode) | Earlier wheel and motor sketches |

<a id="photos"></a>
## 🖼️ Project Photos

![The mower prototype on the lawn](media/robot_on_lawn.jpg)

*The prototype on the lawn: an open frame with the batteries and the electronics.*

![The mower prototype indoors](media/robot_indoors.jpg)

*The robot indoors during development.*

<a id="hardware"></a>
## 🧩 Hardware and Components

| Component | Quantity | Function |
| --- | ---: | --- |
| 12 V lead battery | 3 | Power (really too heavy: I modified the wheels to spread the weight) |
| 12 V car wiper motor | 2 | Drive wheels |
| H-bridge (relays + MOSFETs), later BTS7960 | 1 per wheel | Motor drivers |
| Compass (QMC5883) | 1 | Heading |
| RC transmitter + receiver | 1 | Remote control |
| Arduino | 1 | Controller |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** designed, built and programmed the robot.
- **Nicola Bodei**, coworker on the project.
