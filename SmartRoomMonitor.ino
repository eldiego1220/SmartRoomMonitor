// include the library code:
#include "pitches.h"
#include <dht_nonblocking.h>
#include <LiquidCrystal.h> 
#define DHT_SENSOR_TYPE DHT_TYPE_11
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

// initialize the library with the numbers of the interface pins
#define DEBUG 1
#define BLUE 3
#define GREEN 6
#define RED 5
static const int LIGHT_PIN = A0;
static const int SW_pin = 13; // digital pin connected to switch output
static const int X_pin = A1; // analog pin connected to X output
static const int Y_pin = A2; // analog pin connected to Y output
static const int DHT_SENSOR_PIN = 2;
static const int BUZZER_PIN = 4;
static const int LCD_RS_PIN = 7;
static const int LCD_E_PIN = 8;
static const int LCD_DB4_PIN = 9;
static const int LCD_DB5_PIN = 10;
static const int LCD_DB6_PIN = 11;
static const int LCD_DB7_PIN = 12;

LiquidCrystal lcd(LCD_RS_PIN, 
                  LCD_E_PIN, 
                  LCD_DB4_PIN, 
                  LCD_DB5_PIN, 
                  LCD_DB6_PIN, 
                  LCD_DB7_PIN);
DHT_nonblocking dht_sensor( DHT_SENSOR_PIN, DHT_SENSOR_TYPE );

// Melodies for buzzer
int startupMelody[] = {
    NOTE_C5, NOTE_E5, NOTE_G5, NOTE_C6
};
int alertMelody[] = {
    NOTE_C6, NOTE_C6, NOTE_C6
};
int shutdownMelody[] = {
    NOTE_C6, NOTE_G5, NOTE_E5, NOTE_C5
};
// int duration = 100;  // 100 miliseconds

// void setup() {
//   // set up the LCD's number of columns and rows:
//   lcd.begin(16, 2);
//   // Print a message to the LCD.
//   lcd.print("Annalisa 1.0");
//   #if DEBUG
//     // Serial monitor for debugging
//     Serial.begin( 9600);
//   #endif
// }

void setup() {
  #if DEBUG
    Serial.begin(9600);
    Serial.println("Boot complete");
  #endif

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  // Start up melody
  playMelody(startupMelody, ARRAY_SIZE(startupMelody), 100);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  digitalWrite(RED, LOW);     // ON
  digitalWrite(GREEN, HIGH);  // OFF
  digitalWrite(BLUE, LOW);    // ON

  // Boot screen line 1
  lcd.setCursor(0, 0);
  lcd.print("Booting");

  // Boot screen line 2
  lcd.setCursor(0, 1);
  lcd.print("System 1.0");

  delay(1200);

  // Add animated dots
  lcd.setCursor(8, 0);
  lcd.print("   "); // clear space

  for (int i = 0; i < 3; i++) {
    lcd.setCursor(8 + i, 0);
    lcd.print(".");
    delay(400);
  }

  delay(600);

  // Clear screen and show ready state
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System 1.0");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);

  // Change LED from green to lilac
  digitalWrite(RED, HIGH);
  digitalWrite(GREEN, LOW);
  digitalWrite(BLUE, HIGH);
}

extern int __heap_start, *__brkval;

int freeRam()
{
    int v;
    return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

static bool measure_environment( float *temperature, float *humidity )
{
  static unsigned long measurement_timestamp = millis( );

  /* Measure once every four seconds. */
  if( millis( ) - measurement_timestamp > 3000ul )
  {
    if( dht_sensor.measure( temperature, humidity ) == true )
    {
      measurement_timestamp = millis( );
      return( true );
    }
  }

  return( false );
}

void updateDisplay(float temperature, float humidity)
{
    lcd.setCursor(0,1);
    // clear second line
    lcd.print("                ");
    lcd.setCursor(0,1);

    lcd.print("T:");
    lcd.print(temperature,0);
    lcd.print((char)223);
    lcd.print("C ");

    lcd.print("H:");
    lcd.print(humidity,0);
    lcd.print("%");
}

void playMelody(int melody[], int noteCount, int duration)
{
    for (int thisNote = 0; thisNote < noteCount; thisNote++) {
    // pin4 output the voice, every scale is 0.1 sencond
      tone(BUZZER_PIN, melody[thisNote], duration);
      
      // Output the voice after several minutes
      delay(duration);
    }
}

void printEnvironment(float temperature, float humidity)
{
    Serial.print("T = ");
    Serial.print(temperature,1);
    Serial.print(" C, H = ");
    Serial.print(humidity,1);
    Serial.println("%");
}

void loop() {
  float temperature;
  float humidity;
  int free = freeRam();
  int used = 2048 - free;  // Uno has 2048 bytes SRAM

  // notes in the melody:
  int testMelody[] = {
    NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_C6};

  // set the cursor to column 0, line 1
  // (note: line 1 is the second row, since counting begins with 0):
  lcd.setCursor(0, 1);

  // Serial.print("X-axis: ");
  // Serial.print(analogRead(X_pin));
  // Serial.print("\n");
  // Serial.print("Y-axis: ");
  // Serial.println(analogRead(Y_pin));
  // delay(500);
  
  // Update light brightness
  int lightValue = analogRead(LIGHT_PIN);

  if (lightValue < 200) {
      // Dark room -> automatic night-light mode
      int brightness = map(lightValue, 0, 200, 0, 220);

      analogWrite(RED, brightness);
      analogWrite(GREEN, 0);
      analogWrite(BLUE, brightness);
  }
  else {
      // Normal/Bright room -> very dim lilac
      analogWrite(RED, 5);
      analogWrite(GREEN, 0);
      analogWrite(BLUE, 5);
  }


  // int lightValue = analogRead(LIGHT_PIN);

  // // Adjust lilac LED brightness based on room light
  // int brightness = map(lightValue, 0, 1023, 220, 0);

  // analogWrite(RED, brightness);
  // analogWrite(GREEN, 0);      // Green off
  // analogWrite(BLUE, brightness);

  // const char* lightStatus;

  // if (lightValue < 200) {
  //     lightStatus = "Dark";
  // }
  // else if (lightValue < 700) {
  //     lightStatus = "Normal";
  // }
  // else {
  //     lightStatus = "Bright";
  // }

  // print the stats
  if( measure_environment( &temperature, &humidity ) == true )
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("RAM:");
    lcd.print(2048 - freeRam());
    lcd.print("/");
    lcd.print(2048);

    updateDisplay(temperature, humidity);

    #if DEBUG
    Serial.print("RAM Used: ");
    Serial.print(used);
    Serial.print(" / 2048 bytes, Free: ");
    Serial.println(free);
    printEnvironment(temperature, humidity);
    // Serial.print("Status: ");
    // Serial.println(lightValue);
    // Serial.println(brightness);
    // Serial.print(lightStatus);
    #endif
    // playMelody(testMelody, sizeof(testMelody) / sizeof(testMelody[0]), 100);
  }
}


