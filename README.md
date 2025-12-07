**Autonomous RC Car – ZF Group**

An autonomous RC vehicle implementing essential automotive safety features such as Emergency Brake Assist (EBA), Adaptive Cruise Control (ACC), Hill Assist, and Object Avoidance, using embedded systems and CAN communication.

**Overview**

This project simulates key active safety functionalities found in modern autonomous vehicles.
Multiple embedded modules communicate over a CAN Bus, enabling real-time decision-making based on sensor inputs.
The system runs on microcontrollers and integrates motors, distance sensors to reproduce real-world automotive behavior.

**Implemented Features**

  **EMMERGENCY BRAKE ASSIST**

Monitors the distance to the object in front.
If a critical threshold is reached → instantly cuts motor power and activates braking.

  **ADAPTIVE CRUISE CONTROL(ACC)**

Maintains a target speed while dynamically adjusting based on the distance to the vehicle ahead.
Automatically accelerates or decelerates to preserve a safe following distance.

  **HILL ASSIST**

Prevents the vehicle from rolling backwards on inclines.

  **OBJECT AVOIDANCE**
  
Detects obstacles and triggers an avoidance maneuver.
If avoidance path is not possible → system engages EBA.

**System Logic**

Sensors continuously send distance/slope data to the processing unit.

Modules broadcast their status via CAN messages.

Safety logic evaluates:

      Is braking required?

      Should speed be adjusted?

      Is an obstacle detected?

Commands are sent to the motor controller via CAN.

Each subsystem acts independently but synchronizes through the CAN network.
