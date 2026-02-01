#include "main.h"

// Global Variables Initialization

RH_ASK rf_driver;      // Create Amplitude Shift Keying Object
int ADC_Value = 0;     // Variable to store the ADC Value
int PWM_Value = 0;     // Variable to store the PWM Value
int i = 0;             // Loop counter variable
int Time_Delay = 2000; // Time delay in microseconds

void setup() {
  for (i = 3; i <= 10; i++) { // Set all pins as OUTPUT and LOW except pin 8
    if (i == 8)               // Skip pin 8 as it is not used
      continue;               // Skip to the next iteration
    else {
      pinMode(i, OUTPUT);   // Set pin as OUTPUT
      digitalWrite(i, LOW); // Set pin LOW
    }
  }

  // Initialize serial connection to print on the Serial Monitor
  Serial.begin(9600);
  Serial.println("\nWelcome!"); // Print welcome message

  rf_driver.init();             // Initialize ASK Object
  nsIrNec::begin(Receiver_Pin); // Initialize the IR receiver object.
}

void loop() {
  nsIrNec::loop(); // check for new IR data
  if (nsIrNec::dataOut != 0) {
    // Key 'OK' is pressed to start.
    if (nsIrNec::dataOut == 0xFF38C7) {
      Serial.println("OK"); // Print OK message
      // Read the variable resistor.
      ADC_Value = analogRead(A0); // Read the ADC value from pin A0

      PWM_Value = map(ADC_Value, 2, 1023, 0, 255); // Map ADC value to PWM range
      digitalWrite(LED_Pin, HIGH);      // Turn ON the LED to indicate start
      Serial.println("Starting...");    // Print starting message
      Serial.println("Moving Down..."); // Print moving down message
      Move_Down();                      // Call Move_Down function
      delay(1000);                      // Wait for 1 second
      Serial.println("Moving Up...");   // Print moving up message
      Move_Up();                        // Call Move_Up function
      delay(1000);                      // Wait for 1 second
      Serial.println("Finished!");      // Print finished message
      digitalWrite(LED_Pin, LOW);       // Turn OFF the LED to indicate stop
      delay(1000);
    }

    // Key 'Right' is pressed to increase the speed.
    else if (nsIrNec::dataOut == 0xFF5AA5) {
      // Print increasing speed message
      Serial.println("Right, Increasing the speed...");
      uint8_t cmd[] = {'R'};
      rf_driver.send(cmd, sizeof(cmd)); // Send 'R' to indicate speed increase
      rf_driver.waitPacketSent();       // Wait until the packet is sent
      Time_Delay = Time_Delay - 200;    // Decrease time delay to increase speed
      if (Time_Delay < 0)               // Prevent negative delay
        Time_Delay = 0;                 // Prevent negative delay
      Serial.print("Time Delay = ");    // Print time delay label
      Serial.print(Time_Delay);         // Print time delay value
    }

    // Key 'Left' is pressed to decrease the speed.
    else if (nsIrNec::dataOut == 0xFF10EF) {
      // Print decreasing speed message
      Serial.println("Left, Decreasing the speed...");
      uint8_t cmd[] = {'L'};
      rf_driver.send(cmd, sizeof(cmd)); // Send 'L' to indicate speed decrease
      rf_driver.waitPacketSent();       // Wait until the packet is sent
      Time_Delay = Time_Delay + 200;    // Increase time delay to decrease speed
      Serial.print("Time Delay = ");    // Print time delay label
      Serial.print(Time_Delay);         // Print time delay value
    }
    nsIrNec::dataOut = 0; // clear the dataOut variable
    delay(1000);          // Wait for 1 second before next loop iteration
  }
}

/**
 * @brief Function to move down
 * Sends 'D' via RF to indicate moving down, sets motor directions and PWM
 * values, waits for stepper motors to complete movement, then stops the motors.
 * @param None
 * @return None
 */
void Move_Down(void) {
  uint8_t cmd[] = {'D'};
  rf_driver.send(cmd, sizeof(cmd)); // Send 'D' to indicate moving down
  rf_driver.waitPacketSent();       // Wait until the packet is sent

  analogWrite(EN_A, PWM_Value); // Set PWM value for motor A
  analogWrite(EN_B, PWM_Value); // Set PWM value for motor B
  digitalWrite(V_IN1, HIGH);    // Set motor direction for moving down
  digitalWrite(V_IN2, LOW);     // Set motor direction for moving down
  digitalWrite(V_IN3, LOW);     // Set motor direction for moving down
  digitalWrite(V_IN4, HIGH);    // Set motor direction for moving down

  // Wait for the Stepper Motors
  for (i = 0; i < 4000; i++) {
    delayMicroseconds(Time_Delay); // Delay to control speed
  }

  // Stop the DC Motors
  analogWrite(EN_A, 0);     // Stop motor A
  analogWrite(EN_B, 0);     // Stop motor B
  digitalWrite(V_IN1, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN2, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN3, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN4, LOW); // Set all direction pins LOW to stop
}

/**
 * @brief Function to move up
 * Sends 'U' via RF to indicate moving up, sets motor directions and PWM values,
 * waits for stepper motors to complete movement, then stops the motors.
 * @param None
 * @return None
 */
void Move_Up(void) {
  uint8_t cmd[] = {'U'};
  rf_driver.send(cmd, sizeof(cmd)); // Send 'U' to indicate moving up
  rf_driver.waitPacketSent();       // Wait until the packet is sent
  analogWrite(EN_A, PWM_Value);     // Set PWM value for motor A
  analogWrite(EN_B, PWM_Value);     // Set PWM value for motor B
  digitalWrite(V_IN1, LOW);         // Set motor direction for moving up
  digitalWrite(V_IN2, HIGH);        // Set motor direction for moving up
  digitalWrite(V_IN3, HIGH);        // Set motor direction for moving up
  digitalWrite(V_IN4, LOW);         // Set motor direction for moving up

  // Wait for the Stepper Motors
  for (i = 0; i < 4000; i++) {
    delayMicroseconds(Time_Delay); // Delay to control speed
  }

  // Stop the DC Motors
  analogWrite(EN_A, 0);     // Stop motor A
  analogWrite(EN_B, 0);     // Stop motor B
  digitalWrite(V_IN1, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN2, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN3, LOW); // Set all direction pins LOW to stop
  digitalWrite(V_IN4, LOW); // Set all direction pins LOW to stop
}