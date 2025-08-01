#include "picobricks.h"

#define IR_PIN 17
#define TRIG_PIN 26
#define ECHO_PIN 27

int SPEED = 150;
String current_direction = "stopped";
volatile int irCode = 0;
volatile bool irReceived = false;

motorDriver motor;
IRPico ir(IR_PIN);

// IR interrupt handler
void irInterruptHandler() {
  if (ir.decode()) {
    irCode = ir.getCode();
    irReceived = true;
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(IR_PIN), irInterruptHandler, FALLING);
}

long measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}

void forward() {
  motor.dc(1, SPEED, 0);
  motor.dc(2, SPEED, 0);
  current_direction = "forward";
  Serial.println("Moving forward...");
}

void backward() {
  motor.dc(1, SPEED, 1);
  motor.dc(2, SPEED, 1);
  current_direction = "backward";
  Serial.println("Moving backward...");
}

void left() {
  motor.dc(1, SPEED, 1);
  motor.dc(2, SPEED, 0);
  current_direction = "left";
  Serial.println("Turning left...");
}

void right() {
  motor.dc(1, SPEED, 0);
  motor.dc(2, SPEED, 1);
  current_direction = "right";
  Serial.println("Turning right...");
}

void stopMotors() {
  motor.dc(1, 0, 0);
  motor.dc(2, 0, 0);
  current_direction = "stopped";
  Serial.println("Stopped.");
}

void loop() {
  long distance = measureDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (current_direction == "forward" && distance > 0 && distance < 15) {
    stopMotors();
    Serial.println("Obstacle detected. Stopped.");
  }

  if (irReceived) {
    irReceived = false;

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

    irCode = 0;
  }

  delay(150);
}
