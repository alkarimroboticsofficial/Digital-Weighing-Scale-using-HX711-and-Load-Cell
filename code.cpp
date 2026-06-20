#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "HX711.h"

// Screen configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C // Common I2C address for SSD1306

// Define custom I2C pins for OLED
const int I2C_SDA_PIN = 20;
const int I2C_SCL_PIN = 21;

// Define custom pins for HX711 (Remapped DT to pin 12)
const int LOADCELL_DOUT_PIN = 12;
const int LOADCELL_SCK_PIN = 13;

// FIX: Minus sign khatam karnay ke liye isay POSITIVE (+420.0) kar diya hy.
// Agar weight ab bhi sahi na ho, to code mein abs() function (line 82) isay khud positive rakhay ga.
const float CALIBRATION_FACTOR = 420.0; 

// Initialize hardware objects
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
HX711 scale;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Initialize custom I2C bus for the OLED
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  
  // Initialize OLED Display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  // Clear display buffer and show boot screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("Starting Scale...");
  display.display();
  
  // Initialize HX711 scale
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(CALIBRATION_FACTOR);
  
  display.clearDisplay();
  display.setCursor(10, 20);
  display.println("Taring scale...");
  display.println("Keep platform empty.");
  display.display();
  
  scale.tare(); // Resets scale to 0
  
  display.clearDisplay();
  display.setCursor(10, 20);
  display.println("Scale Ready!");
  display.display();
  delay(1000);
}

void loop() {
  display.clearDisplay();
  
  if (scale.is_ready()) {
    float weight_grams = scale.get_units(5); // Average 5 readings for stability
    
    // Convert grams to kilograms
    float weight_kg = weight_grams / 1000.0;
    
    // FIX 2: Agar calibration factor se bhi farq na paray, to abs() function use karein
    // Yeh kisi bhi minus value ko hamesha positive (+) mein convert kar deta hy
    weight_kg = abs(weight_kg);
    
    // Filter micro fluctuations close to zero
    if(weight_kg < 0.005) weight_kg = 0.000; 
    
    // Draw layout headers
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("DIGITAL SCALE");
    display.drawLine(0, 12, 128, 12, SSD1306_WHITE);
    
    // Print mass value on screen (using 3 decimal places for precision up to single grams)
    display.setTextSize(2);
    display.setCursor(10, 25);
    display.print(weight_kg, 3); 
    display.print(" kg");
    
    // Debug output to Serial Monitor
    Serial.print("Weight: ");
    Serial.print(weight_kg, 3);
    Serial.println(" kg");
  } else {
    display.setTextSize(1);
    display.setCursor(0, 20);
    display.println("HX711 Error!");
    display.println("Check Load Cell");
    Serial.println("HX711 not found. Check wiring.");
  }
  
  display.display(); // Push layout updates to the hardware screen
  delay(300); // UI refresh interval
}

