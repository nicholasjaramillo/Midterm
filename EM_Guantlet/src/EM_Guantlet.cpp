/* 
 * Project Midterm
 * Author: Nicholas Jaramillo
 * Date: 3/3/2026
 * 
 */

#include "Particle.h"
#include "Button.h"
#include "neopixel.h"
#include "Colors.h"
#include "wemo.h"
#include "Adafruit_GFX.h"
#include "Adafruit_SSD1306.h"
#include "IoTClassroom_CNM.h"
SYSTEM_MODE(MANUAL);

SYSTEM_THREAD(DISABLED);

const int PIXELCOUNT = (24);
const int OLED_RESET=-1;
const int MYWEMO = 2;
const int BULB=3; 

int Pixel = 0;
int startPixel = 0;
int endPixel = 24;
int COLOR;
int pixelNumber;
int reads;
int brightness;
int ions;

bool onOff;

void pixelFill(int startPixel,int endPixel, const int COLOR);
void ionMan(int ions, int brightness, int startPixel, int endPixel, const int cyan);
void startUp(int onOff);
Button wemo(A2);


Adafruit_NeoPixel pixel (PIXELCOUNT,SPI1,WS2812B);
Adafruit_SSD1306 display(OLED_RESET);

void setup(){
  pixel.begin();
  pixel.show(); 
  Serial.begin (9600);
  //waitFor(Serial.isConnected,10000);
  startUp(onOff);

}



void loop() {
  reads = analogRead(A1);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(WHITE);
  display.setCursor(0,25);
  display.printf("%i\n",reads);
  display.display();

ionMan(ions, brightness, startPixel, endPixel, cyan);

  if (wemo.isClicked()) {
  onOff = !onOff;
  }
  if (onOff){
  wemoWrite(MYWEMO, HIGH);
  setHue(BULB,true,HueIndigo,230,255);
  }
  else {
  wemoWrite(MYWEMO, LOW);
  setHue(BULB,!true,HueIndigo,100,220);
  }
}




void pixelFill(int startPixel,int endPixel, const int cyan){
    for (pixelNumber = startPixel; pixelNumber <= endPixel; pixelNumber++){    
      pixel.setPixelColor(pixelNumber,cyan);
      pixel.setBrightness(25);    
      pixel.show();
      delay(200);
    }  
}


void ionMan(int ions, int brightness, int startPixel, int endPixel, const int cyan){
for (pixelNumber = startPixel; pixelNumber <= endPixel; pixelNumber++){  
ions = analogRead(A1);
brightness = 0.0501*ions+50;
pixel.setPixelColor(pixelNumber,cyan);
pixel.setBrightness(brightness);   
}
delay(70);
pixel.show();
}

void startUp(int onOff){
  Serial.begin(9600);
  waitFor(Serial.isConnected,15000);
  WiFi.on();
  WiFi.clearCredentials();
  WiFi.setCredentials("IoTNetwork");
  WiFi.connect();
  while(WiFi.connecting()) {
  Serial.printf(".");
  }
  Serial.printf("\n\n");
while(!wemo.isClicked()) {
display.clearDisplay();
display.setTextSize(3);
display.setTextColor(WHITE);
display.setCursor(0,25);
display.printf("IDLE\n");
display.display();
delay(500);
for (pixelNumber = startPixel; pixelNumber <= endPixel; pixelNumber++){  
pixel.setPixelColor(pixelNumber,salmon);
pixel.setBrightness(25);    
}
pixel.show();
}  
  pixel.clear();
  pixelFill(startPixel,endPixel,cyan);
 
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(WHITE);
  display.setCursor(0,25);
  display.printf("!READY!\n");
  display.display();
  delay(1000);
}


