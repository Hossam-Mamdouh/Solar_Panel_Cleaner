#ifndef MAIN_H
#define MAIN_H

#include "IrNec.h"   // Include IR NEC Library
#include <Arduino.h> // Include Arduino Core Library
#include <RH_ASK.h>  // Include RadioHead ASK Library
#include <SPI.h>     // Include SPI Library

// Pin Definitions
#define Receiver_Pin 2 // IR Receiver Pin
#define LED_Pin 3      // LED Pin
#define V_IN1 4        // Motor Driver Pins
#define V_IN2 5        // Motor Driver Pins
#define V_IN3 6        // Motor Driver Pins
#define V_IN4 7        // Motor Driver Pins
#define EN_A 9         // Motor Driver Enable Pin A
#define EN_B 10        // Motor Driver Enable Pin B

// Global Variables
extern RH_ASK rf_driver; // Create Amplitude Shift Keying Object

extern int ADC_Value;  // Variable to store the ADC Value
extern int PWM_Value;  // Variable to store the PWM Value
extern int i;          // Loop counter variable
extern int Time_Delay; // Time delay in microseconds

// Function Prototypes
void Move_Down(void); // Function to move down
void Move_Up(void);   // Function to move up

#endif // MAIN_H