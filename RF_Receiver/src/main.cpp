#include "main.h"

// Global Variables
RH_ASK rf_driver; // Create Amplitude Shift Keying Object

int Time_Delay = 2000;         // Initial time delay for motor speed control
int i = 0;                     // General purpose index variable
uint8_t Data[10];              // Set buffer to size of expected message
uint8_t Length = sizeof(Data); // Length of the received message

void setup() {
  for (i = 2; i <= 4; i++) { // Set motor control pins as outputs
    pinMode(i, OUTPUT);      // Set pin as output
    digitalWrite(i, LOW);    // Initialize pin to LOW
  }

  Serial.begin(9600);           // Initialize serial connection
  Serial.println("\nWelcome!"); // Print welcome message
  rf_driver.init();             // Initialize ASK Object
}

void loop() {
  // Check if received packet is correct size
  if (rf_driver.recv(Data, &Length)) {
    // Message received with valid checksum
    Serial.print("Message Received: ");
    Serial.println((char *)Data); // Print the received message
    if (Data[0] == 'D')           // Check for 'D' command
      Move_Down();                // Move motors down
    else if (Data[0] == 'U')      // Check for 'U' command
      Move_Up();                  // Move motors up
    else if (Data[0] == 'R')      // Check for 'R' command
      Increase_Speed();           // Increase motor speed
    else if (Data[0] == 'L')      // Check for 'L' command
      Decrease_Speed();           // Decrease motor speed
  }
}

void Move_Down(void) {
  Serial.println("Moving Down...");
  // Set Stepper Motor 1 direction >> clockwise
  digitalWrite(DIR_1, HIGH);
  // Set Stepper Motor 2 direction >> counterclockwise
  digitalWrite(DIR_2, LOW);

  // Spin the Stepper Motors
  for (i = 0; i < stepsPerRevolution; i++) {
    digitalWrite(STEP, HIGH);      // Set step pin HIGH to take a step
    delayMicroseconds(Time_Delay); // Wait for time delay
    digitalWrite(STEP, LOW);       // Set step pin LOW
    delayMicroseconds(Time_Delay); // Wait for time delay
  }
}

void Move_Up(void) {
  Serial.println("Moving Up...");
  // Set Stepper Motor 1 direction >> counterclockwise
  digitalWrite(DIR_1, LOW);
  // Set Stepper Motor 2 direction >> clockwise
  digitalWrite(DIR_2, HIGH);

  // Spin the Stepper Motors
  for (i = 0; i < stepsPerRevolution; i++) {
    digitalWrite(STEP, HIGH);      // Set step pin HIGH to take a step
    delayMicroseconds(Time_Delay); // Wait for time delay
    digitalWrite(STEP, LOW);       // Set step pin LOW
    delayMicroseconds(Time_Delay); // Wait for time delay
  }
  delay(1000);                 // Wait for a second
  Serial.println("Finished!"); // Print finished message
}

void Increase_Speed(void) {
  Serial.println("Right, Increasing the speed...");
  Time_Delay = Time_Delay - 200; // Decrease time delay to increase speed
  if (Time_Delay < 0)            // Prevent negative time delay
    Time_Delay = 0;              // Set time delay to zero if negative
  Serial.print("Time Delay = "); // Print current time delay
  Serial.print(Time_Delay);      // Print current time delay
}

void Decrease_Speed(void) {
  Serial.println("Right, Decreasing the speed...");
  Time_Delay = Time_Delay + 200; // Increase time delay to decrease speed
  Serial.print("Time Delay = "); // Print current time delay
  Serial.print(Time_Delay);      // Print current time delay
}