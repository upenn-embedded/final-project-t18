# Final Project

**Team Number:t18**

**Team Name:404 Not Found**

| Team Member Name       | Email Address                   |
|------------------------|---------------------------------|
| Saumari Negron-Santos  | snegrons@engineering.upenn.edu  |
| Chuanxiang Xu          | shanexu@engineering.upenn.edu   |
| Yingbo Leng            | ybleng@engineering.upenn.edu    |

**GitHub Repository URL: https://github.com/upenn-embedded/final-project-t18.git **

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract

NEXI is a compact, low-cost interactive companion robot that integrates autonomous movement, wireless smartphone control, environmental sensing, and expressive interaction.
The robot will use an STM32F411RE microcontroller as its primary processing and control unit, while an ESP32 Feather module will provide Wi-Fi communication with a smartphone through the Blynk application. The robot will feature a two-wheel differential-drive system, a VL53L0X Time-of-Flight (ToF) distance sensor mounted on a scanning servo, an LSM6DSO inertial measurement unit (IMU), and downward-facing infrared sensors for detecting tabletop edges. An ST7735R LCD will display animated facial expressions, while a buzzer and LEDs will provide additional feedback. The robot will also respond to changes in ambient lighting and physical orientation. 

The project will reuse hardware from previous ESE5190 labs and components available through the university laboratory to minimize additional purchasing costs.
The primary goal is to demonstrate the integration of embedded firmware, sensing, motor control, wireless communication, and interactive behavior into a single functional robotic platform.

### 2. Motivation

Interactive robots are increasingly used in educational, recreational, and personal applications. However, many existing robotic platforms rely on expensive hardware or complex software frameworks. So, NEXI aims to explore how a relatively inexpensive microcontroller can support useful robotic behavior and interactive functionality.
Overall, it will not be a conventional remote-controlled vehicle; we want to create a small robot capable of interacting with its environment and communicating its internal state to users.


### 3. System Block Diagram

#### 3.1 Overall System Architecture
The STM32F411RE will serve as the main controller, responsible for motor control, sensor processing, state management, and interactive behavior. And the ESP32 Feather will function as a wireless communication interface without executing the robot's primary application logic. Control commands and system status information will be exchanged through a serial connection, and the STM32 will remain responsible for the robot's main application logic and safety functions.

![Block_Diagram](system_architecture.jpeg)

#### 3.2 Hardware Interfaces
The STM32F411RE will communicate with the ToF sensor and IMU through a shared I²C bus. The LCD will use SPI for display updates. Analog sensor outputs will be connected to the STM32's ADC channels. In addition, the motor driver and scanning servo will be controlled using PWM signals. The ESP32 Feather will exchange commands and status information with the STM32 through UART.

| Hardware                | Communication Interface | Function                       |
| ----------------------- | ----------------------- | ------------------------------ |
| STM32F411RE             | Main MCU                | System control                 |
| ESP32 Feather           | GPIO / UART             | Smartphone communication       |
| VL53L0X                 | I²C                     | Obstacle detection             |
| LSM6DSO                 | I²C                     | Motion and orientation sensing |
| ST7735R LCD             | SPI                     | Facial expressions             |
| Photoresistor           | ADC                     | Ambient light sensing          |
| IR reflectance sensors  | ADC                     | Table-edge detection           |
| Joystick                | ADC / GPIO              | Local control                  |
| TB6612FNG               | PWM / GPIO              | Dual-motor control             |
| SG92R servo             | PWM                     | Distance sensor scanning       |
| Buzzer                  | Timer / GPIO            | Audio feedback                 |
| LEDs                    | GPIO / PWM              | Status indication              |
| Battery voltage monitor | ADC                     | Power monitoring               |

The final GPIO and peripheral assignments will be determined after checking STM32 pin multiplexing and timer-channel availability.

#### 3.3 Power Distribution
NEXI will use an 8×AA battery pack with separate regulated power paths for the control electronics and motors. The final supply voltages will be determined based on the requirements of the selected development boards and peripheral devices.

![Power_management](power_management.png)

The logic and motor circuits will share a common ground. Decoupling capacitors and power filtering will be used to reduce voltage fluctuations caused by motor switching.
The system will also monitor battery voltage through the STM32's ADC and implement software-based low-voltage protection to prevent unstable operation.

#### 3.4 Firmware Architecture
The STM32F411RE firmware will be written in bare-metal C, with peripheral configuration performed directly through registers.

The firmware will consist of the following:

| Module                  | Responsibility                                         |
| ----------------------- | ------------------------------------------------------ |
| System Manager          | System initialization and scheduling                   |
| Motor Controller System | PWM generation and motor direction                     |
| Sensor Manager          | ToF, IMU, ADC acquisition                              |
| Wireless Interface      | Receive commands and transmit status                   |
| Interaction             | LCD expressions, buzzer-emitting sounds, LEDs          |
| Safety Manager          | Edge detection, tilt protection, communication timeout |
| Power Manager           | Battery monitoring and power-related state transitions |

### 4. Design Sketches

#### Front View

![Front_view](Front_view_sketch.jpeg)

#### Top/ Internal View
![Top_view](top_view.jpeg)

NEXI will feature a compact two-wheel differential drive chassis with a front-facing LCD for displaying facial expressions. A servo-mounted ToF sensor will scan for obstacles. Two downward-facing IR sensors will detect tabletop edges. The main electronic components will be mounted inside the chassis, as shown in the figure above. 3D printing may be needed to do Nexi’s body and chassis.

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

- **ADC:** Analog-to-Digital Converter
- **I2C:** Inter-Integrated Circuit
- **PWM:** Pulse-Width Modulation
- **SPI:** Serial Peripheral Interface
- **ToF:** Time-of-Flight Distance Sensing
- **UART:** Universal Asynchronous Receiver-Transmitter


**5.2 Functionality**

| ID     | Software Requirement                                                                                   | Validation Method                                                  |
| ------ | ------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------ |
| SRS-01 | The software shall control wheel motor speeds via dual-channel PWM output.                             | Send each command and verify the motor response.                   |
| SRS-02 | The software shall poll the VL53L0X ToF distance sensor over I2C at 20 Hz.                             | Place obstacles on different sides of the robot.                   |
| SRS-03 | The software shall receive smartphone driving inputs over Wi-Fi.                                       | Send commands from the smartphone and test results and connection. |
| SRS-04 | The robot shall respond to ambient light or orientation changes through a visible or audible behavior. | Change lighting and tilt conditions while recording the response.  |                                                                       |


These requirements will be validated through repeated functional tests, timing measurements, and demonstrations.


### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

- **DC:** Direct Current
- **LCD:** Liquid Crystal Display
- **MCU:** Microcontroller Unit

**6.2 Functionality**

| ID     | Hardware Requirement                                                                                                                                | Validation Method                                                       |
| ------ | --------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------- |
| HRS-01 | The system shall use an STM32F411RE microcontroller running register-level bare-metal C.                                                            | Review firmware and verify peripheral register configuration.           |
| HRS-02 | The robot shall use two independently controlled DC motors with PWM-based speed and direction control.                                              | Measure PWM signals and demonstrate differential movement.              |
| HRS-03 | The distance sensor shall detect obstacles up to 100 cm away to provide range data for software-driven motor speed adjustments and emergency stops. | Compare measurements against a ruler.                                   |
| HRS-04 | The ESP32 Feather shall provide wireless smartphone communication while the STM32 executes the primary robot control logic.                         | Demonstrate wireless operation and inspect the communication interface. |
| HRS-05 | The battery pack shall power the robot for at least 45 minutes while allowing continuous voltage sensing for low-voltage shutdown logic.            | Run a continuous operation test and monitor system status.              |                  |

### 7. Bill of Materials (BOM)

Our purchasing strategy is to reuse available laboratory components whenever possible.
Components supplied by the university or already owned by the team will not be counted toward the additional purchasing budget.

#### 7.1 Existing and University-Supplied Components
| Component                     | Quantity  | Source                | Additional Cost |
| ----------------------------- | --------- | --------------------- | --------------- |
| STM32F411RE development board | 1         | University laboratory | $0              |
| ESP32 Feather                 | 1         | Lab 4                 | $0              |
| ST7735R LCD                   | 1         | Lab 4                 | $0              |
| VL53L0X ToF sensor            | 1         | Existing hardware     | $0              |
| LSM6DSO IMU                   | 1         | Lab 3                 | $0              |
| Photoresistor                 | 1         | Lab 3                 | $0              |
| Buzzer                        | 1         | Previous labs         | $0              |
| Joystick                      | 1         | Lab 4                 | $0              |
| LEDs and resistors            | As needed | Previous labs         | $0              |
| Pushbutton                    | 1         | Previous labs         | $0              |
| Breadboard and jumper wires   | As needed | Laboratory            | $0              |
| 8×AA battery holder           | 1         | Existing hardware     | $0              |

These components are treated as available at no additional purchasing cost. The team will confirm actual availability before finalizing the BOM.

#### 7.2 Additional Components
The following represents a list of additional components the project needs.
| Component                           | Quantity  |
| ----------------------------------- | --------- |
| TT DC gear motors                   | 2         |
| TT wheels                           | 2         |
| TB6612FNG motor driver              | 1         |
| SG92R micro servo                   | 1         |
| QTR-HD-01A reflectance sensors      | 2         |
| Passive caster                      | 1         |
| 5V power regulator                  | 1         |
| 6V motor power regulator            | 1         |
| AA batteries                        | 8         |
| Chassis materials                   | As needed |
| Mounting hardware and connectors    | As needed |
| Protection and filtering components | As needed |

A link to the official BOM is given below:

https://docs.google.com/spreadsheets/d/1IB_9Rgr07Buxv94Pj4_AfzhN02QaczzbMY2_OS08bLY/edit?usp=sharing

### 8. Final Demo Goals
1. **Scanning & Mapping:** The robot sweeps the distance sensor 180° and draws surrounding obstacles on the LCD screen.
2. **Phone Control:** The robot connects to a smartphone over Wi-Fi for wireless steering controls.
3. **LCD Display** Changes in ambient lighting or physical orientation trigger facial expressions and sound responses.
4. **Low Power Protection:** The robot measures battery level and automatically stops the motors when the battery is low.

The final demonstration will take place on a flat indoor surface with sufficient space for robot movement. Edge detection functionality will be tested using a controlled tabletop setup, equipped with physical protection to prevent the robot from accidentally falling off. All major functions will be demonstrated using the same integrated firmware.


### 9. Sprint Planning

| Milestone  | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1  |Build chassis, test motor movement, read distance sensor.                        |      Hardware: Frame & motor setup. Software: Motor PWM & sensor driver.                |
| Sprint #2   |Set up LCD screen graphics, create phone control page over Wi-Fi.                         |    Hardware: Wiring & power regulation.Software: LCD display & WebSockets.                  |
| MVP Demo   |Basic driving via phone control with working obstacle detection.                         |     Team: System integration & driving tests.                 |
| Final Demo |Full autonomous navigation, real-time map drawing, polished frame.                       |  Hardware: Chassis cleanup & wire management.Software: Code optimization & bug fixes.      


**Distribution of work**

| Team Role | Main Responsibilities                                                             |
| --------- | --------------------------------------------------------------------------------- |
| Member 1  | STM32 firmware architecture, timers, PWM, motor control                           |
| Member 2  | Sensor integration, I²C, ADC, obstacle avoidance, safety                          |
| Member 3  | Wireless communication, LCD, interaction design, power and mechanical integration |


All team members will participate in debugging, testing, integration, and final documentation/demonstration to ensure a common understanding of the complete system.

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

This week, we focused on the sensing and user interface modules that can be developed before the remaining drive system parts arrive. We connected the STM32 development board to the ToF sensor, IMU, and LCD on a breadboard. The current prototype reads distance information, detects changes in orientation, and displays distance and facial responses on the LCD, as described in our initial tests. We had to adapt to the components we had available and make adjustments accordingly. With that in mind, we completed some of the project's hardware and software requirements by the deadline of this sprint.

The two figures document the physical wiring, the connected peripherals, and the LCD output. The display shows different distance readings and facial states in the two examples. 

Note: these figures are display observations, not calibrated distance measurements. A short demonstration video is linked below.

**Images:**

![Image1](Image1.jpeg)
Figure 1: STM32, ToF, IMU, and LCD bench prototype

![Image2](Image2.jpeg)
Figure 2: STM32, ToF, IMU, and LCD bench prototype with a different IMU orientation

**Video:**
[Link to video of demonstration](https://drive.google.com/file/d/1hqpCCGZn7K5_4ifU-jRnI5NwBly1ClRN/view?usp=sharing)

### Current state of project

Currently, the project involves implementing distance measurement for obstacle detection using the TOF sensor. The robot's tilt is also detected using an IMU. We also configured the LCD screen for Nexi's facial expressions according to the distance and IMU measurements. 

For the final product, we want Nexi to be able to move freely and autonomously, avoiding obstacles, and we want it to be interactive through facial expressions. Our implementation this week accomplishes these goals.

We had to adjust our work organization for this week due to not having certain parts or components on hand, as they have not yet arrived. For the next sprint, we will program and test the motors once the motor driver arrives.

### Next week's plan

Our next sprint will mostly focus on getting Nexi to move. Using a motor driver and two motors, one for each wheel, we will work on controlling the robot's movement. Additionally, we will interface through UART serial communication between the ESP32 and STM32 boards so NEXI can be controlled wirelessly via the Blynk app.

The workload will be divided among the team members as follows: one will work with the ESP32 and STM32 serial interface, one will work with motor control, and one will continue working with the main code, improving it and adding the additional features planned for our system. These tasks should take about one week, meaning the system should have all the necessary features and be able to perform Nexi's basic functions. The result does not have to be perfect yet, but it should demonstrate Nexi's core functionality.

## Sprint Review #2

### Last week's progress

### Current state of project

### Next week's plan

## MVP Demo

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                               | Validation Outcome                                                                          |
| ------ | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds. | Confirmed, logged output from the MCU is saved to "validation" folder in GitHub repository. |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                        | Validation Outcome                                                                                                      |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Confirmed, sensed obstacles up to 15cm. Video in "validation" folder, shows tape measure and logged output to terminal. |
|        |                                                                                                                                    |                                                                                                                         |

### 4. Conclusion


## References

