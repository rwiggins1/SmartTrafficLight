/**
 * Smart Traffic Light
 *
 * This project is suppose to mimic a traffic light motion detection system
 *
 * When Motion is detected a green LED turns on. (Like a green traffic light)
 * When motion is no longer detected (meaning no cars) a yellow LED is turned on
 * Then after half a second a red LED is turned on. (Like a red light)
 **/

#include <cstdint>


// Where each pin is
#define green_led_pin 0
#define yellow_led_pin 5
#define red_led_pin 4
#define pir_pin 3

int wasMotion = 0;  // 0 = no motion previously, 1 = motion previously
// Ports
volatile uint8_t* DDPRTB = (uint8_t*) 0x24; // Data Direction Register B
volatile uint8_t* DDPRTD = (uint8_t*) 0x2A; // Data Direction Register D

volatile uint8_t* PRTB = (uint8_t*) 0x25; // PORT B Data Register 
volatile uint8_t* PRTD = (uint8_t*) 0x2B; // PORT D Data Register

/**
 * Setup Logic
 *
 * Calibrate sensor for designated time (in seconds)
 * Set Data direction registers
 **/
void setup()
{
  int sensorCalibrationTime = 30;
  Serial.begin(9600);

  //pinMode(green_led_pin, OUTPUT);
  *DDPRTB = (1 << green_led_pin);
  
  //pinMode(yellow_led_pin, OUTPUT);
  *DDPRTD |= (1 << yellow_led_pin);
  
  //pinMode(red_led_pin, OUTPUT);
  *DDPRTD |= (1 << red_led_pin);
  
  //pinMode(pir_pin, INPUT);
  volatile uint8_t* DDPRTD = (uint8_t*) 0x2A;
  *DDPRTD &= ~(1 << pir_pin);

  for (int i = 0; i < sensorCalibrationTime; i++) {
    Serial.print("Calibrating... (");
    Serial.print(i);
    Serial.println(" secs)");
    delay(1000);
  }

  Serial.println("Calibration Complete");
  
  //digitalWrite(red_led_pin, HIGH);
  *PRTD |= (1 << red_led_pin);
}

/**
 * Loop Logic
 *
 * If motion is detected turn off red LED and turn on green led.
 * When motion is no longer detected turn off green LED, turn on yellow LED for 1.5 seconds
 * then turn red LED back on
**/
void loop() {
  //int motion = digitalRead(pir_pin);
  volatile uint8_t* motion = (volatile uint8_t*)0x29;
  
  if ((*motion & (1 << 3)) == (1 << 3)) {
    if (wasMotion == 0) {
      //digitalWrite(red_led_pin, LOW);
      *PRTD &= (0 << red_led_pin);
      
      //digitalWrite(yellow_led_pin, LOW);
      *PRTD |= (0 << yellow_led_pin);
      
      //digitalWrite(green_led_pin, HIGH);
      *PRTB = (1 << green_led_pin);
      
      wasMotion = 1;
    }
  } else {
    if (wasMotion == 1) {
      //digitalWrite(green_led_pin, LOW);
      *PRTB &= (0 << green_led_pin);
      
      //digitalWrite(yellow_led_pin, HIGH);
      *PRTD |= (1 << yellow_led_pin);
      delay(1500);
      //digitalWrite(yellow_led_pin, LOW);
      *PRTD &= (0 << yellow_led_pin);
      //digitalWrite(red_led_pin, HIGH);
      *PRTD |= (1 << red_led_pin);
      wasMotion = 0;
    }
  }

  delay(100); // Prevent rapid state flickering
}
