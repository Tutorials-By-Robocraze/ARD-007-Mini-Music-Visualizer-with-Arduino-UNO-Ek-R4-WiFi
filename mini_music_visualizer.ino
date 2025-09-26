// Include the library for the on-board LED matrix
#include <Arduino_LED_Matrix.h>

// --- START OF CALIBRATION ---
// Your custom values have been entered below.

const int SILENT_THRESHOLD = 525; // Your measured silent value
const int LOUD_THRESHOLD = 707;   // Your measured loud value

// --- END OF CALIBRATION ---


// Create an instance of the LED matrix object
ArduinoLEDMatrix matrix;

// Define the analog pin for the sound sensor
const int SOUND_SENSOR_PIN = A0;

// The frame buffer format required by the library.
uint32_t frame[3];

void setup() {
  // Start the Serial Monitor for debugging and calibration
  Serial.begin(9600);
  
  // Initialize the LED matrix
  matrix.begin();
}

void loop() {
  // 1. READ THE SENSOR
  int sensorValue = analogRead(SOUND_SENSOR_PIN);

  // The Serial.println line is commented out for best performance
  // Serial.println(sensorValue);

  // 2. MAP THE VALUE
  // This now uses your calibration values from the top of the code.
  int barHeight = map(sensorValue, SILENT_THRESHOLD, LOUD_THRESHOLD, 0, 8);
  barHeight = constrain(barHeight, 0, 8); // Ensure the value stays within the 0-8 range

  // 3. PREPARE THE VISUALS
  // Clear the frame buffer
  frame[0] = 0;
  frame[1] = 0;
  frame[2] = 0;

  // Fill the buffer from the bottom up based on the barHeight.
  if (barHeight >= 1) { frame[2] |= 0b11111111111100000000000000000000; } // Row 7 (Bottom)
  if (barHeight >= 2) { frame[2] |= 0b00000000000011111111000000000000; } // Row 6
  if (barHeight >= 3) { frame[1] |= 0b11111111000000000000000000000000; frame[2] |= 0b00000000000000000000111111110000; } // Row 5
  if (barHeight >= 4) { frame[1] |= 0b00000000111111110000000000000000; frame[2] |= 0b00000000000000000000000000001111; } // Row 4
  if (barHeight >= 5) { frame[1] |= 0b00000000000000001111111100001111; } // Row 3
  if (barHeight >= 6) { frame[0] |= 0b11111111000000000000000000000000; frame[1] |= 0b00000000000000000000000011110000; } // Row 2
  if (barHeight >= 7) { frame[0] |= 0b00000000111111111111000000000000; frame[1] |= 0b00000000000000000000000000000000; } // Row 1
  if (barHeight >= 8) { frame[0] |= 0b00000000000000000000111111111111; } // Row 0 (Top)


  // 4. DRAW TO THE MATRIX
  matrix.loadFrame(frame);

  // A small delay for smoother animation
  delay(30);
}