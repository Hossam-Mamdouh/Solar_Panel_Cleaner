#include "IrNec.h" // Include the corresponding header file

namespace nsIrNec {

enum class state_t {
  pendingFrame,
  inHeaderMark,
  inHeaderSpace,
  inBitMark,
  inBitSpace,
  inRepeat,
  dataReady
};

// current state of the state machine
volatile state_t state = state_t::pendingFrame;
uint8_t ir_pin;                   // ir_pin must be an external interrupt pin
uint32_t frameStartAtMs = 0;      // for timing
uint32_t frameStartAtMs_last = 0; // for repeat
volatile uint32_t dataRaw = 0;    // raw data storage
uint32_t dataOut = 0;             // public data output variable
uint32_t bitSpaceStartAtUs = 0;   // for timing
uint8_t bitcount = 0;             // bit counter
uint32_t inHeaderSpaceAtUs = 0;   // for timing

void isr() {
  /*
     called by external interrupt
     tests timings are within tolerance range for noise immunity.
     sets status back to pendingFrame to drop a failed frame.
  */

  uint32_t ms = millis(); // current time in milliseconds
  uint32_t us = micros(); // current time in microseconds

  // isFalling - trigger was falling edge (inverted logic)
  bool isFalling = digitalRead(ir_pin);
  // isRising - trigger was rising edge  (inverted logic)
  bool isRising = !isFalling;

  if (ms - frameStartAtMs >= 150)  // more than 150mS since last edge
    state = state_t::pendingFrame; // force clean up of any failed frame

  if (state == state_t::pendingFrame) { // waiting for header mark
    frameStartAtMs = ms;                // mark the time of the frame start
    bitcount = 0;                       // reset bit counter
    dataRaw = 0;                        // clear raw data storage
    if (isRising) {                     // look for header mark
      state = state_t::inHeaderMark;    // move to next state
    }
  } else if (state == state_t::inHeaderMark) { // in header mark
    if (isFalling && ms - frameStartAtMs >= 7 && ms - frameStartAtMs <= 11) {
      state = state_t::inHeaderSpace; // spec = 9mS
      inHeaderSpaceAtUs = us;         // mark time of header space start
    } else
      state = state_t::pendingFrame;            // error so quit
  } else if (state == state_t::inHeaderSpace) { // in header space
    if (isRising && us - inHeaderSpaceAtUs >= 3500 &&
        us - inHeaderSpaceAtUs <= 5500) {
      state = state_t::inBitMark; // spec = 4.5mS
    } else if (isRising && us - inHeaderSpaceAtUs >= 1750 &&
               us - inHeaderSpaceAtUs <= 3250 &&
               ms - frameStartAtMs_last >= 90 &&
               ms - frameStartAtMs_last <= 130) { // spec = 2.5mS / 110mS
      state = state_t::inRepeat;                  // repeat frame
    } else
      state = state_t::pendingFrame; // error so quit
  } else if (state == state_t::inRepeat) {
    if (isFalling) {                        // end of repeat frame
      bitcount = 0;                         // reset bit counter
      state = state_t::dataReady;           // set data ready
      frameStartAtMs_last = frameStartAtMs; // update last frame time
      dataRaw = 0xFFFFFFFF;                 // set repeat code
    } else
      state = state_t::pendingFrame;        // error so quit
  } else if (state == state_t::inBitMark) { // in bit mark
    if (isFalling) {                        // look for bit space
      state = state_t::inBitSpace;          // move to next state
      bitSpaceStartAtUs = us;               // mark time of bit space start
    } else
      state = state_t::pendingFrame; // error so quit
  } else if (state == state_t::inBitSpace) {
    if (isRising) {               // look for next bit mark
      state = state_t::inBitMark; // move to next state
      if (us - bitSpaceStartAtUs > 1400 &&
          us - bitSpaceStartAtUs < 1900) { //  0 = 562uS ; 1 = 1688 uS
        // 1 found
        bitSet(dataRaw, bitcount);
      } else if (us - bitSpaceStartAtUs > 400 &&
                 us - bitSpaceStartAtUs < 750) { //  0 = 562uS ; 1 = 1688 uS
        // 0 found - do nothing
      } else
        state = state_t::pendingFrame; // error so quit

      if (++bitcount >= 32) {                 // all bits received
        bitcount = 0;                         // reset bit counter
        state = state_t::dataReady;           // set data ready
        frameStartAtMs_last = frameStartAtMs; // update last frame time
      }
    } else
      state = state_t::pendingFrame; // error so quit
  }
}

void begin(uint8_t intPin) {
  ir_pin = intPin;               // store the IR pin
  pinMode(ir_pin, INPUT_PULLUP); // set pin as input with pullup
  state = state_t::pendingFrame; // set initial state

  // attach the interrupt to the ISR
  attachInterrupt(digitalPinToInterrupt(ir_pin), isr, CHANGE);
}

void loop() {

  // convert raw data bytes (LSB first order) to output format
  if (state == state_t::dataReady) {
    dataOut = 0;                       // clear dataOut before populating
    for (uint8_t j = 0; j < 32; j++) { // bit 0 to bit 31
      bitWrite(dataOut, (31 - j), bitRead(dataRaw, j)); // reverse bit order
    }
    state = state_t::pendingFrame; // reset state for next frame
  }
}
} // namespace nsIrNec