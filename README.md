# Final Project

**Team number** t18

**Team name** 404 Not Found

| Team Member Name | Email Address |
| ------------------------ | --------------------------------- |
| Saumari Negron-Santos | snegrons@engineering.upenn.edu |
| Chuanxiang Xu | shanexu@engineering.upenn.edu |
| Yingbo Leng | ybleng@engineering.upenn.edu |

**GitHub repository** [upenn-embedded/final-project-t18](https://github.com/upenn-embedded/final-project-t18)

**GitHub Pages** Pending final report publication.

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

| Hardware | Communication Interface | Function |
| ----------------------- | ----------------------- | ------------------------------ |
| STM32F411RE | Main MCU | System control |
| ESP32 Feather | GPIO / UART | Smartphone communication |
| VL53L0X | I²C | Obstacle detection |
| LSM6DSO | I²C | Motion and orientation sensing |
| ST7735R LCD | SPI | Facial expressions |
| Photoresistor | ADC | Ambient light sensing |
| IR reflectance sensors | ADC | Table-edge detection |
| Joystick | ADC / GPIO | Local control |
| TB6612FNG | PWM / GPIO | Dual-motor control |
| SG92R servo | PWM | Distance sensor scanning |
| Buzzer | Timer / GPIO | Audio feedback |
| LEDs | GPIO / PWM | Status indication |
| Battery voltage monitor | ADC | Power monitoring |

The final GPIO and peripheral assignments will be determined after checking STM32 pin multiplexing and timer-channel availability.

#### 3.3 Power Distribution

NEXI will use an 8×AA battery pack with separate regulated power paths for the control electronics and motors. The final supply voltages will be determined based on the requirements of the selected development boards and peripheral devices.

![Proposal power distribution diagram](power_management.png)

The logic and motor circuits will share a common ground. Decoupling capacitors and power filtering will be used to reduce voltage fluctuations caused by motor switching.

The system will also monitor battery voltage through the STM32's ADC and implement software-based low-voltage protection to prevent unstable operation.

#### 3.4 Firmware Architecture

The STM32F411RE firmware will be written in bare-metal C, with peripheral configuration performed directly through registers.

The firmware will consist of the following:

| Module | Responsibility |
| ----------------------- | ------------------------------------------------------ |
| System Manager | System initialization and scheduling |
| Motor Controller System | PWM generation and motor direction |
| Sensor Manager | ToF, IMU, ADC acquisition |
| Wireless Interface | Receive commands and transmit status |
| Interaction | LCD expressions, buzzer-emitting sounds, LEDs |
| Safety Manager | Edge detection, tilt protection, communication timeout |
| Power Manager | Battery monitoring and power-related state transitions |

### 4. Design Sketches

#### Front View

![Front-view sketch of NEXI](Front_view_sketch.jpeg)

#### Top/ Internal View

![Top and internal sketch of NEXI](top_view.jpeg)

NEXI will feature a compact two-wheel differential drive chassis with a front-facing LCD for displaying facial expressions. A servo-mounted ToF sensor will scan for obstacles. Two downward-facing IR sensors will detect tabletop edges. The main electronic components will be mounted inside the chassis, as shown in the figure above. 3D printing may be needed to do Nexi’s body and chassis.

### 5. Software Requirements Specification (SRS)

#### 5.1 Definitions, Abbreviations

- **ADC:** Analog-to-Digital Converter
- **I2C:** Inter-Integrated Circuit
- **PWM:** Pulse-Width Modulation
- **SPI:** Serial Peripheral Interface
- **ToF:** Time-of-Flight Distance Sensing
- **UART:** Universal Asynchronous Receiver-Transmitter

#### 5.2 Functionality

| ID | Software Requirement | Validation Method | Target Milestone |
| ------ | -------------------- | ----------------- | ---------------- |
| SRS-01 | The software shall read the VL53L0X ToF distance sensor over I²C and update the distance shown on the LCD at least once every 100 ms. | Log the LCD update rate over UART (`RATE` line) and record a video of the LCD while moving an obstacle. | Sprint #1 |
| SRS-02 | The software shall change the LCD facial expression within 200 ms when the ambient light (photoresistor ADC) crosses a calibrated threshold or the IMU detects a tilt greater than 30°. | Cover/uncover the photoresistor and tilt the board while logging event and LCD-update timestamps over UART; record a video of the response. | Sprint #1 |
| SRS-03 | The software shall generate two independent 20 kHz PWM channels (duty cycle adjustable from 0–100% in 1% steps) plus direction/standby signals for the TB6612FNG, and stop both motors within 100 ms when an obstacle is detected closer than 15 cm. | Measure PWM frequency and duty cycle on an oscilloscope; with the motors installed, drive toward an obstacle and measure the stopping distance and reaction time. | Sprint #2 |
| SRS-04 | The software shall sweep the servo-mounted ToF sensor across 180° in steps of no more than 10° and draw the detected obstacles as a polar map on the LCD, completing one sweep in under 3 s. | Place objects at known angles and distances, compare their positions on the LCD map, and time a full sweep. | Sprint #2 |
| SRS-05 | The software shall receive smartphone driving commands over Wi-Fi (ESP32 → UART → STM32) and stop the motors if no valid command is received for 500 ms. | Send commands from the smartphone and check the UART log; disconnect the phone and measure the time until the motors stop. | MVP Demo |
| SRS-06 | The software shall stop the motors within 50 ms when either downward IR sensor detects a table edge, and when the battery voltage stays below the low-voltage threshold for 1 s. | Push the robot toward a protected table edge and lower an adjustable supply below the threshold while logging the response time. | Final Demo |

These requirements will be validated through repeated functional tests, timing measurements, and demonstrations.

### 6. Hardware Requirements Specification (HRS)

#### 6.1 Definitions, Abbreviations

- **DC:** Direct Current
- **LCD:** Liquid Crystal Display
- **MCU:** Microcontroller Unit

#### 6.2 Functionality

| ID | Hardware Requirement | Validation Method | Target Milestone |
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

| Component | Quantity | Source | Additional Cost |
| ----------------------------- | --------- | --------------------- | --------------- |
| STM32F411RE development board | 1 | University laboratory | $0 |
| ESP32 Feather | 1 | Lab 4 | $0 |
| ST7735R LCD | 1 | Lab 4 | $0 |
| VL53L0X ToF sensor | 1 | Existing hardware | $0 |
| LSM6DSO IMU | 1 | Lab 3 | $0 |
| Photoresistor | 1 | Lab 3 | $0 |
| Buzzer | 1 | Previous labs | $0 |
| Joystick | 1 | Lab 4 | $0 |
| LEDs and resistors | As needed | Previous labs | $0 |
| Pushbutton | 1 | Previous labs | $0 |
| Breadboard and jumper wires | As needed | Laboratory | $0 |
| 8×AA battery holder | 1 | Existing hardware | $0 |

These components are treated as available at no additional purchasing cost. The team will confirm actual availability before finalizing the BOM.

#### 7.2 Additional Components

The following represents a list of additional components the project needs.

| Component | Quantity |
| ----------------------------------- | --------- |
| TT DC gear motors | 2 |
| TT wheels | 2 |
| TB6612FNG motor driver | 1 |
| SG92R micro servo | 1 |
| QTR-HD-01A reflectance sensors | 2 |
| Passive caster | 1 |
| 5V power regulator | 1 |
| 6V motor power regulator | 1 |
| AA batteries | 8 |
| Chassis materials | As needed |
| Mounting hardware and connectors | As needed |
| Protection and filtering components | As needed |

[ESE5190 final project BOM spreadsheet](https://docs.google.com/spreadsheets/d/1IB_9Rgr07Buxv94Pj4_AfzhN02QaczzbMY2_OS08bLY/edit?usp=sharing)

### 8. Final Demo Goals

1. **Scanning & Mapping:** The robot sweeps the distance sensor 180° and draws surrounding obstacles on the LCD screen.
2. **Phone Control:** The robot connects to a smartphone over Wi-Fi for wireless steering controls.
3. **LCD Display** Changes in ambient lighting or physical orientation trigger facial expressions and sound responses.
4. **Low Power Protection:** The robot measures battery level and automatically stops the motors when the battery is low.

The final demonstration will take place on a flat indoor surface with sufficient space for robot movement. Edge detection functionality will be tested using a controlled tabletop setup, equipped with physical protection to prevent the robot from accidentally falling off. All major functions will be demonstrated using the same integrated firmware.

### 9. Sprint Planning

| Milestone | Planned functionality | Distribution of work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1 | Build chassis, test motor movement, read distance sensor. | Hardware: Frame & motor setup. Software: Motor PWM & sensor driver. |
| Sprint #2 | Set up LCD screen graphics, create phone control page over Wi-Fi. | Hardware: Wiring & power regulation. Software: LCD display & WebSockets. |
| MVP Demo | Basic driving via phone control with working obstacle detection. | Team: System integration & driving tests. |
| Final Demo | Full autonomous navigation, real-time map drawing, polished frame. | Hardware: Chassis cleanup & wire management. Software: Code optimization & bug fixes. |

**Distribution of work**

| Team Role | Main Responsibilities |
| --------- | --------------------------------------------------------------------------------- |
| Member 1 | STM32 firmware architecture, timers, PWM, motor control |
| Member 2 | Sensor integration, I²C, ADC, obstacle avoidance, safety |
| Member 3 | Wireless communication, LCD, interaction design, power and mechanical integration |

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

| ID | Status | Evidence and remaining measurements |
| --- | --- | --- |
| HRS-01 | Verified by source review | [Board pin map](nexi/Inc/board.h) and [STM32 source](nexi/Src/) show direct register configuration for I²C, SPI, timers, ADC, and UART on the STM32F411RE. |
| HRS-02 | Distance sensing demonstrated | The LCD reading follows a moving target. Record repeated readings at measured distances across 5–100 cm, including the 5 cm endpoint, and report the errors against the ±3 cm limit. |
| HRS-03 | Shared I²C bus demonstrated | Both sensors worked on I2C1 in this setup, and the LCD face changed with tilt. Record measurements against a protractor at 0°, 30°, 60°, and 90° to assess the ±5° limit. |
| SRS-01 | Live updates demonstrated | Figures 1–2 and the video show changes in displayed distance. With valid ToF readings, capture successive LCD-update edges at PC9 and report the maximum interval against 100 ms. |
| SRS-02 | Tilt response demonstrated | The LCD changes expression when the board is tilted. Record separate light and tilt tests and measure event-to-display latency against 200 ms. |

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

| Task | Assigned Team Member | Estimated Time | Definition of Done |
| --- | --- | --- | --- |
| Motor driver and motor control | Member 1 (STM32 and motor control) | 5–7 hours | Both motors can be controlled independently, demonstrating forward, reverse, and turning movements through STM32 PWM and GPIO signals. |
| ESP32–STM32 UART communication | Member 3 (Wireless interface) | 4–6 hours | Driving commands sent from the smartphone are successfully received by the STM32 through UART. |
| Sensor and LCD integration | Member 2 (Sensor integration), with team support | 5–8 hours | Existing distance and orientation sensing continues to work when motor control is added, without unexpected system resets. |
| Testing and documentation | All team members | 2–3 hours | Updated README includes hardware photos, demonstration results, and relevant SRS/HRS verification evidence. |

#### Potential risks and adjustments

The motor-control tasks depend on the arrival of the motor driver. If the remaining parts are delayed, we will continue developing and testing the UART communication and firmware modules using available hardware.

Our priority for the next sprint is to integrate the existing sensing system with basic motor movement and wireless control, preparing the robot for the MVP demonstration on November 20.

## Sprint Review #2

### Progress over the past week

Over the past week, we focused on developing motor control and ESP32 and STM32 UART communication, as well as implementing two IR sensors to distinguish between a table surface and a drop-off.

We tested two TT motors through the TB6612FNG by sending commands to the STM32 terminal. The tests covered forward, reverse, differential turns, and different PWM commands for the left and right motors. The first ESP32–STM32 UART test used LEDs to show that the STM32 received button input from the Blynk app. We then flashed an integrated STM32 prototype with a separate UART for the Feather and a USB serial console for diagnostics. The integrated bench build uses `nexi/Src/esp_link.c` for the STM32 link and `esp32/NEXI_Blynk_Bridge/NEXI_Blynk_Bridge.ino` for the Feather.

During manual motor testing, PuTTY recorded `MOTOR,DRIVE,L=40,R=0,timeout=3000 ms` followed by a `manual-command-timeout` stop message. The console also gained `rate on` and `rate off` controls for periodic output during interactive tests.

The two downward-facing QTR-HD-01A sensors were tested separately. The STM32 ADC readings changed when the sensors moved from above the tabletop to over the edge.

![ESP32 and STM32 UART and Blynk test](Image3.jpeg)

*Figure 3. STM32–ESP32 UART and Blynk bench setup.*

![Breadboard with STM32, LCD, ESP32 Feather, and an IR sensor](Image4.jpeg)

*Figure 4. Breadboard prototype with the STM32, LCD, ESP32 Feather, and an IR sensor.*

![TB6612FNG and TT motors mounted on the test chassis](Image5.jpeg)

*Figure 5. TB6612FNG, TT motors, and chassis during motor tests.*

![QTR-HD-01A tabletop and edge bench test](Image6.jpeg)

*Figure 6. QTR-HD-01A tabletop and edge bench test.*

[Demonstration video](https://drive.google.com/file/d/1aa-ACcj9RK0w1FjGm46lf9bscg3Jp9vo/view?usp=sharing)


#### SRS and HRS verification

| ID | Status | Evidence and remaining measurements |
| --- | --- | --- |
| HRS-04 | Independent motor motion demonstrated | The terminal tests and Figure 5 cover forward, reverse, and differential turning. Document the motor and logic supply wiring and measure logic-rail ripple while the motors switch. |
| HRS-05 | Phone-to-STM32 UART path demonstrated | The LED test and STM32 logs show that Blynk input reaches the STM32. Capture the UART traffic on the integrated setup and show the application running on the STM32. |
| HRS-06 | Table and edge response demonstrated | ADC readings differed over the tabletop and edge in the bench test. Record the values for each sensor, the drop-off height, and the margin to the chosen threshold. |
| SRS-03 | PWM and invalid-ToF guard demonstrated in bench tests | Different left/right commands produced visibly different wheel speeds. The boot log reported a configured frequency of 20 kHz. The integrated run showed the invalid-ToF guard. Measure frequency and duty-cycle steps at PA6/PA7, then measure the stop latency with a valid target moving inside 15 cm against the 100 ms requirement. |
| SRS-04 | Validation pending | Set up the servo sweep and LCD polar map. Record the sweep angle, step size, elapsed time, and plotted locations of targets at known angles and distances. |
| SRS-05 | Wireless commands received | The STM32 decoded the four directions and STOP. Firmware is configured to brake 500 ms after the last valid motion command. Record the final received command and the brake transition during a separate loss-of-link test with the motors running. |

### Overall status of the project

The sensing and LCD setup, independent motor drive, and Blynk command link have bench evidence. Table-edge sensing has a separate ADC test. The immediate integration task is to run the ToF sensor and both motors on the same build, under live wireless control, and record a valid obstacle stop. Autonomous driving, the servo scan and polar map, and the table-edge motor stop still need an integrated test.

The motor driver and TT motors arrived after Sprint 1. At the close of Sprint 2, the power bank was still on order. The Blynk app is the current phone interface. The 8×AA supply in the proposal and HRS-07 remains the original requirement. The team is evaluating the power bank and will document the final supply and updated runtime and voltage-sensing tests once the design is confirmed.

### Plans for next week

For the remaining days before the MVP demo, we will need to compile the main code for Nexi's autonomous and manual controls, as well as assemble the hardware in a single STM32, since some testing has been done separately. We are also still waiting for the power bank that we ordered to arrive so that we can integrate the power management system.

We foresee that putting everything together will take around eight hours, and we will work together as a team to achieve this goal.

#### Task breakdown and definition of done

| Task | Assigned Team Member | Estimated Time | Definition of Done |
| --- | --- | --- | --- |
| Firmware integration (manual and autonomous control) | Member 1 (STM32 and motor control) | 2–3 hours | One firmware build runs Blynk driving, motor control, and the obstacle and edge safety stops together on the same STM32. |
| Sensor integration on the robot | Member 2 (Sensor integration) | 2 hours | The ToF, IMU, and IR edge sensors are mounted on the robot and still report correct readings while the motors run. |
| Hardware assembly and power management | Member 3 (Wireless, power and mechanical integration) | 2–3 hours | All modules are wired to a single STM32 on the chassis, and the robot runs from the power bank without the USB cable. |
| Testing and documentation | All team members | 1 hour | The robot is tested on a protected table for the MVP demo, and the README is updated with results. |

## MVP Demo

Team 18 presented the current NEXI prototype to the teaching team for the MVP checkoff on November 25, 2026. This section describes the architecture and firmware in the submitted project, the functional evidence accumulated through the sprints and MVP preparation, the requirements still awaiting quantitative verification, and the work remaining before the final demonstration. It does not treat a configured timing threshold as a measured timing result.

**MVP presentation:** [NEXI MVP Demo slides](https://docs.google.com/presentation/d/1z3UZ9gkLTNL1tsoTDvGMLj2Ohu9DHU14EqbH2BkZUmA/edit?slide=id.p1#slide=id.p1). The supporting hardware photographs and videos are linked in [Sprint Review #1](#sprint-review-1) and [Sprint Review #2](#sprint-review-2).

### 1. System block diagram and hardware implementation

![NEXI MVP hardware and communication block diagram](block_diagram_MVP.png)

NEXI uses an STM32F411RE as its main application controller. The ESP32 Feather handles the Blynk WiFi connection and relays smartphone commands to the STM32; motor decisions, sensing, LCD updates, and safety checks remain on the STM32. Two independently driven TT motors provide differential steering. The prototype also integrates a forward-facing VL53L0X distance sensor, an LSM6DSO IMU, an ST7735R LCD, an ambient-light sensor, and two downward-facing analog IR reflectance sensors.

| Connection | Hardware implementation and purpose |
| --- | --- |
| Blynk phone app → ESP32 Feather | Wi-Fi / Blynk virtual buttons V0–V6. |
| ESP32 ↔ STM32 | USART6, 115200 baud, 8N1; ESP32 TX → STM32 PC7, STM32 PC6 → ESP32 RX, with common ground. |
| VL53L0X + LSM6DSO ↔ STM32 | Shared I²C1, PB8/SCL and PB9/SDA; distance and orientation measurements. |
| ST7735R LCD ← STM32 | SPI2 and display control pins; distance text and facial expressions. |
| Light sensor + left/right QTR IR → STM32 | ADC1 analog inputs for ambient-light changes and table-edge detection. |
| STM32 → TB6612FNG → TT motors | Two independent TIM3 PWM channels (PA6/PA7), direction GPIOs, and standby control. |
| STM32 ↔ debug terminal | USART2 via the Nucleo ST-LINK virtual COM port; status, diagnostic commands, and test logs. |
| Power distribution | Logic and motor supplies use a common ground. The final portable supply, supply-noise measurements, and runtime validation remain to be documented. |

The original proposal specified an 8×AA pack. A protected power bank has also been considered for the integrated build. The team must document the actual final power wiring and obtain guidance before treating a different supply as a verified replacement for HRS-07.

### 2. Firmware implementation and application logic

The main STM32 application is in [`nexi/Src/main.c`](nexi/Src/main.c) and uses bare-metal C with CMSIS register definitions, not STM32 HAL application drivers. The firmware initializes the clock and SysTick, USART2 debug console, TIM3 motor PWM, I²C1 sensors, ADC1, LCD, and USART6 wireless interface. It then runs a super loop that schedules and coordinates these modules. Selected receive and timing functions also use interrupts.

| Firmware component | Main responsibility |
| --- | --- |
| [`clock.c`](nexi/Src/clock.c) | 100 MHz system clock and millisecond SysTick time base. |
| [`i2c.c`](nexi/Src/i2c.c), [`vl53l0x.c`](nexi/Src/vl53l0x.c), [`imu.c`](nexi/Src/imu.c) | Shared I²C register transactions, continuous ToF ranging, and IMU orientation readings. |
| [`adc.c`](nexi/Src/adc.c), [`edge.c`](nexi/Src/edge.c) | Analog sampling, averaging, and left/right edge thresholds with hysteresis. |
| [`motor.c`](nexi/Src/motor.c) | TIM3 PWM, motor direction pins, and TB6612FNG short-brake control. |
| [`esp_link.c`](nexi/Src/esp_link.c), [Feather bridge](NEXI_Blynk_Bridge/NEXI_Blynk_Bridge.ino) | USART6 receive interrupt, command-frame validation, Blynk command forwarding, and status replies. |
| [`face.c`](nexi/Src/face.c), [`ST7735.c`](nexi/Src/ST7735.c) | Sensor-dependent facial expressions and LCD updates over SPI. |

The super loop targets 5 ms edge-sensor checks, 20 ms IMU/light updates, 50 ms continuous ToF measurements, and 100 ms LCD distance updates. These are scheduling values; compliance with timing limits requires measured evidence.

Wireless and drive behavior: The ESP32 translates Blynk buttons into four-byte UART frames: `A5 5A CMD (CMD XOR FF)`. V0–V3 request forward/reverse/left/right, V4 requests STOP, V5 selects 60% or 80% PWM, and V6 selects Manual or Auto. The Feather sends a keepalive approximately every 100 ms while a direction button is held. The STM32's manual wireless-command watchdog is configured for 500 ms without a fresh valid motion/keepalive frame. A keepalive may extend an already active command but cannot independently restart a motor that was stopped by a safety check. The code also supports a separate 3 s timeout for PuTTY motor commands.

Safety behavior: New motor commands pass through `drive_motor()` and `motor_block_reason()`; ongoing movement is checked again in `motor_safety_tick()`. The firmware checks the forward ToF distance and freshness, IMU tilt, and IR table-edge state before permitting unsafe motion. In Manual mode, forward starting clearance is 18 cm and the moving obstacle threshold is 15 cm. In Auto mode, the current implementation requests basic forward motion at the selected PWM setting and stops when its sensor guards trigger; it does not yet perform autonomous turns, obstacle bypass, or servo-based mapping. The checked-in source sets `MOTOR_BENCH_MODE` to 0 so the sensor interlocks are enabled. This setting should also be verified on the firmware flashed for demonstrations.

### 3. Demonstration and available evidence

The MVP checkoff was conducted on Nov 25, 2026. The repository contains evidence of the individual modules and their integration work, including the LCD/sensor photographs ([Figures 1–2](#sprint-review-1)), STM32–ESP32/Blynk setup ([Figure 3](#sprint-review-2)), motor/chassis testing ([Figure 5](#sprint-review-2)), and tabletop-edge sensor testing ([Figure 6](#sprint-review-2)). The sprint sections also link short demonstration videos. These artifacts show functional observations; they are not substitutes for missing oscilloscope traces or calibrated measurements.

The integrated firmware provides the following reproducible checkoff sequence:

| Test or demonstration | How to reproduce / evidence | Observed or supported outcome |
| --- | --- | --- |
| I²C sensors and LCD | PuTTY `scan` / `stat`; move a target and tilt the controller; Figures 1–2 and Sprint 1 video. | The earlier bench setup showed changing distance readings and orientation-dependent LCD expressions. The latest firmware contains both sensor drivers in one main application. |
| Table-edge sensing | PuTTY `edge`; move each downward-facing IR sensor over a supported surface and past its edge; Figure 6. | Prior bench tests showed different ADC readings over the surface and over a drop-off. The latest firmware includes edge-based motor interlocks; measured stopping latency remains to be recorded. |
| Motor and steering | With the wheels supported, use PuTTY `motor` commands or Blynk direction controls; Figure 5. | Independent left/right motor commands, forward/reverse operation, and differential steering were observed in bench testing. |
| Wireless control | Blynk V0–V4 and USART6 diagnostic output; Figure 3 and Sprint 2 video. | Phone-originated commands reached the STM32 in earlier tests. The current bridge also implements press/hold/release behavior and speed/mode controls. |
| Basic Auto mode and safety | Set Blynk V6 to Auto, with ToF/IMU/IR data valid and the robot in a protected test setup. | Current firmware capability is sensor-gated forward motion. No full obstacle-avoidance or navigation result is claimed here. |

No dated numerical measurement log from the November 25 TA session was included in this repository snapshot. In particular, this README does not claim that the teaching team measured or signed off on any of the timing, accuracy, or runtime limits below.

### 4. SRS verification at MVP

| ID | Current status | Test method, evidence, and outcome |
| --- | --- | --- |
| **SRS-01** — ToF / LCD ≤100 ms | **Function implemented; timing not fully verified.** | Continuous ranging is configured for 50 ms and LCD distance refresh for 100 ms. Figures 1–2 and the Sprint 1 video show the display responding to a moving target. Capture `rate on` logs or test-point timing to confirm the actual update interval. |
| **SRS-02** — Light/tilt expression response ≤200 ms | **Function demonstrated; latency unverified.** | The IMU and ambient-light ADC update expression state and the LCD face. Prior tilt/display observations are documented. Measure sensor-event-to-display latency for both tilt and light changes. |
| **SRS-03** — Independent 20 kHz PWM and obstacle stop ≤100 ms | **PWM and safety logic implemented; quantitative tests pending.** | Two TIM3 channels configure 20 kHz output and independently set motor commands. The motor bench test shows speed/direction changes, and ToF interlocks are in source. Capture PA6/PA7 PWM waveforms and the ToF-event-to-brake delay before claiming the specified frequency tolerance or 100 ms response. |
| **SRS-04** — 180° servo scan and polar map in 3 s | **Not yet implemented.** | Servo scanning, sweep timing, and polar-map display remain for the final build. |
| **SRS-05** — Wireless control and ≤500 ms command timeout | **Control path demonstrated; disconnect latency not measured.** | Blynk/ESP32 → USART6 → STM32 commands were demonstrated in prior tests. The STM32 has a 500 ms command watchdog; the Feather refreshes held commands approximately every 100 ms. Record the last valid command and motor brake transition during a controlled loss-of-command test. Phone-to-cloud disconnection must also be checked separately. |
| **SRS-06** — Edge stop ≤50 ms; low-battery stop after 1 s | **Partial.** | Both IR sensors show analog table/edge contrast and the current firmware checks edge state before motor motion. The 50 ms stop latency and battery-voltage cutoff behavior are not yet validated; battery monitoring remains unfinished. |

### 5. HRS verification at MVP

| ID | Current status | Test method, evidence, and outcome |
| --- | --- | --- |
| **HRS-01** — STM32F411RE bare-metal application | **Implemented in source.** | The STM32 application configures registers directly using CMSIS headers for I²C, SPI, ADC, timers, UART, and GPIO. This can be verified by source review. |
| **HRS-02** — ToF 5–100 cm with ±3 cm error | **Ranging demonstrated; accuracy not established.** | Figures 1–2 and the Sprint 1 video show live distance changes. The proposal's 10 trials at each reference distance and mean-error calculation remain to be documented. |
| **HRS-03** — Shared I²C IMU/ToF, tilt error ±5° | **Shared bus demonstrated; tilt accuracy unverified.** | Both devices operate over I²C1 in the bench prototype. Compare the computed tilt at 0°, 30°, 60°, and 90° against a reference before claiming ±5°. |
| **HRS-04** — Two independently controlled TT motors | **Functional bench test demonstrated; power-ripple data pending.** | PuTTY commands produced left/right, reverse, and differential motion (Figure 5). Document actual motor/logic power rails and compare rail ripple during switching. A persistent wheel-speed imbalance requires further electrical/mechanical diagnosis. |
| **HRS-05** — ESP32 Wi-Fi bridge and STM32 UART control | **Communication demonstrated.** | Blynk button events reached the STM32 over a dedicated UART. The STM32 remains responsible for motor control and sensor interlocks; see Figure 3, the Sprint 2 video, and the linked source. |
| **HRS-06** — Two analog QTR sensors distinguish a >3 cm drop | **Qualitative table-edge response demonstrated; threshold margin unverified.** | Sensor ADC readings changed between tabletop and drop-off (Figure 6). Record both sensors' ADC values, the actual drop height, and their margins relative to the configured thresholds. |
| **HRS-07** — 8×AA, ≥45 min, battery-ADC error ±0.1 V | **Not validated; power design under review.** | The portable supply, operating runtime, and battery voltage-divider measurement have not been evidenced. If changing from 8×AA to a power bank, document and obtain approval for the revised HRS and tests. |

### 6. Remaining work before the final demo

- Finalize the chassis/enclosure, sensor mounts, cable management, and portable power integration; check system resets and sensor readings while both motors run.
- Complete battery monitoring / low-voltage protection if retained in the final specification, and validate HRS-07 or an approved revised requirement.
- Measure PWM frequency and duty cycles, obstacle/edge stop latency, command timeout, ToF and tilt accuracy, and sensor threshold margins. Preserve annotated scope captures, logs, or videos for the final report.

### 7. Riskiest remaining issue and de-risking plan

The primary risk is reliable full-system operation when the motors, sensor bus, wireless interface, and display are active together. Motor current transients and mechanical loading may affect the logic supply and sensor communication. The persistent difference between wheel speeds also needs diagnosis. Our plan is to check power rails and both PWM channels under the same load and run controlled obstacle and edge-stop tests with wheels supported before testing on a protected floor. We will also test whether a phone/Blynk disconnection reliably stops continued keepalive transmission, rather than relying only on the STM32's UART watchdog.

### 8. Questions and assistance requested from the teaching team

1. What measurement setup would you recommend for documenting the required ToF event → PWM brake and IR event → brake latencies on an oscilloscope or logic analyzer?
2. If we adopt a protected power bank instead of the originally proposed 8×AA supply, how should we update HRS-07 and its runtime/voltage-monitor validation?
3. For the final demo, should we prioritize adding a more capable autonomous behavior or first completing quantitative validation of the existing safety and wireless functions?

## Final Report

Final report and GitHub Pages publication are pending.

<!-- Before the final submission, link the public GitHub Pages site created from this repository.
Include an accessible final demo video of at most five minutes, photos from several angles
with exterior and interior views if there is casework, and the test method, measured result,
and proof for at least three original SRS and three original HRS. Keep the requirement IDs and
thresholds linked to the proposal or document any agreed revisions. Add a conclusion reflecting
on design changes, lessons learned, and what the team would do differently. -->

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
