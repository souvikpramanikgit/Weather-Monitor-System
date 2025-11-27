#include <SimpleDHT.h>
#include <LiquidCrystal_I2C.h>

#if defined(ARDUINO) && ARDUINO >= 100
#define printByte(args)  write(args);
#else
#define printByte(args)  print(args,BYTE);
#endif

// #include <SoftwareSerial.h>

// #define BLYNK_TEMPLATE_ID "XXXXXXXXXXXXXXXX"
// #define BLYNK_TEMPLATE_NAME "Weather Monitor"
// #define BLYNK_AUTH_TOKEN "YYYYYYYYYYYYYYYYYY"

// #include <ESP8266_Lib.h>
// #include <BlynkSimpleShieldEsp8266.h>

// #include <Wire.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_SSD1306.h>


// #define OLED_WIDTH 128 // OLED display width, in pixels
// #define OLED_HEIGHT 32 // OLED display height, in pixels


// #define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
// #define SCREEN_ADDRESS 0x3C

// Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);

const int pinDHT11 = 8; 
SimpleDHT11 dht11(pinDHT11);

LiquidCrystal_I2C lcd(0x27,16,2);


bool showTemp=true,showHumid=true;
byte temperature=0,humidity=0;
byte minTemp=99,maxTemp=0;
byte minHumidity=99,maxHumidity=0;

typedef enum LCD_STATE{
  MAIN=0,
  TEMP=1,
  HUMID=2
} LCD_STATE;

int totalLcdStates = 3;
LCD_STATE curLcdState = MAIN;



// SoftwareSerial ESPserial(5, 6);

// char* ssid = "Soumyabrata M";
// char* password = "hifiwithmywifi"; 
// char* auth = BLYNK_AUTH_TOKEN;


byte tempChar[4][8]={{B00000, B00001, B00010, B00100, //Row 0, Col 2
                  B00100, B00100, B00100, B00111,},
                  {B00111, B00111, B00111, B01111, //Row 1, Col 2
                  B11111, B11111, B01111, B00011,},
                  {B00000, B10000, B01011, B00100, //ROW 0, Col 3
                  B00111, B00100, B00111, B11100,},
                  {B11111, B11100, B11100, B11110, //Row 1, Col 3
                  B11111, B11111, B11110, B11000,}
                  };

byte humChar[4][8]={{ B00000, B00001, B00011, B00011, 
                    B00111, B01111, B01111, B11111},
                  {
                    B11111, B11111, B11111, B01111, 
                    B00011, B00000, B00000, B00000
                  },
                  {
                    B00000, B10000, B11000, B11000, 
                    B11100, B11110, B11110, B11111
                  },
                  {
                    B11111, B11111, B11111, B11110,
                    B11100, B00000, B00000, B00000
                  }
                  };


void print_icons(){

  if(curLcdState==MAIN || curLcdState==TEMP){
    lcd.setCursor(0, 0);
    lcd.printByte(0);
    lcd.setCursor(0, 1);
    lcd.printByte(1);
    lcd.setCursor(1, 0);
    lcd.printByte(2);
    lcd.setCursor(1, 1);
    lcd.printByte(3);
  }

  if(curLcdState==MAIN || curLcdState==HUMID){
    int startCol=8;
    if(curLcdState!=MAIN){
      startCol=0; 
    }

    lcd.setCursor(startCol, 0);
    lcd.printByte(4);
    lcd.setCursor(startCol, 1);
    lcd.printByte(5);
    lcd.setCursor(startCol+1, 0);
    lcd.printByte(6);
    lcd.setCursor(startCol+1, 1);
    lcd.printByte(7);
  }
}

void lcd_setup(){
  lcd.init();
  lcd.backlight();
  Serial.println("LCD init");

  lcd.createChar(0, tempChar[0]);
  lcd.createChar(1, tempChar[1]);
  lcd.createChar(2, tempChar[2]);
  lcd.createChar(3, tempChar[3]);
  lcd.createChar(4, humChar[0]);
  lcd.createChar(5, humChar[1]);
  lcd.createChar(6, humChar[2]);
  lcd.createChar(7, humChar[3]);

  showWeather();
}





// ESP8266 for connecting to wifi
// ESP8266 wifi(&ESPserial);


// Control access
// bool isBlynk=false;
bool isWeather=true;
bool isLcd = true;

void setup() {
  // 9600
  Serial.begin(115200);


  // if(isBlynk){
  //   // 115200
  //   ESPserial.begin(115200);
  //   delay(1000);


  //   // ESPserial.println("AT+RST"); 

  //   Blynk.begin(auth, wifi, ssid, password,"blynk.cloud", 80);
  //   Serial.println("Blynk Init");
  // }
  

  initLcdWeather();

  
}


void initLcdWeather(){
  if(isLcd){
    lcd_setup();
  }
  updateShowWeather();
}


void updateShowWeather(){
  if(isWeather){
    getTempHumidity();
    showWeather();
  }
}

void showWeather(){
  
  lcd.clear();
  print_icons();
  if(curLcdState==MAIN || curLcdState==TEMP){
    String tempString = "HOT";
    if(temperature<=24){
      tempString="COLD";
    }
    else if(temperature<=36){
      tempString="MID";
    }

    lcd.setCursor(3, 0);
    lcd.print(temperature);
    lcd.print("\337C");

    lcd.setCursor(3,1);
    lcd.print(tempString);

    if(curLcdState==TEMP){
      lcd.setCursor(8, 0);
      lcd.print("Max ");
      lcd.print(maxTemp);
      lcd.print("\337C");

      lcd.setCursor(8, 1);
      lcd.print("Min ");
      lcd.print(minTemp);
      lcd.print("\337C");
    }
  }
  



  if(curLcdState==MAIN || curLcdState==HUMID){
    int curRow=11;
    if(curLcdState!=MAIN){
      curRow=3;
    }
    String humidString = "HIGH";

    if(humidity<30){
      humidString="LOW";
    }
    else if(humidity<=60){
      humidString="MID";
    }
    
    lcd.setCursor(curRow, 0);
    lcd.print(humidity);
    lcd.print("%");

    lcd.setCursor(curRow, 1);
    lcd.print(humidString);

    if(curLcdState==HUMID){
      lcd.setCursor(8, 0);
      lcd.print("Max ");
      lcd.print(maxHumidity);
      lcd.print("%");

      lcd.setCursor(8, 1);
      lcd.print("Min ");
      lcd.print(minHumidity);
      lcd.print("%");
    }
  }
  
  
}


void getTempHumidity(){
  int err = SimpleDHTErrSuccess;
  if ((err = dht11.read(&temperature, &humidity, NULL)) != SimpleDHTErrSuccess) {
    Serial.println("Error Updating Weather!");
    return;
  }
  Serial.print("Temperature: ");
  Serial.println(temperature);
  Serial.print("Humidity: ");
  Serial.println(humidity);

  minTemp=min(temperature,minTemp);
  maxTemp=max(temperature,maxTemp);
 
  minHumidity=min(humidity,minHumidity);
  maxHumidity=max(humidity,maxHumidity);
}




// BLYNK_WRITE(V0) {
//     int value = param.asInt();  // Read the value sent from the Blynk app (integer format)
//     Serial.print("Received value from Blynk: ");
//     Serial.println(value);

//     showTemp=(bool)value;

//     lcd.clear();
//     showWeather();
// }


unsigned long weather_last_updated=millis();
unsigned long  lcd_state_last_updated = millis();

void cycleLcdState(){
  if(millis()-lcd_state_last_updated>5000){

    lcd_state_last_updated = millis();
    curLcdState = (curLcdState+1)%totalLcdStates;
    showWeather();
  }
}


void loop() {
  // if(isBlynk){
  //   Blynk.run();
  // }

  if(isWeather){
    if(millis()-weather_last_updated>3000){
      // updateShowWeather();
      getTempHumidity();
      weather_last_updated=millis();
    }
  }


  if(isLcd){
    cycleLcdState();
  }
  delay(500);
}