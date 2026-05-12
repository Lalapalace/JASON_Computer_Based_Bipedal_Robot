# JASON_Computer-Vision-Based_Bipedal-Robot
This is a compilation of our code for the computer vision-based bipedal robot project named JASON.
Here is the **clean, plain Markdown version** — no extra formatting issues, no emojis, and fully copy-paste ready for GitHub:

---

# ESP32-Based Gamified Teleoperation System for a Bipedal Robot

### Computer Vision Control • Gesture-Based Minigame • MG996R Biped Locomotion

This repository contains the implementation of an ESP32-controlled bipedal robot integrated with a computer-vision interaction interface, gesture-triggered gameplay, and Bluetooth-based teleoperation. The system combines embedded servo control, real-time fingertip tracking, and gamified robot behaviors to create an intuitive and educational human–robot interaction platform.

---

## Project Overview

This project features a low-degree-of-freedom bipedal robot controlled through vision-based interaction zones and a gesture-activated minigame. The robot uses MG996R servomotors driven by an ESP32 microcontroller, executing predefined gait sequences for walking, turning, idling, and dancing.

Using OpenCV, the system detects fingertip movements to control an on-screen avatar. The avatar’s position determines robot actions such as forward walking, lateral leaning, or idle stance.

A “rock-and-roll” gesture activates a falling-block minigame. Robot dance sequences are triggered whenever the player’s score is divisible by three or five, synchronizing gameplay events with physical motion.

---

## Features

### Bipedal Robot Locomotion

* MG996R servos controlling hip and ankle joints
* Supports forward walking, turning, leaning, and idle poses
* Uses an eight-step gait cycle for repeatable motion
* Based on a modified B.O.B. biped platform

### ESP32 High-Level Controller

* Generates PWM signals for each servo
* Receives commands via Bluetooth or CV input
* Executes predefined pose sequences
* Includes reset functions such as WalkStop() and HardResetTo90()

### Computer Vision Interaction

* Real-time fingertip detection
* On-screen avatar mapped to interaction zones
* Avatar position determines robot locomotion state
* Built using OpenCV tracking and segmentation techniques

### Gesture Recognition and Minigame

* Detects “rock-and-roll” hand gesture to start gameplay
* Implements a falling-block minigame
* Triggers dance routines at scoring milestones
* Suspends robot locomotion during gameplay for safety

---

## System Architecture

### Vision-Based Control Flow

1. Camera captures user hand
2. Fingertip detection updates avatar
3. Avatar position classified into zones
4. Commands sent to ESP32
5. Robot executes the corresponding gait state

### Gesture-Based Game Flow

* Gesture detection initiates game mode
* Score increases as blocks fall
* Score divisible by 3 or 5 triggers dance sequences
* Game over returns system to normal locomotion mode

---

## Repository Contents

| File                                                    | Description                                                                                  |
| ------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| `Biped_ESP32_WalkResetStopDanceDance2WithBluetooth.ino` | ESP32 firmware for gait control, pose sequences, and Bluetooth command processing            |
| `JASON_Control_OpenCV_Part 2.ipynb`                     | Computer vision pipeline including fingertip tracking, avatar logic, and gesture recognition |

---

## Key Algorithms (Semi-Vibe Coded)

### Servo Pose Execution (ESP32)

* Maps locomotion states to servo angles
* Converts angles to PWM pulse widths
* Uses interpolation for smooth stepping

### Interaction Zone Mapping (OpenCV)

* Tracks fingertip position
* Updates avatar position
* Classifies region into Forward / Lean / Idle
* Sends appropriate directive to ESP32

### Gesture-Driven Minigame

* Detects gesture to start the game
* Handles score logic
* Sends dance commands at correct score milestones
* Resumes locomotion when game ends

---

## Results

### Robot Locomotion

* Full gait cycle takes 1.2 to 1.3 seconds
* Stable walking on level ground
* Smooth turning via mirrored servo adjustments
* Command response delay ranges between 40 and 70 ms

### Vision Interaction

* Accurate fingertip tracking under proper lighting
* Avatar movement reliably triggers walking, leaning, and idle states
* Gesture recognition is consistent for initiating the minigame

### Minigame Performance

* Dance triggers correctly activate at score multiples of three or five
* Locomotion safely halted during gameplay

### Limitations

* Sensitive to abrupt direction changes
* Requires flat surfaces for best stability
* No inertial sensing or feedback-based balance

---

## Future Improvements

* Add IMU-based balance compensation
* Implement adaptive or dynamic gait generation
* Improve gesture classification robustness
* Add autonomous walking mode
* Expand minigame actions and robot responses

---

## Getting Started

### Requirements

* ESP32 development board
* 4x MG996R servos
* Modified B.O.B. biped robot frame
* Laptop with Python and OpenCV
* Bluetooth connectivity

### Running the System

1. Upload the `.ino` file to the ESP32
2. Launch the OpenCV notebook
3. Pair ESP32 with your laptop via Bluetooth
4. Control the avatar using fingertip tracking
5. Use the rock-and-roll gesture to start the minigame

---

## Author

G. M. Nepomuceno and L. P. Boas
De La Salle University – Dasmariñas
College of Engineering, Architecture, and Technology

---
