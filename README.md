\# Mini Mecanum Wheel Car



An Arduino-based Bluetooth-controlled car with \*\*Mecanum wheels\*\* for omnidirectional movement, equipped with an \*\*ultrasonic sensor\*\* for obstacle detection.



> This project was developed as part of the \*\*"Introduction to Intelligent Systems"\*\* course at \*\*Palestine Ahliya University\*\*.



\---



\## Project Overview



This project is a smart car that can move in all directions (forward, backward, left, right, diagonal, and rotate) using \*\*Mecanum wheels\*\*. It is controlled via a \*\*Bluetooth\*\* connection from a smartphone and includes an \*\*ultrasonic sensor\*\* for automatic obstacle avoidance.



The system integrates \*\*sensors\*\*, \*\*actuators\*\*, and \*\*intelligent decision-making\*\* to create an autonomous mobile robot capable of responding to its environment.



\---



\## Features



\- \*\*Omnidirectional Movement\*\* – Move forward, backward, left, right, and rotate in place

\- \*\*Bluetooth Control\*\* – Wireless control via smartphone app

\- \*\*Ultrasonic Obstacle Avoidance\*\* – Auto-stops when an obstacle is detected within 20cm

\- \*\*Speed Control\*\* – Adjust speed using `+` and `-` commands

\- \*\*L293D Motor Driver\*\* – Efficient motor control

\- \*\*Safe Operation\*\* – Emergency stop when obstacle is too close

\- \*\*Intelligent Decision Making\*\* – Real-time obstacle detection and response



\---



\## Components Used



| Component | Description |

|-----------|-------------|

| \*\*Arduino Board\*\* | Main microcontroller |

| \*\*L293D Motor Driver Shield\*\* | Controls 4 motors |

| \*\*Mecanum Wheels\*\* | 4 wheels for omnidirectional movement |

| \*\*Ultrasonic Sensor (HC-SR04)\*\* | Obstacle detection |

| \*\*Bluetooth Module (HC-05)\*\* | Wireless communication |

| \*\*Motors\*\* | 4 DC motors |

| \*\*Battery\*\* | Power source |



\---



\##  Project Structure

Mecanum-Wheel-Car-Bluetooth-Arduino/

├── MINI\_Mecanum\_Wheel\_Car.ino # Main Arduino code

└── README.md # Documentation



