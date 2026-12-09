# Automated Toll Collection Gate Simulation

An Arduino UNO-based virtual toll-gate project built and tested in Autodesk Tinkercad Circuits. The simulation demonstrates vehicle arrival, simulated payment verification, automatic barrier control, status alerts, and collection/vehicle counting.

> **Project scope:** This is an educational simulation. The payment buttons represent payment outcomes; the project does not process real financial transactions.

## Team contributions

- **Vaishnav:** Designed and prepared the circuit diagram and component connections.
- **Anish:** Developed the HTML-based 3D toll-gate simulation/presentation (`toll-gate-3d-presentation.html`).

## Project files

| File | Description |
|---|---|
| [`toll-gate-3d-presentation.html`](./toll-gate-3d-presentation.html) | Interactive HTML 3D toll-gate presentation created by Anish. Open it in a modern browser. |
| [`automatice_toll_colloction1.ino`](./automatice_toll_colloction1.ino) | Arduino sketch containing the controller logic for vehicle arrival, simulated payment success/failure, servo gate operation, alerts, and collection/vehicle counters. |
| [`automatice_toll_colloction1.ino`](./automatice_toll_colloction1.ino) | Arduino UNO source code for the toll-gate simulation, including payment-state handling, servo control, alerts, and collection/vehicle counters. |
| [`assets/circuit-diagram.pdf`](./assets/circuit-diagram.pdf) | PDF copy of the circuit diagram. |

## Circuit diagram

[Open the circuit diagram PDF](./assets/circuit-diagram.pdf)

## Arduino source code description

The Arduino sketch `automatice_toll_colloction1.ino` is the control program for the toll-gate circuit. It uses the `Servo.h` library to control the barrier and `LiquidCrystal.h` to display system messages on the 16×2 LCD.

### Main program functions

- **Initialization (`setup()`):** Configures the four push buttons with `INPUT_PULLUP`, sets the LEDs and buzzer as outputs, attaches the servo, initializes the LCD, and starts with the gate closed.
- **Button detection (`buttonPressed()`):** Detects a new button press and applies a short 30 ms delay to reduce contact bounce.
- **Waiting screen (`showWaitingScreen()`):** Displays that the system is waiting for a vehicle and the gate is closed.
- **Collection summary (`showCollectionDetails()`):** Displays the accumulated simulated cash and number of vehicles that passed.

### Three operating states

1. **WAITING:** The system waits for the vehicle-arrival button (D2). When pressed, it displays the toll amount of ₹50 and moves to payment pending.
2. **PAYMENT_PENDING:** The success button (D3) adds ₹50 to the simulated collection, turns on the green LED, and opens the servo gate to 90°. The failure button (D4) turns on the red LED and buzzer alert, then allows payment to be retried while the gate remains closed.
3. **GATE_OPEN:** The departure button (D5) records a completed vehicle passage, closes the servo gate to 0°, turns off the status LEDs, displays the updated totals, and returns the system to WAITING.

### Key pin mapping

| Arduino pin | Function |
|---|---|
| D2 | Vehicle arrival button |
| D3 | Payment success button |
| D4 | Payment failure button |
| D5 | Vehicle departure button |
| D6 | Servo signal |
| D7–D10 | LCD data pins |
| D11 | LCD Enable |
| D12 | LCD Register Select |
| D13 | Buzzer |
| A0 / A1 | Green / red LEDs |

**Important:** Payment is simulated using push buttons. The sketch does not connect to a real payment gateway, RFID/NFC reader, bank, or UPI service. The counters are held in RAM and reset when the Arduino restarts.

## Components and their functions

| Component | Quantity | Function |
|---|---:|---|
| Arduino UNO R3 | 1 | Main controller. Reads button inputs, manages system states, updates the LCD, controls the servo/LEDs/buzzer, and maintains simulated totals. |
| 16×2 LCD | 1 | Displays instructions, the ₹50 toll amount, payment status, gate status, total collection, and vehicle count. |
| SG90 micro servo | 1 | Represents the toll barrier: 0° means closed and 90° means open. |
| Push buttons | 4 | Simulate vehicle arrival, successful payment, failed payment, and vehicle departure. |
| Green LED | 1 | Indicates successful payment / gate-open status. |
| Red LED | 1 | Indicates an unsuccessful payment. |
| Piezo buzzer | 1 | Gives an audible alert when payment fails. |
| 10 kΩ potentiometer | 1 | Adjusts the LCD contrast. |
| 220 Ω resistors | 3 | Limit current for the LEDs and (as specified in the report) the LCD backlight. |
| Breadboard and jumper wires | As needed | Provide component mounting and electrical connections, including shared 5 V and GND rails. |

## Pin connections

| Arduino pin | Connected component |
|---|---|
| D2 | Vehicle-arrival button |
| D3 | Payment-success button |
| D4 | Payment-failure button |
| D5 | Vehicle-departure button |
| D6 | Servo signal |
| D7–D10 | LCD data pins D7–D4 respectively |
| D11 | LCD Enable (E) |
| D12 | LCD Register Select (RS) |
| D13 | Buzzer positive |
| A0 | Green LED through a 220 Ω resistor |
| A1 | Red LED through a 220 Ω resistor |

The buttons use `INPUT_PULLUP`: an unpressed button reads HIGH and a pressed button reads LOW. Connect all grounds to a common GND rail. The LCD's RW pin is connected to GND; its contrast pin (VO) is connected to the potentiometer wiper.

## How the system works

1. On startup, the Arduino initializes the LCD, buttons, LEDs, buzzer, and servo. The gate starts closed at 0°.
2. The LCD shows that the system is waiting for a vehicle.
3. Pressing the arrival button changes the state to payment pending and displays the toll amount: **₹50**.
4. If payment succeeds, the green LED turns on and the servo moves to 90°, opening the barrier.
5. If payment fails, the red LED and buzzer alert the operator. The barrier stays closed and the user can retry.
6. After a successful payment, pressing the departure button closes the barrier, increments the vehicle count, and adds ₹50 to the simulated collection.
7. The LCD displays the updated totals and the system returns to the waiting state.

## User flow

```mermaid
flowchart TD
    A([Start]) --> B[Initialize Arduino, LCD, buttons, LEDs, buzzer and servo]
    B --> C[Gate closed; display Waiting for Vehicle]
    C --> D{Arrival button pressed?}
    D -- No --> C
    D -- Yes --> E[Display toll amount: ₹50]
    E --> F{Payment successful?}
    F -- No --> G[Red LED ON; buzzer alert; gate remains closed]
    G --> H[Retry payment]
    H --> F
    F -- Yes --> I[Green LED ON; servo opens gate to 90°]
    I --> J{Departure button pressed?}
    J -- No --> J
    J -- Yes --> K[Close gate to 0°]
    K --> L[Increase vehicle count and add ₹50 to simulated collection]
    L --> M[Display updated totals]
    M --> C
```

## Future scope and current limitation

The current prototype uses push buttons to simulate payment confirmation. A future version could integrate an RFID/NFC reader for contactless vehicle identification/payment workflows, QR-based payment verification, a vehicle-detection sensor, and a database or cloud dashboard for transaction records and live monitoring.

**Why these features are not included in this version:** The required RFID/NFC reader component was not available in the Autodesk Tinkercad Circuits component library used for this simulation. Therefore, the RFID/NFC feature is documented as future scope rather than claimed as an implemented feature. Real payment processing and cloud/database integration are also proposed extensions, not current capabilities.

## Software and libraries

- Autodesk Tinkercad Circuits
- Arduino C/C++
- Arduino `Servo` library
- Arduino `LiquidCrystal` library

## Important note

The HTML file is a separate visual/3D presentation of the project, created by Anish. Vaishnav prepared the circuit diagram. The actual payment operation in the Arduino simulation is button-driven and does not communicate with a bank, UPI service, RFID card, or payment gateway.
