#include <Servo.h>
#include <LiquidCrystal.h>

// LCD connections: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

// Servo motor
Servo gateServo;

// Button connections
const int arrivalButton = 2;
const int paymentSuccessButton = 3;
const int paymentFailureButton = 4;
const int departureButton = 5;

const int servoPin = 6;

const int greenLED = A0;
const int redLED = A1;

const int buzzer = 13;

// Gate positions
const int gateClosed = 0;
const int gateOpen = 90;

// Toll amount
const int tollAmount = 50;

// NEW FEATURES: Counters
int totalCashCollected = 0;
int totalVehiclesPassed = 0;

// System states
enum State {
  WAITING,
  PAYMENT_PENDING,
  GATE_OPEN
};

State currentState = WAITING;

// Previous button states
int lastArrivalState = HIGH;
int lastSuccessState = HIGH;
int lastFailureState = HIGH;
int lastDepartureState = HIGH;


// Button detection function
bool buttonPressed(int pin, int &lastState) {

  int currentReading = digitalRead(pin);

  if (currentReading == LOW && lastState == HIGH) {

    delay(30);

    if (digitalRead(pin) == LOW) {
      lastState = LOW;
      return true;
    }
  }

  if (currentReading == HIGH) {
    lastState = HIGH;
  }

  return false;
}


// Waiting screen
void showWaitingScreen() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Waiting Vehicle");

  lcd.setCursor(0, 1);
  lcd.print("Gate Closed");
}


// NEW FEATURE: Display total collection
void showCollectionDetails() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Cash Rs:");
  lcd.print(totalCashCollected);

  lcd.setCursor(0, 1);
  lcd.print("Vehicles:");
  lcd.print(totalVehiclesPassed);

  delay(3000);
}


// Setup function
void setup() {

  pinMode(arrivalButton, INPUT_PULLUP);
  pinMode(paymentSuccessButton, INPUT_PULLUP);
  pinMode(paymentFailureButton, INPUT_PULLUP);
  pinMode(departureButton, INPUT_PULLUP);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  gateServo.attach(servoPin);

  gateServo.write(gateClosed);

  lcd.begin(16, 2);

  digitalWrite(redLED, LOW);
  digitalWrite(greenLED, LOW);

  noTone(buzzer);

  lcd.setCursor(0, 0);
  lcd.print("AUTOMATED TOLL");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  delay(2000);

  showWaitingScreen();
}


// Main program
void loop() {

  // STATE 1: Waiting for vehicle

  if (currentState == WAITING) {

    if (buttonPressed(arrivalButton, lastArrivalState)) {

      currentState = PAYMENT_PENDING;

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Vehicle Arrived");

      lcd.setCursor(0, 1);
      lcd.print("Pay Rs. ");

      lcd.print(tollAmount);

      delay(1500);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Confirm Payment");

      lcd.setCursor(0, 1);
      lcd.print("Success / Fail");
    }
  }


  // STATE 2: Payment processing

  else if (currentState == PAYMENT_PENDING) {

    // SUCCESSFUL PAYMENT

    if (buttonPressed(paymentSuccessButton, lastSuccessState)) {

      // NEW FEATURE 1: Add successful payment amount
      totalCashCollected += tollAmount;

      currentState = GATE_OPEN;

      digitalWrite(greenLED, HIGH);
      digitalWrite(redLED, LOW);

      noTone(buzzer);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Payment Success");

      lcd.setCursor(0, 1);
      lcd.print("Gate Opening");

      gateServo.write(gateOpen);

      delay(1500);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Gate Open");

      lcd.setCursor(0, 1);
      lcd.print("Drive Through");
    }


    // FAILED PAYMENT

    else if (buttonPressed(paymentFailureButton, lastFailureState)) {

      digitalWrite(redLED, HIGH);
      digitalWrite(greenLED, LOW);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Payment Failed");

      lcd.setCursor(0, 1);
      lcd.print("Try Again!");

      tone(buzzer, 1000);

      delay(1000);

      noTone(buzzer);

      delay(1000);

      digitalWrite(redLED, LOW);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Payment Retry");

      lcd.setCursor(0, 1);
      lcd.print("Pay Rs. ");

      lcd.print(tollAmount);
    }
  }


  // STATE 3: Vehicle departure

  else if (currentState == GATE_OPEN) {

    if (buttonPressed(departureButton, lastDepartureState)) {

      // NEW FEATURE 2: Count completed vehicle departure
      totalVehiclesPassed++;

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Vehicle Passed");

      lcd.setCursor(0, 1);
      lcd.print("Gate Closing");

      gateServo.write(gateClosed);

      digitalWrite(greenLED, LOW);
      digitalWrite(redLED, LOW);

      delay(1500);

      // Display total cash and vehicles
      showCollectionDetails();

      // Return to waiting mode
      currentState = WAITING;

      showWaitingScreen();
    }
  }
}
