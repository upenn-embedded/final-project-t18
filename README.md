# Final Project

**Team number** t18

**Team name** 404 Not Found

| Team Member Name         | Email Address                  |
| ------------------------ | ------------------------------ |
| Saumarí Negrón-Santos | snegrons@engineering.upenn.edu |
| Chuanxiang Xu            | shanexu@engineering.upenn.edu  |
| Yingbo Leng              | ybleng@engineering.upenn.edu   |

**GitHub repository** [upenn-embedded/final-project-t18](https://github.com/upenn-embedded/final-project-t18)

**GitHub Pages** [upenn-embedded.github.io/final-project-t18](https://upenn-embedded.github.io/final-project-t18/)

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

![NEXI system block diagram](system_architecture.jpeg)

#### 3.2 Hardware Interfaces

The STM32F411RE will communicate with the ToF sensor and IMU through a shared I²C bus. The LCD will use SPI for display updates. Analog sensor outputs will be connected to the STM32's ADC channels. In addition, the motor driver and scanning servo will be controlled using PWM signals. The ESP32 Feather will exchange commands and status information with the STM32 through UART.

| Hardware                | Communication Interface | Function                       |
| ----------------------- | ----------------------- | ------------------------------ |
| STM32F411RE             | Main MCU                | System control                 |
| ESP32 Feather           | GPIO / UART             | Smartphone communication       |
| VL53L0X                 | I²C                    | Obstacle detection             |
| LSM6DSO                 | I²C                    | Motion and orientation sensing |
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

![Proposal power distribution diagram](power_management.png)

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

![Front-view sketch of NEXI](Front_view_sketch.jpeg)

#### Top/ Internal View

![Top and internal sketch of NEXI](top_view.jpeg)

NEXI will feature a compact two-wheel differential drive chassis with a front-facing LCD for displaying facial expressions. A servo-mounted ToF sensor will scan for obstacles. Two downward-facing IR sensors will detect tabletop edges. The main electronic components will be mounted inside the chassis, as shown in the figure above. 3D printing may be needed to do Nexi’s body and chassis.

> **Update (MVP):** 3D printing was not available, so the prototype body is built from a repurposed tissue box mounted on the chassis.

### 5. Software Requirements Specification (SRS)

#### 5.1 Definitions, Abbreviations

- **ADC:** Analog-to-Digital Converter
- **I2C:** Inter-Integrated Circuit
- **PWM:** Pulse-Width Modulation
- **SPI:** Serial Peripheral Interface
- **ToF:** Time-of-Flight Distance Sensing
- **UART:** Universal Asynchronous Receiver-Transmitter

#### 5.2 Functionality

| ID     | Software Requirement                                                                                                                                                                                                                                  | Validation Method                                                                                                                                                 | Target Milestone |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------- |
| SRS-01 | The software shall read the VL53L0X ToF distance sensor over I²C and update the distance shown on the LCD at least once every 100 ms.                                                                                                                | Log the LCD update rate over UART (`RATE` line) and record a video of the LCD while moving an obstacle.                                                         | Sprint #1        |
| SRS-02 | The software shall change the LCD facial expression within 200 ms when the ambient light (photoresistor ADC) crosses a calibrated threshold or the IMU detects a tilt greater than 30°.                                                              | Cover/uncover the photoresistor and tilt the board while logging event and LCD-update timestamps over UART; record a video of the response.                       | Sprint #1        |
| SRS-03 | The software shall generate two independent 20 kHz PWM channels (duty cycle adjustable from 0–100% in 1% steps) plus direction/standby signals for the TB6612FNG, and stop both motors within 100 ms when an obstacle is detected closer than 15 cm. | Measure PWM frequency and duty cycle on an oscilloscope; with the motors installed, drive toward an obstacle and measure the stopping distance and reaction time. | Sprint #2        |
| SRS-04 | The software shall sweep the servo-mounted ToF sensor across 180° in steps of no more than 10° and draw the detected obstacles as a polar map on the LCD, completing one sweep in under 3 s.                                                        | Place objects at known angles and distances, compare their positions on the LCD map, and time a full sweep.                                                       | Sprint #2        |
| SRS-05 | The software shall receive smartphone driving commands over Wi-Fi (ESP32 → UART → STM32) and stop the motors if no valid command is received for 500 ms.                                                                                            | Send commands from the smartphone and check the UART log; disconnect the phone and measure the time until the motors stop.                                        | MVP Demo         |
| SRS-06 | The software shall stop the motors within 50 ms when either downward IR sensor detects a table edge, and when the battery voltage stays below the low-voltage threshold for 1 s.                                                                      | Push the robot toward a protected table edge and lower an adjustable supply below the threshold while logging the response time.                                  | Final Demo       |

These requirements will be validated through repeated functional tests, timing measurements, and demonstrations.

### 6. Hardware Requirements Specification (HRS)

#### 6.1 Definitions, Abbreviations

- **DC:** Direct Current
- **LCD:** Liquid Crystal Display
- **MCU:** Microcontroller Unit

#### 6.2 Functionality

| ID     | Hardware Requirement                                                                                                                                                              | Validation Method                                                                                                                  | Target Milestone |
| ------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------- | ---------------- |
| HRS-01 | The system shall use an STM32F411RE microcontroller running register-level bare-metal C (no HAL), with I²C, SPI, timers, ADC and UART configured directly through registers.     | Review firmware source and show the register configuration of each peripheral used.                                                | Sprint #1        |
| HRS-02 | The VL53L0X distance sensor shall measure obstacles from 5 cm to 100 cm with an error of no more than ±3 cm.                                                                     | Place a flat target at 10, 25, 50, 75 and 100 cm against a tape measure, take 10 readings at each point and report the mean error. | Sprint #1        |
| HRS-03 | The LSM6DSO IMU shall share the I²C bus with the VL53L0X and report tilt angle with an error of no more than ±5° over 0–90°.                                                 | Read both sensors on the same bus without errors; compare IMU tilt to a protractor at 0°, 30°, 60° and 90°.                    | Sprint #1        |
| HRS-04 | The robot shall use two independently controlled TT DC motors driven by a TB6612FNG, powered from a separate motor supply rail sharing a common ground with the logic rail.       | Demonstrate forward, reverse and differential turning; measure the logic rail ripple on an oscilloscope while the motors switch.   | Sprint #2        |
| HRS-05 | The ESP32 Feather shall provide wireless smartphone communication over Wi-Fi and exchange data with the STM32 over UART while the STM32 executes the primary robot control logic. | Demonstrate wireless operation and capture the UART traffic.                                                                       | MVP Demo         |
| HRS-06 | The two downward-facing SparkFun QRE1113 (ROB-09453) IR sensors shall distinguish a table surface from a drop-off of more than 3 cm.                                              | Record ADC values over the table and over the edge, and confirm a clear threshold margin.                                          | Final Demo       |
| HRS-07 | The 8×AA battery pack shall power the robot for at least 45 minutes, and the battery voltage divider shall be measured by the STM32 ADC with an error of no more than ±0.1 V.   | Run a continuous operation test; compare ADC readings against a multimeter.                                                        | Final Demo       |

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
| 8×AA battery holder          | 1         | Existing hardware     | $0              |

These components are treated as available at no additional purchasing cost. The team will confirm actual availability before finalizing the BOM.

#### 7.2 Additional Components

The following represents a list of additional components the project needs.

| Component                           | Quantity  |
| ----------------------------------- | --------- |
| TT DC gear motors                   | 2         |
| TT wheels                           | 2         |
| TB6612FNG motor driver              | 1         |
| SG92R micro servo                   | 1         |
| QRE1113 reflectance sensors         | 2         |
| Passive caster                      | 1         |
| 5V power regulator                  | 1         |
| 6V motor power regulator            | 1         |
| AA batteries                        | 8         |
| Chassis materials                   | As needed |
| Mounting hardware and connectors    | As needed |
| Protection and filtering components | As needed |

[ESE5190 final project BOM spreadsheet](https://docs.google.com/spreadsheets/d/1IB_9Rgr07Buxv94Pj4_AfzhN02QaczzbMY2_OS08bLY/edit?usp=sharing)

### 8. Final Demo Goals

1. **Scanning & Mapping:** The robot sweeps the distance sensor 180° and draws surrounding obstacles on the LCD screen.
2. **Phone Control:** The robot connects to a smartphone over Wi-Fi for wireless steering controls.
3. **LCD Display** Changes in ambient lighting or physical orientation trigger facial expressions and sound responses.
4. **Low Power Protection:** The robot measures battery level and automatically stops the motors when the battery is low.

The final demonstration will take place on a flat indoor surface with sufficient space for robot movement. Edge detection functionality will be tested using a controlled tabletop setup, equipped with physical protection to prevent the robot from accidentally falling off. All major functions will be demonstrated using the same integrated firmware.

### 9. Sprint Planning

| Milestone  | Planned functionality                                              | Distribution of work                                                                  |
| ---------- | ------------------------------------------------------------------ | ------------------------------------------------------------------------------------- |
| Sprint #1  | Build chassis, test motor movement, read distance sensor.          | Hardware: Frame & motor setup. Software: Motor PWM & sensor driver.                   |
| Sprint #2  | Set up LCD screen graphics, create phone control page over Wi-Fi.  | Hardware: Wiring & power regulation. Software: LCD display & WebSockets.              |
| MVP Demo   | Basic driving via phone control with working obstacle detection.   | Team: System integration & driving tests.                                             |
| Final Demo | Full autonomous navigation, real-time map drawing, polished frame. | Hardware: Chassis cleanup & wire management. Software: Code optimization & bug fixes. |

**Distribution of work**

| Team Role | Main Responsibilities                                                             |
| --------- | --------------------------------------------------------------------------------- |
| Member 1  | STM32 firmware architecture, timers, PWM, motor control                           |
| Member 2  | Sensor integration, I²C, ADC, obstacle avoidance, safety                         |
| Member 3  | Wireless communication, LCD, interaction design, power and mechanical integration |

All team members will participate in debugging, testing, integration, and final documentation/demonstration to ensure a common understanding of the complete system.

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Progress over the past week

This week, we focused on the sensing and user interface modules that can be developed before the remaining drive system parts arrive. We connected the STM32 development board to the ToF sensor, IMU, and LCD on a breadboard. The current prototype reads distance information, detects changes in orientation, and displays distance and facial responses on the LCD, as described in our initial tests. We had to adapt to the components we had available and make adjustments accordingly. This change let us demonstrate the distance and tilt display while we waited for drive components.

The two figures document the physical wiring, the connected peripherals, and the LCD output. The display shows different distance readings and facial states in the two examples.

The photos and video record visible changes in the display. The verification table lists the measurements still needed.

![Breadboard wiring and the first LCD distance and face state](Image1.jpeg)

*Figure 1. STM32, ToF, IMU, and LCD bench prototype.*

![LCD and IMU in a second orientation](Image2.jpeg)

*Figure 2. The STM32, ToF, IMU, and LCD bench prototype at a different IMU orientation.*

[Demonstration video](https://drive.google.com/file/d/1hqpCCGZn7K5_4ifU-jRnI5NwBly1ClRN/view?usp=sharing)

The firmware is in the [`nexi/`](nexi/) folder: an STM32CubeIDE Empty project written in register-level C with no HAL. The LCD driver and graphics library are ported from our Lab 4 code, and the IMU interface follows our Lab 3 code.

**I²C debugging**

Both sensors initially failed to initialise. After confirming that the wiring was correct, we found a bug in our I²C read routine: it waited for an idle bus before the repeated START. We fixed the bug, and both sensors now work on the shared bus.

#### SRS and HRS verification

| ID     | Status                        | Evidence and remaining measurements                                                                                                                                                    |
| ------ | ----------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | Verified by source review     | [Board pin map](nexi/Inc/board.h) and [STM32 source](nexi/Src/) show direct register configuration for I²C, SPI, timers, ADC, and UART on the STM32F411RE.                              |
| HRS-02 | Distance sensing demonstrated | The LCD reading follows a moving target. Record repeated readings at measured distances across 5–100 cm, including the 5 cm endpoint, and report the errors against the ±3 cm limit. |
| HRS-03 | Shared I²C bus demonstrated  | Both sensors worked on I2C1 in this setup, and the LCD face changed with tilt. Record measurements against a protractor at 0°, 30°, 60°, and 90° to assess the ±5° limit.        |
| SRS-01 | Live updates demonstrated     | Figures 1–2 and the video show changes in displayed distance. With valid ToF readings, capture successive LCD-update edges at PC9 and report the maximum interval against 100 ms.     |
| SRS-02 | Tilt response demonstrated    | The LCD changes expression when the board is tilted. Record separate light and tilt tests and measure event-to-display latency against 200 ms.                                         |

### Overall status of the project

Currently, the project involves implementing distance measurement for obstacle detection using the ToF sensor. The robot's tilt is also detected using an IMU. We also configured the LCD screen for NEXI's facial expressions according to the distance and IMU measurements.

For the final product, we want NEXI to be able to move freely and autonomously, avoiding obstacles, and we want it to be interactive through facial expressions. This week's implementation establishes the sensing and interaction foundation for these goals. Autonomous movement and obstacle avoidance will be integrated in later development stages.

We had to adjust our work organization for this week due to not having certain parts or components on hand, as they have not yet arrived. For the next sprint, we will program and test the motors once the motor driver arrives.

#### Hardware and integration

The STM32, ToF sensor, IMU, and LCD have been connected and tested together on a breadboard. The motor driver had not arrived during this sprint, so wheel movement, autonomous driving, and complete power integration have not yet been tested.

Although this delayed our original motor-control milestone, it allowed us to focus on the sensing and interaction components. These modules will be reused when integrating the driving system during the next sprint.

### Plans for next week

Our next sprint will mostly focus on getting NEXI to move. Using a motor driver and two motors, one for each wheel, we will work on controlling the robot's movement. Additionally, we will establish UART serial communication between the ESP32 and STM32 boards so NEXI can be controlled wirelessly via the Blynk app.

The workload will be divided among the team members as follows: one will work with the ESP32 and STM32 serial interface, one will work with motor control, and one will continue working with the main code, improving it and adding the additional features planned for our system.

These tasks should take about one week. Our goal is to have the basic driving and wireless control functions ready for the MVP demonstration. The system does not need to be fully polished yet, but it should demonstrate NEXI's core functionality.

#### Task breakdown and definition of done

| Task                            | Assigned Team Member                             | Estimated Time | Definition of Done                                                                                                                     |
| ------------------------------- | ------------------------------------------------ | -------------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| Motor driver and motor control  | Member 1 (STM32 and motor control)               | 5–7 hours     | Both motors can be controlled independently, demonstrating forward, reverse, and turning movements through STM32 PWM and GPIO signals. |
| ESP32–STM32 UART communication | Member 3 (Wireless interface)                    | 4–6 hours     | Driving commands sent from the smartphone are successfully received by the STM32 through UART.                                         |
| Sensor and LCD integration      | Member 2 (Sensor integration), with team support | 5–8 hours     | Existing distance and orientation sensing continues to work when motor control is added, without unexpected system resets.             |
| Testing and documentation       | All team members                                 | 2–3 hours     | Updated README includes hardware photos, demonstration results, and relevant SRS/HRS verification evidence.                            |

#### Potential risks and adjustments

The motor-control tasks depend on the arrival of the motor driver. If the remaining parts are delayed, we will continue developing and testing the UART communication and firmware modules using available hardware.

Our priority for the next sprint is to integrate the existing sensing system with basic motor movement and wireless control, preparing the robot for the MVP demonstration on November 20.

## Sprint Review #2

### Progress over the past week

Over the past week, we focused on developing motor control and ESP32 and STM32 UART communication, as well as implementing two IR sensors to distinguish between a table surface and a drop-off.

We tested two TT motors through the TB6612FNG by sending commands to the STM32 terminal. The tests covered forward, reverse, differential turns, and different PWM commands for the left and right motors. The first ESP32–STM32 UART test used LEDs to show that the STM32 received button input from the Blynk app. We then flashed an integrated STM32 prototype with a separate UART for the Feather and a USB serial console for diagnostics. The integrated bench build uses `nexi/Src/esp_link.c` for the STM32 link and [`NEXI_Blynk_Bridge/NEXI_Blynk_Bridge.ino`](NEXI_Blynk_Bridge/NEXI_Blynk_Bridge.ino) for the Feather.

During manual motor testing, PuTTY recorded `MOTOR,DRIVE,L=40,R=0,timeout=3000 ms` followed by a `manual-command-timeout` stop message. The console also gained `rate on` and `rate off` controls for periodic output during interactive tests.

The two downward-facing QRE1113 sensors were tested separately. The STM32 ADC readings changed when the sensors moved from above the tabletop to over the edge.

![ESP32 and STM32 UART and Blynk test](Image3.jpeg)

*Figure 3. STM32–ESP32 UART and Blynk bench setup.*

![Breadboard with STM32, LCD, ESP32 Feather, and an IR sensor](Image4.jpeg)

*Figure 4. Breadboard prototype with the STM32, LCD, ESP32 Feather, and an IR sensor.*

![TB6612FNG and TT motors mounted on the test chassis](Image5.jpeg)

*Figure 5. TB6612FNG, TT motors, and chassis during motor tests.*

![QRE1113 tabletop and edge bench test](Image6.jpeg)

*Figure 6. QRE1113 tabletop and edge bench test.*

[Demonstration video](https://drive.google.com/file/d/1aa-ACcj9RK0w1FjGm46lf9bscg3Jp9vo/view?usp=sharing)

#### SRS and HRS verification

| ID     | Status                                                | Evidence and remaining measurements                                                                                                                                                                                                                                                                                                      |
| ------ | ----------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-04 | Independent motor motion demonstrated                 | The terminal tests and Figure 5 cover forward, reverse, and differential turning. Document the motor and logic supply wiring and measure logic-rail ripple while the motors switch.                                                                                                                                                      |
| HRS-05 | Phone-to-STM32 UART path demonstrated                 | The LED test and STM32 logs show that Blynk input reaches the STM32. Capture the UART traffic on the integrated setup and show the application running on the STM32.                                                                                                                                                                     |
| HRS-06 | Table and edge response demonstrated                  | ADC readings differed over the tabletop and edge in the bench test. Record the values for each sensor, the drop-off height, and the margin to the chosen threshold.                                                                                                                                                                      |
| SRS-03 | PWM and invalid-ToF guard demonstrated in bench tests | Different left/right commands produced visibly different wheel speeds. The boot log reported a configured frequency of 20 kHz. The integrated run showed the invalid-ToF guard. Measure frequency and duty-cycle steps at PA6/PA7, then measure the stop latency with a valid target moving inside 15 cm against the 100 ms requirement. |
| SRS-04 | Validation pending                                    | Set up the servo sweep and LCD polar map. Record the sweep angle, step size, elapsed time, and plotted locations of targets at known angles and distances.                                                                                                                                                                               |
| SRS-05 | Wireless commands received                            | The STM32 decoded the four directions and STOP. Firmware is configured to brake 500 ms after the last valid motion command. Record the final received command and the brake transition during a separate loss-of-link test with the motors running.                                                                                      |

### Overall status of the project

The sensing and LCD setup, independent motor drive, and Blynk command link have bench evidence. Table-edge sensing has a separate ADC test. The immediate integration task is to run the ToF sensor and both motors on the same build, under live wireless control, and record a valid obstacle stop. Autonomous driving, the servo scan and polar map, and the table-edge motor stop still need an integrated test.

The motor driver and TT motors arrived after Sprint 1. At the close of Sprint 2, the power bank was still on order. The Blynk app is the current phone interface. The 8×AA supply in the proposal and HRS-07 remains the original requirement. The team is evaluating the power bank and will document the final supply and updated runtime and voltage-sensing tests once the design is confirmed.

### Plans for next week

For the remaining days before the MVP demo, we will need to compile the main code for Nexi's autonomous and manual controls, as well as assemble the hardware in a single STM32, since some testing has been done separately. We are also still waiting for the power bank that we ordered to arrive so that we can integrate the power management system.

We foresee that putting everything together will take around eight hours, and we will work together as a team to achieve this goal.

#### Task breakdown and definition of done

| Task                                                 | Assigned Team Member                                  | Estimated Time | Definition of Done                                                                                                       |
| ---------------------------------------------------- | ----------------------------------------------------- | -------------- | ------------------------------------------------------------------------------------------------------------------------ |
| Firmware integration (manual and autonomous control) | Member 1 (STM32 and motor control)                    | 2–3 hours     | One firmware build runs Blynk driving, motor control, and the obstacle and edge safety stops together on the same STM32. |
| Sensor integration on the robot                      | Member 2 (Sensor integration)                         | 2 hours        | The ToF, IMU, and IR edge sensors are mounted on the robot and still report correct readings while the motors run.       |
| Hardware assembly and power management               | Member 3 (Wireless, power and mechanical integration) | 2–3 hours     | All modules are wired to a single STM32 on the chassis, and the robot runs from the power bank without the USB cable.    |
| Testing and documentation                            | All team members                                      | 1 hour         | The robot is tested on a protected table for the MVP demo, and the README is updated with results.                       |

## MVP Demo

We presented the NEXI prototype to the teaching team on Nov 25, 2026. At this stage, we focused on integrating wireless control, motor operation, sensor feedback, and LCD interaction into a single system. This section summarizes our implementation, demonstrated functionality, available validation evidence, and remaining work.

**MVP Presentation:** [NEXI MVP Demo Slides](https://docs.google.com/presentation/d/1z3UZ9gkLTNL1tsoTDvGMLj2Ohu9DHU14EqbH2BkZUmA/edit)

Supporting hardware photos and demonstration videos are available in [Sprint Review #1](#sprint-review-1) and [Sprint Review #2](#sprint-review-2).

### 1. System Block Diagram and Hardware Implementation

![NEXI MVP System Block Diagram](block_diagram_MVP.png)

NEXI uses an STM32F411RE as its main controller, while an ESP32 Feather provides WiFi communication with the Blynk smartphone application. The STM32 handles sensor acquisition, motor control, safety checks, and LCD updates.

The system consists of three main subsystems:

- **Sensing:** A VL53L0X ToF sensor measures distance, an LSM6DSO IMU detects tilt, and two analog IR sensors detect table edges. A photoresistor measures ambient light.
- **Mobility:** A TB6612FNG motor driver independently controls two TT DC motors using PWM and GPIO signals.
- **Interaction:** An ST7735R LCD displays distance readings and facial expressions based on sensor inputs.

| Interface          | Hardware and Function                                                                                                                                                                                               |
| ------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| I²C1 (PB8/PB9)    | Shared communication with VL53L0X and LSM6DSO                                                                                                                                                                       |
| SPI2               | ST7735R LCD communication                                                                                                                                                                                           |
| ADC1               | Photoresistor and two IR edge sensors                                                                                                                                                                               |
| TIM3 PWM (PA6/PA7) | Independent control of two DC motors through TB6612FNG                                                                                                                                                              |
| USART6 (PC6/PC7)   | Bidirectional UART communication with ESP32 at 115200 baud, 8N1. Wired crossed: STM32 PC6 (TX) → Feather RX, Feather TX → STM32 PC7 (RX), with a common GND. Both sides are 3.3 V, so no level shifter is needed. |
| USART2             | Debugging and data logging through the ST-LINK virtual COM port                                                                                                                                                     |

The motor and logic circuits use separate supply paths with a common ground.

### 2. Firmware Implementation and Application Logic

The STM32 firmware is implemented in register-level bare metal C using CMSIS register definitions. The main application is located in [`nexi/Src/main.c`](nexi/Src/main.c).

| Firmware Module                     | Main Function                                                          |
| ----------------------------------- | ---------------------------------------------------------------------- |
| `clock.c`                         | System clock initialization and 1 ms SysTick timing                    |
| `i2c.c`, `vl53l0x.c`, `imu.c` | I²C communication, distance measurement, and tilt detection           |
| `adc.c`, `edge.c`               | Analog sensor acquisition and table-edge detection                     |
| `motor.c`                         | TIM3 PWM generation, motor direction control, and braking              |
| `esp_link.c`                      | USART6 command reception, frame validation, and wireless communication |
| `face.c`, `ST7735.c`            | LCD graphics and sensor-dependent facial expressions                   |

**Application Logic**

After initialization, the STM32 executes a super loop with periodic tasks:

- IR edge detection: every 5 ms
- IMU and ambient-light sampling: every 20 ms
- ToF ranging: configured for every 50 ms
- LCD distance updates: every 100 ms
- Wireless command processing and motor safety checks: continuously within the main loop

SysTick provides the millisecond time base, and interrupts support UART reception and command timeout handling.

**Wireless and Motor Control**

The ESP32 receives Blynk commands and forwards them to the STM32 through four-byte UART frames:

`A5 5A CMD (CMD XOR FF)`

The Blynk interface provides:

- V0–V3: Forward, Reverse, Left, and Right
- V4: Stop
- V5: Speed selection (60% / 80% PWM)
- V6: Manual / Auto mode selection

While a direction button is held, the ESP32 transmits a keepalive approximately every 100 ms. The STM32 applies a 500 ms timeout to active wireless manual commands.

In Manual mode, the robot follows smartphone driving commands. In Auto mode, `auto_drive_tick()` runs a small obstacle- and edge-avoidance state machine, with the duty cycle capped at 60%:

| Phase  | Behavior                                                                                                                                                                                                                                                                                              |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Cruise | Drive forward at the selected speed.                                                                                                                                                                                                                                                                  |
| Brake  | On a table edge or an obstacle closer than 15 cm, stop for 100 ms.                                                                                                                                                                                                                                    |
| Backup | Reverse for 350 ms. Reversing is allowed only inside this window.                                                                                                                                                                                                                                     |
| Turn   | Spin in place for 500 ms, away from the side that saw the edge (left edge → turn right, right edge → turn left). Obstacle-only stops turn right. If either sensor is still over the edge after backing up, skip the turn and wait.                                                                  |
| Wait   | Once both IR sensors see the table and the ToF reads at least 18 cm, cruise again. If the obstacle is still closer than 18 cm after 300 ms, turn again in place (no extra backup, since there are no rear sensors). If a sensor is still over an edge, stay stopped until the robot is moved by hand. |

Any invalid or stale ToF or IMU sample (older than 150 ms), or a tilt above 30°, stops the motors and puts Auto mode into Wait. Auto motor commands also expire after 150 ms if the loop stops refreshing them. Map-based navigation with the servo scan is not yet implemented.

**Safety Logic**

Before executing a motor command, `drive_motor()` calls `motor_block_reason()` to check sensor conditions. `motor_safety_tick()` also monitors active movement.

The current safety checks include:

- Forward obstacle detection using ToF (stop below 15 cm, release above 18 cm)
- IMU tilt detection (30° threshold, 25° release)
- Table-edge detection using two IR sensors (edge above ADC 4000 of 4095, table again below 3800)
- Stale-data checks: ToF and IMU samples older than 150 ms block Auto motion
- Command timeouts: 500 ms for wireless manual commands, 3 s for USB console commands, 150 ms for Auto mode

`MOTOR_BENCH_MODE` is set to 0 in the checked-in firmware, enabling these sensor safety checks.

### 3. MVP Demonstration

During MVP preparation and checkoff, we focused on demonstrating the integrated system and its core functionality.

| Demonstration                | Method and Available Evidence                                                                                                                   |
| ---------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| Distance measurement and LCD | Move an obstacle in front of the ToF sensor and observe distance updates on the LCD. Sprint 1 Figures 1–2 and video document this behavior.    |
| Facial expressions           | Tilt the robot or change ambient lighting to trigger LCD expression changes.                                                                    |
| Table-edge detection         | Move each IR sensor between a tabletop and an edge, then observe the ADC values and edge status in PuTTY. Sprint 2 Figure 6 documents the test. |
| Motor control                | Use PuTTY or Blynk to demonstrate forward, reverse, turning, and stopping. Sprint 2 Figure 5 documents motor testing.                           |
| Wireless control             | Use Blynk buttons to send movement, speed, and mode commands through ESP32 to STM32. Sprint 2 Figure 3 and video document the wireless setup.   |
| Auto mode                    | Switch to Auto through Blynk and show the robot braking, backing up and turning away from an obstacle or table edge in a protected test setup.  |

The STM32 debug terminal provides additional evidence through commands such as `scan`, `stat`, `edge`, `motor stat`, `log on`, and `rate on`.

### 4. SRS Verification

The following table summarizes the SRS functionality evaluated at the MVP stage. Configured timing values are distinguished from measured results.

| ID               | Requirement                                                                      | Verification Method and Current Status                                                                                                                                                                                                        |
| ---------------- | -------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **SRS-01** | Update ToF distance on the LCD at least every 100 ms                             | Implemented. Continuous ToF ranging and LCD updates are configured for 50 ms and 100 ms respectively. Actual update rates can be checked using `rate on` in PuTTY.                                                                          |
| **SRS-02** | Change LCD expressions within 200 ms after a light or tilt event                 | Function demonstrated. Tilt and light changes trigger expressions. The firmware prints `EVT` and `FACE` messages, including `latency=... ms`, allowing response latency to be checked in the terminal.                                  |
| **SRS-03** | Generate independent 20 kHz PWM signals and stop for obstacles closer than 15 cm | Implemented; quantitative verification ongoing. Motor behavior has been demonstrated. PWM frequency can be measured on PA6/PA7, while `TOF` and `MOTOR,STOP` timestamps in the terminal can be used to examine software stopping latency. |
| **SRS-05** | Receive smartphone commands and stop after 500 ms without valid commands         | Wireless control demonstrated. The STM32 implements a 500 ms command timeout. `WIRELESS` and `MOTOR,STOP` terminal logs can be used to check command reception and timeout behavior.                                                      |
| **SRS-06** | Stop motor movement within 50 ms when a table edge is detected                   | Edge sensing and safety logic implemented. ADC readings and edge events are displayed in the terminal. `EVT` and motor stop timestamps can be compared to evaluate response latency.                                                        |

Terminal timestamps provide evidence of firmware response timing. Precise physical stopping time and timing limits still require corresponding measured results.

### 5. HRS Verification

| ID               | Requirement                                                                      | Verification Method and Current Status                                                                                                                                             |
| ---------------- | -------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **HRS-01** | STM32F411RE running register-level bare metal C                                  | Implemented. Peripheral configuration can be reviewed directly in the STM32 source code.                                                                                           |
| **HRS-02** | VL53L0X measures 5–100 cm with ±3 cm accuracy                                  | Distance measurement demonstrated. Live readings are visible on the LCD and terminal. Calibrated measurements at known distances are still needed to confirm accuracy.             |
| **HRS-03** | LSM6DSO and ToF share I²C; tilt accuracy within ±5°                           | Shared I²C operation demonstrated. `scan` detects the devices, and `stat` reports tilt. Comparison against reference angles is needed for quantitative accuracy verification. |
| **HRS-04** | Two independently driven TT DC motors using TB6612FNG                            | Functional operation demonstrated. Separate motor commands produce forward, reverse, and differential turning. PWM and supply behavior can be evaluated using an oscilloscope.     |
| **HRS-05** | ESP32 provides WiFi communication while STM32 executes application logic         | Demonstrated. Smartphone commands are transmitted over UART and processed by the STM32. Communication is observable through Blynk and terminal logs.                               |
| **HRS-06** | Two analog IR sensors distinguish the tabletop from a drop off greater than 3 cm | Qualitative detection demonstrated. Both sensors show different ADC readings over a surface and beyond an edge. Detection margins and drop height require further measurement.     |

### 6. Remaining Elements Before the Final Demo

The main remaining tasks are:

- Improve the mechanical enclosure (currently a repurposed tissue box, since 3D printing was not available), add cut-outs and mounts for the LCD, ToF sensor and IR sensors, and tidy the cable management.
- Refine the integrated system for reliable operation while both motors are running.
- Complete quantitative validation of sensor accuracy, PWM signals, safety response latency, and wireless timeout behavior.
- Integrate a power bank to provide portable power for the entire robot, allowing NEXI to operate without external USB connections.

We will continue documenting results through terminal logs, oscilloscope measurements, and demonstration videos.

### 7. Riskiest Remaining Issue and De-risking Plan

**Main Risk: Full-System Integration and Reliability**

The largest remaining challenge is maintaining stable operation when the motors, sensors, wireless interface, and LCD are active together. Motor switching and mechanical loading may affect supply stability and sensor communication.

**De-risking Plan:**

1. Compare the PWM signals, motor supply voltages, and wheel behavior under similar loading conditions.
2. Monitor ToF, IMU, and IR readings while both motors operate.
3. Use timestamped terminal logs to examine obstacle-stop, edge-stop, and wireless timeout latency.
4. Repeat system-level tests in a protected environment and investigate wireless disconnection behavior.

These tests will help identify remaining integration issues before the final demonstration.

### 8. Questions for the Teaching Team

1. Are timestamped UART terminal logs sufficient to document software response latency, or should we also provide oscilloscope measurements of the motor PWM transitions?
2. What additional validation would you recommend for reliable motor operation and wireless-disconnection safety?
3. For the final demonstration, should we prioritize more advanced autonomous behavior or further improve the reliability and quantitative validation of the current system?

## Final Report

[Visit the NEXI project website](https://upenn-embedded.github.io/final-project-t18/)

### 1. Videos

- [General functionality (Demo)](https://drive.google.com/file/d/1V6a49H3zdtaqTIGLdWkYuzAlDnuJ7QMd/view?usp=sharing): phone control, Auto mode, obstacle and edge avoidance
- [IR functionality](https://drive.google.com/file/d/1k-goR9WnvfqQallJFg-f5vGsIXIMH3uV/view?usp=sharing): Edge detection
- [IMU functionality](https://drive.google.com/file/d/16EWpB_-cWzklqKfyWm_pgLIdERBI7c8D/view?usp=sharing): Tilt response
- [ToF and distance readings](https://drive.google.com/file/d/1XVlxjJ3mYqbUiLzGSWq32W3P2WBvRR4f/view?usp=sharing): ToF distance readings reported in LCD screen

### 2. Images

![NEXI happy face](Image7.jpeg)

*Figure 7. Happy face (object 15–40 cm away).*

![NEXI normal face](Image8.jpeg)

*Figure 8. Normal face.*

![NEXI dizzy face](Image9.jpeg)

*Figure 9. Dizzy face (tilt > 30°).*

![NEXI interior](Image10.jpeg)

*Figure 10. Interior view: STM32 Nucleo, ESP32 Feather, TB6612FNG and breadboard wiring inside the body.*

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                      | Validation Outcome                                                                                                                            |
| ------ | -------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | Update the ToF distance on the LCD at least every 100 ms.                        | Confirmed. ToF ranging period set to 50 ms and LCD update period to 100 ms. The LCD follows a moving target in the video (ToF video).         |
| SRS-02 | Change the face within 200 ms when tilt exceeds 30°.                            | Confirmed. IMU sampled every 20 ms; tilt threshold set to 30° (release at 25°). Tilting shows the Dizzy face (Figure 9, IMU video).         |
| SRS-03 | Two independent 20 kHz PWM channels; stop when an obstacle is closer than 15 cm. | Confirmed. TIM3 CH1/CH2 set to 20 kHz. Obstacle stop at 15 cm, resume above 18 cm (demo video).                                               |
| SRS-04 | Receive phone commands over Wi-Fi and stop if no command for 500 ms.             | Confirmed. ESP32 keepalive every 100 ms; STM32 command timeout set to 500 ms. Releasing the button stops the motors (demo video).             |
| SRS-05 | Stop the motors when either IR sensor detects a table edge.                      | Confirmed. IR sensors sampled every 5 ms; the robot stops at the edge, then backs up for 350 ms and turns for 500 ms in Auto mode (IR video). |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                  | Validation Outcome                                                                                                                              |
| ------ | ---------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | STM32F411RE in register-level bare-metal C (no HAL).                         | Confirmed by source review ([`nexi/Src`](nexi/Src), [`board.h`](nexi/Inc/board.h)). System clock 100 MHz.                                     |
| HRS-02 | VL53L0X measures obstacle distance.                                          | Confirmed. Ranging every 50 ms; readings under 20 cm with weak signal are rejected as stray echoes. Live distance shown on the LCD (ToF video). |
| HRS-03 | LSM6DSO shares I²C with the VL53L0X and reports tilt.                       | Confirmed. Both on I2C1 at 100 kHz; `scan` finds both devices and `stat` reports tilt.                                                      |
| HRS-04 | Two TT motors driven independently by a TB6612FNG, common ground with logic. | Confirmed. 20 kHz PWM per wheel; left:right duty 50:40 (low speed) to drive straight (Figure 11).                                               |
| HRS-05 | ESP32 provides Wi-Fi control and talks to the STM32 over UART.               | Confirmed. USART6 at 115200 baud, 8N1, 4-byte frame `A5 5A CMD ~CMD`.                                                                         |
| HRS-06 | Two QRE1113 IR sensors tell the table from a drop-off.                       | Confirmed. Edge threshold set to ADC 4000 of 4095 (table again below 3800).                                                                     |
| HRS-07 | Robot runs untethered from a battery source.                                 | Confirmed. USB power bank with capacitors; supply voltages checked with a multimeter.                                                           |

![Frequency and PWM Duty Cycle Reading](pwmDC.png)

*Figure 11. Oscilloscope reading of 20kHz frequency PWM and 50% Duty Cycle for one motor*

### 4. Conclusion

NEXI successfully integrates smartphone control, sensor-based LCD expressions, and basic autonomous obstacle and edge avoidance into one embedded system. The STM32 handles sensing, motor control, and safety checks, while the ESP32 provides wireless communication through Blynk. These core functions were demonstrated during our final project testing.

**Design changes:** We used a repurposed tissue box, and a paper box afterwards, for the enclosure instead of a 3D-printed chassis, replaced the originally planned IR sensors with QRE1113 modules, and adopted a USB power bank instead of an 8×AA battery pack. We also adjusted the motor PWM ratio to compensate for the difference in wheel speeds. While working on the project, we also decided not to mount the ToF on a servo motor. We did this to save time.

**Lessons learned:** System integration was the most challenging part of the project. We encountered I²C communication problems, unreliable connections after changing the enclosure, occasional invalid ToF readings, and unequal motor speeds. Debugging each subsystem separately and using terminal logs helped us identify these issues. We also learned the importance of checking sensor validity and command timeouts before allowing motor movement.

**What we would do differently:** We would finalize the mechanical design and power distribution earlier and perform quantitative validation throughout development. With more time, we would add wheel-speed feedback, improve autonomous navigation, and further test the reliability of the integrated system. Additionally, positioning the motors at the front of the chassis and the caster wheel at the rear would have enhanced NEXI's mobility.

In the future, NEXI can be improved by including a servo motor for the ToF sensor, interactive LEDs, and a buzzer for sound effects. It can also have a 3D-printed casing. With further testing and debugging, the system can become more reliable and fully act as an interactive companion.

## Appendix — Firmware and external libraries

### STM32 platform and lab reuse

The STM32 device headers and CMSIS provide register definitions and Cortex-M intrinsics. The project startup file installs the interrupt vector table and initializes C memory before application code runs. The board's application drivers configure registers directly. The LCD driver and graphics reuse Lab 4 work, and the IMU interface follows Lab 3. LCD command and pixel bytes travel over SPI2. IMU register reads use the shared I2C1 bus.

### VL53L0X ranging driver

The STM32 [`vl53l0x.c`](nexi/Src/vl53l0x.c) header credits Pololu's register-level implementation of the ST ranging API for the initialization sequence, tuning table, and timing-budget calculation. The local C driver uses the STM32 I²C driver for register writes and combined reads. A combined read sends the register address, issues a repeated START, and reads the result bytes. The ranging driver configures the sensor, starts continuous measurements, checks the measurement-ready flag, then reads range status and distance and clears the interrupt. [Pololu VL53L0X Arduino library](https://github.com/pololu/vl53l0x-arduino)

### ESP32 Wi-Fi and Blynk bridge

The ESP32 Arduino Wi-Fi library associates the Feather with a network in station mode. The Blynk ESP32 SSL adapter supplies the TLS transport to Blynk Cloud. The protocol layer authenticates with a device token and processes incoming messages using a five-byte header with a type, message ID, and length or response status. The API layer dispatches virtual-pin writes to the app button callbacks. The Feather translates those callbacks into UART messages for direction and STOP and logs returned status bytes for diagnostics. The STM32 handles motion decisions, PWM, sensing, and interlocks.

The prototype UART frame is four bytes, `0xA5 0x5A CMD (CMD XOR 0xFF)`. The first two bytes are the sync pattern. The STM32 parser checks the command number and complement before handing a valid command to the application. The UART connection uses 115200 baud, 8 data bits, no parity, and one stop bit. [Blynk Arduino library](https://github.com/Blynk-Technologies/blynk-library) · [Arduino-ESP32 core](https://github.com/espressif/arduino-esp32)

## References

- [STMicroelectronics STM32F411 documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f411/documentation.html)
- [VL53L0X product documentation](https://www.st.com/en/imaging-and-photonics-solutions/vl53l0x.html)
- [LSM6DSO product documentation](https://www.st.com/en/mems-and-sensors/lsm6dso.html)
- [Toshiba TB6612FNG product documentation](https://toshiba.semicon-storage.com/us/semiconductor/product/motor-driver-ics/brushed-dc-motor-driver-ics/detail.TB6612FNG.html)
