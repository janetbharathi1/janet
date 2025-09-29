#include <AFMotor.h>    // Adafruit Motor Shield library for controlling motors
#include <SoftwareSerial.h>  // For Bluetooth communication
#include <Servo.h>      // For controlling the servo motor

// Motor setup: Define motors connected to M1, M2, M3, M4
AF_DCMotor motor1(1); //Connect to M1
AF_DCMotor motor2(2); //Connect to M2
AF_DCMotor motor3(3); //Connect to M3
AF_DCMotor motor4(4); //Connect to M4

// Bluetooth module pins (TX, RX)
SoftwareSerial bluetooth(10, 11);  // TX, RX

void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();

void setup() {
  Serial.begin(9600);       // Start serial communication for debugging
  bluetooth.begin(9600);    // Start Bluetooth communication at 9600 baud rate
  Serial.println("Waiting for Bluetooth commands...");
}

void loop() {
   if (bluetooth.available() > 0) {
    String command = bluetooth.readStringUntil('\n');  // Read command from Bluetooth
    command.trim();  // Remove any extra spaces or newline characters
    Serial.println("Received command: " + command);

if (command == "F") {
      moveForward();
    } else if (command == "B") {
      moveBackward();
    } else if (command == "L") {
      turnLeft();  // Default turn left 90 degrees
    } else if (command == "R") {
      turnRight(); // Default turn right 90 degrees
    } else if (command == "X") {
      stopMotors();
    } else if (command == "0") {
      stopMotors();
    } else if (command == "o") {
      stopMotors();
    } else if (command.startsWith("turn left ")) {
      int angle = command.substring(10).toInt();
      turnLeft();  // Turn left by the specified angle
    } else if (command.startsWith("turn right ")) {
      int angle = command.substring(11).toInt();
      turnRight(); // Turn right by the specified angle
    }
  }

}

// Move the car forward
void moveForward() {
  Serial.println("Moving forward...");


  // Start motors for moving forward
  motor1.setSpeed(255);
  motor1.run(FORWARD);
  motor2.setSpeed(255);
  motor2.run(FORWARD);
  motor3.setSpeed(255);
  motor3.run(FORWARD);
  motor4.setSpeed(255);
  motor4.run(FORWARD);
 delay(500);
 stopMotors();
}


// Move the car backward
void moveBackward() {
  Serial.println("Moving backward...");

  // Start motors for moving backward
  motor1.setSpeed(255);
  motor1.run(BACKWARD);
  motor2.setSpeed(255);
  motor2.run(BACKWARD);
  motor3.setSpeed(255);
  motor3.run(BACKWARD);
  motor4.setSpeed(255);
  motor4.run(BACKWARD);
  delay(500);
  stopMotors();
}

// Turn left by a specific angle with obstacle checking
void turnLeft(){
  
   // Serial.println("Turning left by " + String(degrees) + " degrees...");
    motor1.setSpeed(255);
    motor1.run(BACKWARD);
    motor2.setSpeed(255);
    motor2.run(BACKWARD);
    motor3.setSpeed(255);
    motor3.run(FORWARD);
    motor4.setSpeed(255);
    motor4.run(FORWARD);
    delay(200);  // Adjust timing to control turn accuracy
    stopMotors();

}

// Turn right by a specific angle with obstacle checking
void turnRight() {
  Serial.println("Checking for obstacles on the right...");

//    Serial.println("Turning right by " + String(degrees) + " degrees...");
    motor1.setSpeed(255);
    motor1.run(FORWARD);
    motor2.setSpeed(255);
    motor2.run(FORWARD);
    motor3.setSpeed(255);
    motor3.run(BACKWARD);
    motor4.setSpeed(255);
    motor4.run(BACKWARD);
    delay(200);  // Adjust timing to control turn accuracy
    stopMotors();
}

// Stop all motors
void stopMotors() {
  Serial.println("Stopping motors...");

  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
