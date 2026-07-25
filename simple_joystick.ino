#include <Wire.h>

#include "display.h"

// I2C_ADDR's
#define SH1107_ADDR   0x3C // Address 0x3C default

// Pins
static const uint8_t axes_pins[] = {18, 17};
static const int16_t axes_scale[]  = {16, 16};
static const uint8_t axes_size = sizeof(axes_pins) / sizeof(axes_pins[0]);

static const uint8_t buttons_pins[] = {16, 9, 6, 5};
static const uint8_t buttons_size = sizeof(buttons_pins) / sizeof(buttons_pins[0]);

// Devices
Adafruit_SH1107 display = Adafruit_SH1107(64, 128, &Wire);
bool display_installed = false;

DisplayJoystick displayJoystick(&display);

void setup() {
  // Start serial
  Serial.begin(115200);

  // Allow time for the display to power up and communications to begin
  delay(1000);

  // Setup axes pins
  for (uint8_t i = 0; i < axes_size; i++) {
    pinMode(axes_pins[i], INPUT);
  }

  // Setup button pins
  for (uint8_t i = 0; i < buttons_size; i++) {
    pinMode(buttons_pins[i], INPUT_PULLUP);
  }

  // Connect to OLED Display
  if (!display.begin(SH1107_ADDR, true)) {
    Serial.println("Couldn't find display!");
  } else {
    display_installed = true;
    Serial.println("OLED configured.");
  }

  // Setup display
  if(display_installed) {
    display.display();  // I believe this shows the adafruit splash
    delay(1000);

    // Clear the buffer.
    display.clearDisplay();
    display.display();

    // Setup display to show joystick data
    display.setRotation(0);
    display.setTextSize(1);
    display.cp437(true);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0,0);
    display.print("Starting!");
    display.display(); // actually display all of the above

    displayJoystick.draw();
  }

  Serial.println("Setup complete!");
}

void loop() {
  // Read axes values from sources
  int32_t axis_values[axes_size] = {0};
  Serial.print("axes ["); 
  for (uint8_t i = 0; i < axes_size; ++i) {
    axis_values[i] = analogRead(axes_pins[i]);
    Serial.print(axis_values[i]); 
    if(i < axes_size - 1) Serial.print(", ");
  }
  Serial.println("]"); 

  // Normalize axes values to -32767 to 32767 with center at 0 (16 bit) 
  for (uint8_t i = 0; i < axes_size; ++i) {
    axis_values[i] = (axis_values[i] - 2048) * axes_scale[i];
    axis_values[i] = std::clamp(axis_values[i], -32767L, 32767L);
  }
  
  // Read buttons values from sources
  bool button_values[buttons_size] = {false};
  Serial.print("buttons [");   
  for (uint8_t i = 0; i < buttons_size; ++i) {
    button_values[i] = !digitalRead(buttons_pins[i]);
    Serial.print(button_values[i]); 
    if(i < buttons_size - 1) Serial.print(", ");
  }
  Serial.println("]"); 

  // Update Display
  if(display_installed) {
    displayJoystick.update(axis_values, button_values);
  }

}


