#include <Arduino_BuiltIn.h>
#include <LiquidCrystal.h>
#include "dht.h"

#define LED 13
#define LCD_RS 12
#define LCD_ENABLE 11
#define LCD_D4 5
#define LCD_D5 4
#define LCD_D6 3
#define LCD_D7 2
#define TACTILE_BUTTON 8
#define DHT11_3PIN_PIN 9

dht DHT;
LiquidCrystal lcd(LCD_RS, LCD_ENABLE, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
double displayTemp = 0.0;
double displayHumidity = 0.0;

class TemperatureAndHumidity {
  public:
    static int getMode(){
      return digitalRead(LED);
    }

    static void setMode(int mode){
      digitalWrite(LED, mode);
    }

    static void toggleMode(){
      int currentReading = TemperatureAndHumidity::getMode();
      if(currentReading == HIGH) TemperatureAndHumidity::setMode(LOW);
      if(currentReading == LOW) TemperatureAndHumidity::setMode(HIGH);
    }

    static double getTemperature(dht DHT){
      return DHT.temperature;
    }

    static double getHumidity(dht DHT){
      return DHT.humidity;
    }
};

class Renderer {
  public:
    static void initialize(LiquidCrystal &lcd){
      uint8_t lcdCols = 16;
      uint8_t lcdRows = 2;
      lcd.begin(lcdCols, lcdRows);
    }

    static void render(LiquidCrystal &lcd, dht DHT){
      int isOk = DHT.read11(DHT11_3PIN_PIN);
      if(isOk != DHTLIB_OK) return;

      lcd.clear();
      int tempMode = TemperatureAndHumidity::getMode();
      double currentTemp = TemperatureAndHumidity::getTemperature(DHT);
      double currentHumidity = TemperatureAndHumidity::getHumidity(DHT);

      if(tempMode == LOW) displayTemp = currentTemp;
      if(tempMode == HIGH) displayTemp = (currentTemp * 9/5) + 32;
      displayHumidity = currentHumidity;

      lcd.setCursor(0,0); 
      lcd.print(displayTemp);
      lcd.print((char)223);
      tempMode == LOW ? lcd.print(" C") : lcd.print(" F");

      lcd.setCursor(0,1);
      lcd.print(displayHumidity);
      lcd.print("%");
      lcd.print(" Humidity");
    }
};

void environmentListener(LiquidCrystal &lcd, dht DHT, double oldTemp, double oldHumidity){
  if(oldTemp != TemperatureAndHumidity::getTemperature(DHT)) {
    Renderer::render(lcd, DHT);
    return;
  }
  if(oldHumidity != TemperatureAndHumidity::getHumidity(DHT)) Renderer::render(lcd, DHT);
}

void setup() {
  pinMode(TACTILE_BUTTON, INPUT);
  pinMode(LED, OUTPUT);
  Renderer::initialize(lcd);
  Renderer::render(lcd, DHT);
}

void loop() {
  environmentListener(lcd, DHT, displayTemp, displayHumidity);

  if(digitalRead(TACTILE_BUTTON) == HIGH){
    TemperatureAndHumidity::toggleMode();
    Renderer::render(lcd, DHT);
  }

  delay(500);
}