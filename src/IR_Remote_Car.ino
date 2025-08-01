// Include PicoBricks main library
#include "picobricks.h"

// Define IR receiver and ultrasonic sensor pins
#define IR_PIN 17
#define TRIG_PIN 26
#define ECHO_PIN 27

// Speed and direction settings
int SPEED = 150;
String current_direction = "stopped";

// IR variables
volatile int irCode = 0;
volatile bool irReceived = false;

// Create motor and IR objects
motorDriver motor;
IRPico ir(IR_PIN);

// Interrupt handler for IR receiver
void irInterruptHandler() {
  if (ir.decode()) {
    irCode = ir.getCode();     // Read received IR code
    irReceived = true;         // Set flag to true
  }
}

void setup() {
  Serial.begin(115200);        // Start serial monitor
  Wire.begin();                // Start I2C bus (used by motor and sensors)

  // Set ultrasonic sensor pin modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Attach external interrupt for IR receiver
  attachInterrupt(digitalPinToInterrupt(IR_PIN), irInterruptHandler, FALLING);
}

// Measure distance using HC-SR04 sensor
long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;  // Convert to cm
  return distance;
}

// Move forward
void forward() {
  motor.dc(1, SPEED, 0);
  motor.dc(2, SPEED, 0);
  current_direction = "forward";
  Serial.println("Moving forward...");
}

// Move backward
void backward() {
  motor.dc(1, SPEED, 1);
  motor.dc(2, SPEED, 1);
  current_direction = "backward";
  Serial.println("Moving backward...");
}

// Turn left
void left() {
  motor.dc(1, SPEED, 1);
  motor.dc(2, SPEED, 0);
  current_direction = "left";
  Serial.println("Turning left...");
}

// Turn right
void right() {
  motor.dc(1, SPEED, 0);
  motor.dc(2, SPEED, 1);
  current_direction = "right";
  Serial.println("Turning right...");
}

// Stop both motors
void stopMotors() {
  motor.dc(1, 0, 0);
  motor.dc(2, 0, 0);
  current_direction = "stopped";
  Serial.println("Stopped.");
}

void loop() {
  // Continuously measure distance
  long distance = measureDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // If obstacle is detected in front while moving forward, stop
  if (current_direction == "forward" && distance > 0 && distance < 15) {
    stopMotors();
    Serial.println("Obstacle detected. Stopped.");
  }

  // If IR signal received, handle the command
  if (irReceived) {
    irReceived = false; // Reset the flag

    // Map IR codes to movement
    if (irCode == button_up) {
      forward();
    } else if (irCode == button_down) {
      backward();
    } else if (irCode == button_left) {
      left();
    } else if (irCode == button_right) {
      right();
    } else if (irCode == button_ok) {
      stopMotors();
    } else {
      Serial.print("Unknown button: ");
      Serial.println(irCode, HEX);
    }

    irCode = 0; // Reset the IR code
  }

  delay(150); // Small delay between loops
}
