#ifndef MAIN_H
#define MAIN_H

// Include necessary libraries
#include <RH_ASK.h> // RadioHead ASK library
#include <SPI.h>    // SPI library for RadioHead

// Pin definitions
#define STEP 3  // Step pin for stepper motors
#define DIR_1 2 // Direction pin 1 for stepper motors
#define DIR_2 4 // Direction pin 2 for stepper motors

#define stepsPerRevolution 2000 // Number of steps per revolution

// External variable declarations
extern RH_ASK rf_driver; // Amplitude Shift Keying Object
extern int Time_Delay;   // Time delay for motor speed control
extern int i;            // General purpose index variable
extern uint8_t Data[10]; // Buffer for received message
extern uint8_t Length;   // Length of received message

// Function prototypes
void Move_Down(void);      // Function to move motors down
void Move_Up(void);        // Function to move motors up
void Increase_Speed(void); // Function to increase motor speed
void Decrease_Speed(void); // Function to decrease motor speed

#endif // MAIN_H