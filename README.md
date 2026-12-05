# MAVERICK — Gesture-Controlled Robotic Arm

A low-cost robotic manipulation platform integrating computer vision, analytical inverse kinematics, physics simulation, and embedded motor control.

Developed by Joseph Oduyebo, an undergraduate Electrical and Electronics Engineering student at Grambling State University.

## Project Overview

MAVERICK explores how human hand movements can be translated into robotic motion using affordable components and accessible fabrication materials.

The project implements a webcam-based teleoperation system that detects hand landmarks, translates human gestures into Cartesian-space commands, and calculates the corresponding robotic joint angles using analytical inverse kinematics.

The system consists of a MuJoCo simulation and a physical robotic arm constructed using reinforced cardboard and micro servos.

![Physical robotic arm](images/image.JPG)
[Watch the robotic arm demonstration](images/prototype.MOV)
## Key Features

- Real-time hand tracking using MediaPipe
- Analytical forward and inverse kinematics
- Cartesian-space teleoperation
- Joint-space joystick control
- Physics-based simulation using MuJoCo
- Automatic simulated wrist orientation compensation
- Pinch-controlled simulated gripper
- ESP32-based embedded servo control
- Joint-limit enforcement and motion smoothing
- Low-cost mechanical prototyping

## System Architecture

```mermaid
flowchart TD
    A[MacBook Webcam] --> B[MediaPipe Hand Tracking]
    B --> C[Gesture Interpretation]
    C --> D[Cartesian Target Position]
    D --> E[Inverse Kinematics]
    E --> F[MuJoCo Simulation]
    E --> G[ESP32 Motor Controller]
    G --> H[Physical Robotic Arm]
```

In the physical implementation, directional Cartesian commands are
transmitted over USB serial, while inverse kinematics and servo
control are performed on the ESP32.

## Hardware

| Component | Function |
|---|---|
| ESP32-WROVER | Embedded motion controller |
| 2 × MG90S servos | Shoulder and elbow actuation |
| Joystick module | Manual teleoperation |
| MacBook webcam | Visual hand tracking |
| External 5V power supply | Servo power |
| Reinforced cardboard | Mechanical structure |

### Physical Arm Dimensions

| Link | Length |
|---|---|
| Upper arm | Approximately 20.32 cm |
| Forearm | Approximately 13.97 cm |
| Maximum theoretical reach | Approximately 34.29 cm |

The physical prototype currently implements two actuated joints.
Additional degrees of freedom are implemented in simulation.

## Mathematical Modeling

### Forward Kinematics

The position of a two-link planar arm is calculated from its joint
angles and link lengths:

$$
x = L_1\cos(\theta_1) + L_2\cos(\theta_1+\theta_2)
$$

$$
y = L_1\sin(\theta_1) + L_2\sin(\theta_1+\theta_2)
$$

Where:

- $L_1$ and $L_2$ represent the arm link lengths.
- $\theta_1$ represents the shoulder angle.
- $\theta_2$ represents the relative elbow angle.

### Inverse Kinematics

Given a desired Cartesian position, the corresponding joint angles
are calculated using the cosine rule:

$$
D = \frac{x^2+y^2-L_1^2-L_2^2}{2L_1L_2}
$$

$$
\theta_2 = -\cos^{-1}(D)
$$

$$
\theta_1 =
\operatorname{atan2}(y,x) -
\operatorname{atan2}
(L_2\sin\theta_2,L_1+L_2\cos\theta_2)
$$

Unreachable targets and commands exceeding the configured joint
limits are rejected.

## Computer Vision

MediaPipe extracts 21 anatomical hand landmarks from the webcam feed.

These landmarks are used to estimate:

- Hand position
- Direction of movement
- Apparent hand size as a relative depth cue
- Thumb-to-index-finger distance

The physical prototype uses directional Cartesian commands, while
the simulated arm supports estimated three-dimensional positioning
and pinch-based gripper control.

## Simulation

MuJoCo is used to model:

- Joint dynamics
- Gravity
- Actuator behavior
- Collision geometry
- Mechanical constraints
- Gripper interactions

The simulation provides a controlled environment for developing and
evaluating manipulation algorithms before deploying them to physical
hardware.

## Repository Structure

```text
Maverick-Robotic-Arm/
├── firmware/
│   └── arm_controller/
│       └── arm_controller.ino
├── simulation/
│   ├── robots.xml
│   └── maverick_teleop.py
├── teleoperation/
│   ├── hand_tracking.py
│   └── rob_teleop.py
├── images/
├── requirements.txt
└── README.md
```

## Installation

Create and activate a Python virtual environment:

```bash
python3 -m venv robotics-env
source robotics-env/bin/activate
```

Install the dependencies:

```bash
pip install mediapipe opencv-python mujoco numpy pyserial
```

Download the MediaPipe hand landmark model:

```bash
curl -L -o hand_landmarker.task https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task
```

Place the model file in the working directory when running each
teleoperation program.

### Run the Simulation

```bash
cd simulation
mjpython maverick_teleop.py
```

### Run Physical Teleoperation

Upload the servo controller firmware using Arduino IDE with the
ESP32Servo library installed.

Configure the USB serial port in `teleoperation/rob_teleop.py`.

```bash
cd teleoperation
python3 rob_teleop.py
```

## Engineering Challenges

Throughout development, several engineering challenges have emerged:

- Mechanical deformation and structural stability
- Servo torque limitations
- Independent actuator power delivery
- Calibration between mathematical and physical joint angles
- Kinematic singularities
- Restricted reachable workspaces
- Motion jitter from visual hand tracking
- Differences between simulated and physical dynamics

These challenges motivate continued experimentation in low-cost robotic
manipulation and simulation-to-real transfer.

## Current Progress

- [x] Mechanical prototype
- [x] Forward kinematics
- [x] Inverse kinematics
- [x] Webcam hand tracking
- [x] MuJoCo simulation
- [x] Simulated gripper
- [x] Simulated wrist stabilization
- [x] Physical joystick control
- [x] Physical inverse kinematics implementation
- [ ] Refined physical gesture teleoperation
- [ ] Quantitative positioning accuracy evaluation
- [ ] Physical gripper integration
- [ ] LeRobot dataset collection
- [ ] Imitation learning
- [ ] Autonomous manipulation

## Future Research Directions

Future development will investigate:

1. Simulation-to-real transfer for low-cost robotic systems.
2. Improving manipulation accuracy using affordable actuators.
3. Vision-based teleoperation and human-robot interaction.
4. Learning manipulation tasks from human demonstrations.
5. Integration with LeRobot for imitation learning.
6. Closed-loop control using external joint feedback.

## Author

**Joseph Oduyebo**

Electrical and Electronics Engineering | Computer Science

Grambling State University

Research interests: Robotics, embodied intelligence, robotic
manipulation, computer vision, and embedded systems.