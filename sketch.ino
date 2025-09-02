#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "icons.h"
#include "LED.h"
#include <JC_Button.h>

// Info for display
#define SCREEN_WIDTH        128 // OLED display width, in pixels
#define SCREEN_HEIGHT        64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET            4 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Buttons information
#define BUTTON_SELECT_1  3
Button select_left(BUTTON_SELECT_1);
#define BUTTON_SELECT_2 7
Button select_right(BUTTON_SELECT_2);
#define BUTTON_START  2
Button start(BUTTON_START);

// handle non blocking functions for measurement and LEDs
unsigned long previousMillis;  	// will store last time LED was updated
unsigned long currentMillis;    
#define updateMeasurement (2000)

// Led information
#define BLUE_LED 10
#define GREEN_LED 11
#define RED_LED 12
Flasher ledErrorMeasurement(RED_LED,updateMeasurement/(2*4),3*updateMeasurement/(2*4));
Flasher ledMeasuring(GREEN_LED,updateMeasurement/4, (3*updateMeasurement)/4);
//Flasher ledMeasuring(GREEN_LED,500, 1500);
LED ledPowerOn(GREEN_LED);
LED ledError(RED_LED);

// Variables del menú
int menuitem = 1;
int page = 1;

// Info for animations
#define FRAME_COUNT (sizeof(frames) / sizeof(frames[0]))
#define FRAME_WIDTH (48)
#define FRAME_HEIGHT (48)
int frame = 0;

// Variables for function calculate_resistor
const int OhmMeter = 0;  // analog input A0
const int R3 = 6;
const int R2 = 5;
const int R1 = 4;
float R = 0.00;
char _buffer[11];
char _unitBuffer[2];

// Variable for function voltage_calculator
const float scale = (5.0 / 1023.0) * ((390000.0 + 100000.0) / 100000.0); // (Vref/ADC_res) * (R1+R2)/R2
float voltage = 0.0;
#define ANALOG_PIN A1

void calculate_resistor() {
  float r1 = 0.00;
  float r_ref1 = 1000.00;
  float adc_value1 = 0.00;

  float r2 = 0.00;
  float r_ref2 = 10000.00;
  float adc_value2 = 0.00;

  float r3 = 0.00;
  float r_ref3 = 100000.00;
  float adc_value3 = 0.00;

  pinMode(R1, INPUT);
  pinMode(R2, OUTPUT);
  pinMode(R3, INPUT);
  digitalWrite(R2, HIGH);
  delay(100);
  for (int i = 0; i < 20; i++) {
    adc_value2 = adc_value2 + analogRead(OhmMeter);
    delay(3);
  }

  adc_value2 = adc_value2 / 20;

  pinMode(R1, OUTPUT);
  pinMode(R2, INPUT);
  pinMode(R3, INPUT);
  digitalWrite(R1, HIGH);
  delay(100);

  for (int i = 0; i < 20; i++) {
    adc_value1 = adc_value1 + analogRead(OhmMeter);
    delay(3);
  }

  adc_value1 = adc_value1 / 20;

  pinMode(R1, INPUT);
  pinMode(R2, INPUT);
  pinMode(R3, OUTPUT);
  digitalWrite(R3, HIGH);
  delay(100);

  for (int i = 0; i < 20; i++) {
    adc_value3 = adc_value3 + analogRead(OhmMeter);
    delay(3);
  }

  adc_value3 = adc_value3 / 20;

  if (adc_value1 < 1022.90) {
    r1 = (adc_value1 * r_ref1) / (1023 - adc_value1);
  }

  if (adc_value2 < 1022.90) {
    r2 = (adc_value2 * r_ref2) / (1023 - adc_value2);
  }


  if (adc_value3 < 1022.90) {
    r3 = (adc_value3 * r_ref3) / (1023 - adc_value3);
  }

  if (r2 >= 0) {
    if (r2 < 1000 && r2 >= 0) {
      R = r1;  // Switch to low range
    } else if (r2 > 100000) {
      R = r3;  // Switch to high range
    } else {
      R = r2;
    }
  }

  if (adc_value1 > 1022 && adc_value2 > 1022) R = 5000000;

  if (R < 90.0) {
    strcpy(_buffer, "Under Load");
    strcpy(_unitBuffer, "");
  } else if (R < 1000.0){ 
    sprintf(_buffer, "%03u.%1u", (uint16_t)R, (uint16_t)(R * 10) % 10);
    strcpy(_unitBuffer, "");
  } else if (R < 10000.0) {
    sprintf(_buffer, "%1u.%03u", (uint16_t)(R / 1000), (uint16_t)R % 1000);
    strcpy(_unitBuffer, "k");
  } else if (R < 100000.0) {
    sprintf(_buffer, "%02u.%02u", (uint16_t)(R / 1000), (uint16_t)(R / 10) % 100);
    strcpy(_unitBuffer, "k");
  } else if (R < 1000000.0) {
    sprintf(_buffer, "%03u.%1u", (uint16_t)(R / 1000), (uint16_t)(R / 100) % 10);
    strcpy(_unitBuffer, "k");
  } else if (R < 5000000.0) {
    sprintf(_buffer, "%1u.%03u", (uint16_t)(R / 1000000), (uint16_t)(R / 1000) % 1000);
    strcpy(_unitBuffer, "M");
  } else if (R > 3000000.0) {
    strcpy(_buffer, "Over  Load");
    strcpy(_unitBuffer, "");
  }
  Serial.print(_buffer);
  Serial.print(_unitBuffer);
  Serial.println("ohm");

  // OLED display code
  //display.setFont(&FreeSans9pt7b);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  // display basic info
  if (R>3000000.0 || R<90.0) {
    display.drawBitmap(46, 2, epd_bitmap_icons8_information_36, 36, 36, 1);
    display.setCursor(6, 48); // cursor buffer
  } else{
    display.drawBitmap(23, 0, resistorBorder, 83, 23, 1);
    display.drawBitmap(115, 49, epd_bitmap_ohm, 15, 15, 1);
    display.setCursor(102,50);
    display.print(_unitBuffer);
    display.setTextSize(3);
    display.setCursor(0, 43); // cursor buffer
  }
  // display buffer
  display.print(_buffer);

  display.display();
}

void voltageCalculator() {
  // Read analog values from pin
  int adc_value1 = analogRead(ANALOG_PIN);

  for (int i = 0; i < 20 ; i++) 
  { 
    adc_value1 = adc_value1 + analogRead(ANALOG_PIN); 
    delay(3); 
  } 

  adc_value1 = adc_value1 / 20; 

  voltage = adc_value1 * scale;

  sprintf(_buffer, "%u.%1u", (unsigned int)voltage, ((unsigned int)(voltage*10))%10);
  strcpy(_unitBuffer, "V");
  Serial.print(_buffer);
  Serial.println(_unitBuffer);
  // OLED display code
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(3);
  display.setCursor(9, 43); // cursor for number
  display.print(_buffer);
  display.drawBitmap(115, 49, epd_bitmap_volt, 15, 15, 1);
  display.drawBitmap(48, 2, epd_bitmap_icons8_voltage_32, 32, 32, 1);

  display.display();
}

void displayResult(int selector){   // check to see if it's time to change the display 
  if((currentMillis - previousMillis >= updateMeasurement)) {
    previousMillis = currentMillis;  // Remember the time
    switch (selector){
      case 2:
        calculate_resistor();  // Update the value of resistor
        break;
      case 1:
        voltageCalculator();  // Update value of resistor
        break;
    }
  }
}

void startAnimation(){
  for (int i = 0; i < (FRAME_COUNT); i++){
    display.drawBitmap(40, 8, frames[frame], FRAME_WIDTH, FRAME_HEIGHT, 1);
    display.display();
    frame = (frame + 1) % (FRAME_COUNT);
    display.clearDisplay();
  }
}

void handleLed()  {
  ledErrorMeasurement.setTo(HIGH); 
  //ledMeasuring.setTo(LOW);

  if (_buffer[0] == 'O' || _buffer[0] == 'U' || (_buffer[0] == '0' && _buffer[2] == 0)) { 
    // when error, flash red
    ledMeasuring.setTo(HIGH);
    ledErrorMeasurement.Update();
  } else {
    ledErrorMeasurement.setTo(HIGH);
    ledMeasuring.Update();
  }
}

void setup() {
  Serial.begin(9600);
  Serial.println("Turning on");
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    LED ledError(RED_LED);
    ledError.setTo(LOW);
    for (;;);
  } 
  Serial.println("  Screen ready");
  display.clearDisplay();
  ledPowerOn.setTo(LOW);
  select_left.begin();
  select_right.begin();
  startAnimation();
  display.display();
  ledPowerOn.setTo(HIGH);
  Serial.println("Done");
}

void loop() {
  // Read buttons 
  select_left.read();
  select_right.read();
  currentMillis = millis();
  if (select_left.wasPressed() || select_right.wasPressed()){
    currentMillis+=updateMeasurement;
    handleLed();
  }
  if (select_left.isPressed()) {
    displayResult(2);
  } else {
    displayResult(1);
  }
  handleLed();

}



