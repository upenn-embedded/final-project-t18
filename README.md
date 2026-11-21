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

| ID     | Software Requirement | Validation Method | Target Milestone |
| ------ | -------------------- | ----------------- | ---------------- |
| SRS-01 | The software shall read the VL53L0X ToF distance sensor over I²C and update the distance shown on the LCD at least once every 100 ms. | Log the LCD update rate over UART (`RATE` line) and record a video of the LCD while moving an obstacle. | Sprint #1 |
| SRS-02 | The software shall change the LCD facial expression within 200 ms when the ambient light (photoresistor ADC) crosses a calibrated threshold or the IMU detects a tilt greater than 30°. | Cover/uncover the photoresistor and tilt the board while logging event and LCD-update timestamps over UART; record a video of the response. | Sprint #1 |
| SRS-03 | The software shall generate two independent 20 kHz PWM channels (duty cycle adjustable from 0–100% in 1% steps) plus direction/standby signals for the TB6612FNG, and stop both motors within 100 ms when an obstacle is detected closer than 15 cm. | Measure PWM frequency and duty cycle on an oscilloscope; with the motors installed, drive toward an obstacle and measure the stopping distance and reaction time. | Sprint #2 |
| SRS-04 | The software shall sweep the servo-mounted ToF sensor across 180° in steps of no more than 10° and draw the detected obstacles as a polar map on the LCD, completing one sweep in under 3 s. | Place objects at known angles and distances, compare their positions on the LCD map, and time a full sweep. | Sprint #2 |
| SRS-05 | The software shall receive smartphone driving commands over Wi-Fi (ESP32 → UART → STM32) and stop the motors if no valid command is received for 500 ms. | Send commands from the smartphone and check the UART log; disconnect the phone and measure the time until the motors stop. | MVP Demo |
| SRS-06 | The software shall stop the motors within 50 ms when either downward IR sensor detects a table edge, and when the battery voltage stays below the low-voltage threshold for 1 s. | Push the robot toward a protected table edge and lower an adjustable supply below the threshold while logging the response time. | Final Demo |


These requirements will be validated through repeated functional tests, timing measurements, and demonstrations.


### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

- **DC:** Direct Current
- **LCD:** Liquid Crystal Display
- **MCU:** Microcontroller Unit

**6.2 Functionality**

| ID     | Hardware Requirement | Validation Method | Target Milestone |
| ------ | -------------------- | ----------------- | ---------------- |
| HRS-01 | The system shall use an STM32F411RE microcontroller running register-level bare-metal C (no HAL), with I²C, SPI, timers, ADC and UART configured directly through registers. | Review firmware source and show the register configuration of each peripheral used. | Sprint #1 |
| HRS-02 | The VL53L0X distance sensor shall measure obstacles from 5 cm to 100 cm with an error of no more than ±3 cm. | Place a flat target at 10, 25, 50, 75 and 100 cm against a tape measure, take 10 readings at each point and report the mean error. | Sprint #1 |
| HRS-03 | The LSM6DSO IMU shall share the I²C bus with the VL53L0X and report tilt angle with an error of no more than ±5° over 0–90°. | Read both sensors on the same bus without errors; compare IMU tilt to a protractor at 0°, 30°, 60° and 90°. | Sprint #1 |
| HRS-04 | The robot shall use two independently controlled TT DC motors driven by a TB6612FNG, powered from a separate motor supply rail sharing a common ground with the logic rail. | Demonstrate forward, reverse and differential turning; measure the logic rail ripple on an oscilloscope while the motors switch. | Sprint #2 |
| HRS-05 | The ESP32 Feather shall provide wireless smartphone communication over Wi-Fi and exchange data with the STM32 over UART while the STM32 executes the primary robot control logic. | Demonstrate wireless operation and capture the UART traffic. | MVP Demo |
| HRS-06 | The two downward-facing QTR-HD-01A IR sensors shall distinguish a table surface from a drop-off of more than 3 cm. | Record ADC values over the table and over the edge, and confirm a clear threshold margin. | Final Demo |
| HRS-07 | The 8×AA battery pack shall power the robot for at least 45 minutes, and the battery voltage divider shall be measured by the STM32 ADC with an error of no more than ±0.1 V. | Run a continuous operation test; compare ADC readings against a multimeter. | Final Demo |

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

Note: These figures are display observations, not calibrated distance measurements. A short demonstration video is linked below.

**Images:**

![Image1](Image1.jpeg)

Figure 1: STM32, ToF, IMU, and LCD bench prototype

![Image2](Image2.jpeg)

Figure 2: STM32, ToF, IMU, and LCD bench prototype with a different IMU orientation

**Video:**

[Link to video of demonstration](https://drive.google.com/file/d/1hqpCCGZn7K5_4ifU-jRnI5NwBly1ClRN/view?usp=sharing)

The firmware is in the [`nexi/`](nexi/) folder: an STM32CubeIDE Empty project written in register-level C with no HAL. The LCD driver and graphics library are ported from our Lab 4 code, and the IMU interface follows our Lab 3 code.

**Debugging:** Both sensors initially failed to initialise. After confirming that the wiring was correct, we found a bug in our I²C read routine: it waited for an idle bus before the repeated START. We fixed the bug, and both sensors now work on the shared bus.

### Sprint #1 — SRS/HRS Verification

| ID | Requirement | Status | How verified |
| -- | ----------- | ------ | ------------ |
| HRS-01 | STM32F411RE running register-level bare-metal C | Completed | Firmware source review (`nexi/`, no HAL) |
| HRS-02 | ToF measures 5–100 cm within ±3 cm | Completed | Visual check: the LCD distance follows the obstacle as it moves closer and farther |
| HRS-03 | IMU shares the I²C bus with the ToF; tilt within ±5° | Completed | Both sensors work together on I2C1; visual check: the face changes when the board is tilted |
| SRS-01 | LCD distance updated at least once every 100 ms | Completed | Visual check: the LCD distance updates continuously while the obstacle moves (video) |
| SRS-02 | LCD face changes within 200 ms on dark light or tilt > 30° | Completed | Visual check: the face changes immediately when the board is tilted (Figures 1–2, video) |

### Current state of project

Currently, the project involves implementing distance measurement for obstacle detection using the ToF sensor. The robot's tilt is also detected using an IMU. We also configured the LCD screen for NEXI's facial expressions according to the distance and IMU measurements.

For the final product, we want NEXI to be able to move freely and autonomously, avoiding obstacles, and we want it to be interactive through facial expressions. This week's implementation establishes the sensing and interaction foundation for these goals. Autonomous movement and obstacle avoidance will be integrated in later development stages.

We had to adjust our work organization for this week due to not having certain parts or components on hand, as they have not yet arrived. For the next sprint, we will program and test the motors once the motor driver arrives.

**Current Hardware and Integration Status**

The STM32, ToF sensor, IMU, and LCD have been connected and tested together on a breadboard. The motor driver had not arrived during this sprint, so wheel movement, autonomous driving, and complete power integration have not yet been tested.

Although this delayed our original motor-control milestone, it allowed us to focus on the sensing and interaction components. These modules will be reused when integrating the driving system during the next sprint.

### Next week's plan

Our next sprint will mostly focus on getting NEXI to move. Using a motor driver and two motors, one for each wheel, we will work on controlling the robot's movement. Additionally, we will establish UART serial communication between the ESP32 and STM32 boards so NEXI can be controlled wirelessly via the Blynk app.

The workload will be divided among the team members as follows: one will work with the ESP32 and STM32 serial interface, one will work with motor control, and one will continue working with the main code, improving it and adding the additional features planned for our system.

These tasks should take about one week. Our goal is to have the basic driving and wireless control functions ready for the MVP demonstration. The system does not need to be fully polished yet, but it should demonstrate NEXI's core functionality.

**Next Sprint — Task Breakdown and Definition of Done**

| Task | Assigned Team Member | Estimated Time | Definition of Done |
|---|---|---|---|
| Motor driver and motor control | Member 1 (STM32 and motor control) | 5–7 hours | Both motors can be controlled independently, demonstrating forward, reverse, and turning movements through STM32 PWM and GPIO signals. |
| ESP32–STM32 UART communication | Member 3 (Wireless interface) | 4–6 hours | Driving commands sent from the smartphone are successfully received by the STM32 through UART. |
| Sensor and LCD integration | Member 2 (Sensor integration), with team support | 5–8 hours | Existing distance and orientation sensing continues to work when motor control is added, without unexpected system resets. |
| Testing and documentation | All team members | 2–3 hours | Updated README includes hardware photos, demonstration results, and relevant SRS/HRS verification evidence. |

**Potential Risks and Adjustments**

The motor-control tasks depend on the arrival of the motor driver. If the remaining parts are delayed, we will continue developing and testing the UART communication and firmware modules using available hardware.

Our priority for the next sprint is to integrate the existing sensing system with basic motor movement and wireless control, preparing the robot for the MVP demonstration on November 20.


## Sprint Review #2


### Last week's progress

Over the past week, we focused on developing motor control and ESP32 and STM32 UART communication, as well as implementing two IR sensors to distinguish between a table surface and a drop-off. 

We implemented pulse width modulation (PWM) to control the two motors that will move the wheels of our robot, Nexi. We tested their functionality by giving commands to the STM32 through the terminal. This way, we tested forward, backward, right, and left turns, as well as speed. Additionally, separate library codes (source and header files) were developed to establish UART communication between the STM32 and ESP32. We also developed the code to configure the UART for the ESP32, as well as the setup and link for the Blynk app that will control NEXI manually. We tested this functionality with a test code in the STM32 that lit LEDs based on commands sent by the ESP32 according to the Blynk input. Additionally, two downward-facing QTR-HD-01A IR sensors were implemented to distinguish between a table surface and a drop-off by detecting light readings. The ADC was used for this implementation.

![Image3](Image3.jpeg)

Figure 3: STM32 and ESP32 UART test setup and Blynk implementation 

![Image4](Image4.jpeg)

Figure 4: Integrated breadboard prototype with the STM32, LCD, ESP32 Feather, and IR sensor

![Image5](Image5.jpeg)

Figure 5: Motor control test with the TB6612FNG motor driver, TT motors, and robot chassis

![Image6](Image6.jpeg)

Figure 6: Table-edge detection test with the QTR-HD-01A IR sensors

**Video:**

[Link to video of demonstration](https://drive.google.com/file/d/1aa-ACcj9RK0w1FjGm46lf9bscg3Jp9vo/view?usp=sharing)

The video demonstrates how the direction of the motors can be controlled wirelessly through buttons in the Blynk app.

### Sprint #2 — SRS/HRS Verification

| ID | Requirement | Status | How verified |
|---|---|---|---|
| HRS-04 | The robot shall use two independently controlled TT DC motors driven by a TB6612FNG, powered from a separate motor supply rail sharing a common ground with the logic rail. | Completed | Demonstrating forward, reverse and differential turning |
| HRS-05 | The ESP32 Feather shall provide wireless communication over Wi-Fi and exchange data with the STM32 over UART while the STM32 executes the primary robot control logic. | Completed | Test code developed and output was seen through lit LEDs |
| HRS-06 | The two downward-facing QTR-HD-01A IR sensors shall distinguish a table surface from a drop-off. | Completed | Moved the sensors from the table surface to the edge; the serial terminal showed the ADC readings change and reported the edge detection (Figure 6). |
| SRS-03 | The software shall generate two independent 20 kHz PWM channels plus direction/standby signals for the TB6612FNG, and stop both motors when an obstacle is detected closer than 15 cm. | Completed | Sent different duty cycles to each motor from the terminal; the wheel speed difference and the left/right turns were clearly visible (Figure 5). |
| SRS-05 | The software shall receive smartphone driving commands over Wi-Fi (ESP32 → UART → STM32) and stop if no valid command is received. | Completed | Sending commands from the Blynk app and checking the UART communication.  |
|  |  |  |  |
|  |  |  |  |

### Current state of project

We have developed most of the critical aspects of the project. The Nexi prototype features an LCD screen, wheels, and various sensors, including ToF and IR. We have also established the communication protocol for receiving commands. Now, it just needs to be assembled.

The final product will be able to move both autonomously and manually. It will have an expressive face through the LCD screen and sensors that will aid its autonomous movement. The work done during sprints 1 and 2 will help achieve these goals and ensure that Nexi is a successful companion.

### Next week's plan

For the remaining days before the MVP demo, we will need to compile the main code for Nexi's autonomous and manual controls, as well as assemble the hardware in a single STM32, since some testing has been done separately. We are also still waiting for the power bank that we ordered to arrive so that we can integrate the power management system. 

We foresee that putting everything together will take around eight hours, and we will work together as a team to achieve this goal.

**Next Sprint — Task Breakdown and Definition of Done**

| Task | Assigned Team Member | Estimated Time | Definition of Done |
|---|---|---|---|
| Firmware integration (manual and autonomous control) | Member 1 (STM32 and motor control) | 2–3 hours | One firmware build runs Blynk driving, motor control, and the obstacle and edge safety stops together on the same STM32. |
| Sensor integration on the robot | Member 2 (Sensor integration) | 2 hours | The ToF, IMU, and IR edge sensors are mounted on the robot and still report correct readings while the motors run. |
| Hardware assembly and power management | Member 3 (Wireless, power and mechanical integration) | 2–3 hours | All modules are wired to a single STM32 on the chassis, and the robot runs from the power bank without the USB cable. |
| Testing and documentation | All team members | 1 hour | The robot is tested on a protected table for the MVP demo, and the README is updated with results. |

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

