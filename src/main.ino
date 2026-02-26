/*###############   DEFINE PACKAGES & INCLUDES & OBJECTS   ###############*/

#include <stdio.h>
#include <pthread.h>

#include <Arduino_GFX_Library.h>

#include <WiFi.h>
#include <WiFiClientSecure.h>

#include "" // insert file path to arduino secrets file

/*###############   DEFINE TFT PINS &  GFX OBJECT   ###############*/

//you may need to change the pin numbers

#define TFT_CS 5
#define TFT_DC 2
#define TFT_MOSI 11
#define TFT_CLK 12
#define TFT_RST 4
#define TFT_MISO 1

Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS);
Arduino_GFX *gfx = new Arduino_ILI9341(bus, TFT_RST);


/*###############   DEFINE BUTTON PINS & STATES  ###############*/

//you may need to change the pin numbers

#define BUTTON_PIN_7 7
#define BUTTON_PIN_8 8
#define BUTTON_PIN_9 9

int currentState_7;
int currentState_8;
int currentState_9;

int lastState_7 = HIGH;
int lastState_8 = HIGH;
int lastState_9 = HIGH;


/*###############   DEFINE DEFAULT VARIABLES   ###############*/

//wifi
const char* ssid = SSID;
const char* pass = PASS;
WiFiClient client;


//time
const int year = NUM_YEAR;

const char* ntp_server = "pool.ntp.org";
const long gmt_off_set_sec = 0;
const int daylight_off_set_sec = 0;

int hour = 0;
int minute = 0;
int seconds = 0;

int day = 0;
int month = 0;


//misc
int quote_index = 0;

//recieve logs from server or not and value returned from server
bool recieve = true;
char* value = "";

// thread variables
pthread_t thread1;
bool run = true;


/*###############   FUCNTONALITY FUNCTIONS   ###############*/

void* update_tq_loop(void* args){
  while (true){
    while (run == true){
      struct tm timeinfo;

      if (getLocalTime(&timeinfo)) {

        minute = timeinfo.tm_min;
        hour = timeinfo.tm_hour;
        seconds = timeinfo.tm_sec;

        day = timeinfo.tm_mday;
        month = timeinfo.tm_mon + 1;
      }

      gfx->setTextSize(2);
      gfx->setTextColor(0xF800);
      gfx->fillRect(207, 13, 100, 22, 0x0);
      gfx->setCursor(210, 16);
      gfx->printf("%02d/%02d/%02d",
                day,
                month,
                year
      );

      
      gfx->fillRect(240, 36, 68, 19, 0x0);
      gfx->setCursor(246, 38);
      gfx->printf("%02d:%02d",
                hour,
                minute
      );


      gfx->fillRect(19, 69, 205, 146, 0x1F);
      gfx->setTextColor(0xFFFF);
      gfx->setTextSize(2);

      quote_index = rand() % 5;
      if (quote_index == 0){
        quote_index += 1;
      }

      if (quote_index == 1){

        gfx->setCursor(22, 79);
        gfx->println("Believe you can");

        gfx->setCursor(22, 123);
        gfx->println("and your half");

        gfx->setCursor(23, 169);
        gfx->println("way there.");

      } else if (quote_index == 2){

        gfx->setCursor(22, 79);
        gfx->println("its better to");

        gfx->setCursor(22, 101);
        gfx->println("be absolutely");

        gfx->setCursor(23, 123);
        gfx->println("ridiculous than");

        gfx->setCursor(23, 145);
        gfx->println("be absolutely");

        gfx->setCursor(22, 169);
        gfx->println("boring.");


      } else if (quote_index == 3){

        gfx->setCursor(22, 79);
        gfx->println("It is better to");

        gfx->setCursor(22, 101);
        gfx->println("be hated for");

        gfx->setCursor(23, 123);
        gfx->println("what you are.");

        gfx->setCursor(23, 145);
        gfx->println("than to be loved");

        gfx->setCursor(22, 169);
        gfx->println("for what you");

        gfx->setCursor(23, 192);
        gfx->println("are not.");

      } else if (quote_index == 4){

        gfx->setCursor(22, 79);
        gfx->println("I have not");

        gfx->setCursor(22, 101);
        gfx->println("failed.");

        gfx->setCursor(23, 123);
        gfx->println("I have just");

        gfx->setCursor(23, 145);
        gfx->println("found 10,000");

        gfx->setCursor(22, 169);
        gfx->println("ways that");

        gfx->setCursor(23, 192);
        gfx->println("dont work.");

      } else {

        gfx->println("Something gone wrong");
        gfx->println(quote_index);
      }


      int delay_secs = 59 - seconds;
      int delay_time = delay_secs * 1000;

      delay(delay_time);

      if (quote_index == 6){
        quote_index = 1;
      }

      seconds = 0;

      if (minute == 60) {
        hour += 1;
        minute = 0;
      } else {
        minute = minute + 1;
      }
    }
  }
  
  return NULL;
}

/*###############   CREATE GUI's FOR DIFFERENT PAGES   ###############*/

void settings_gui_create(){

  gfx->drawRect(10, 10, 301, 220, 0xFFFF);

  gfx->setTextColor(0xFFFF);
  gfx->setTextSize(2);
  gfx->setTextWrap(false);
  gfx->setCursor(15, 18);
  gfx->printf("Server Ip: %s", SERVER_IP);

  gfx->setCursor(15, 43);
  if (SERVER_PASS){
    gfx->println("Server Pass: ********");
  } else {
    gfx->println("Server Pass: NO PASS FOUND");
  }

  gfx->setCursor(15, 88);
  gfx->printf("Wifi SSID: %s", ssid);

  gfx->setCursor(15, 115);
  gfx->printf("Wifi Pass:");

  gfx->setCursor(15, 136);
  gfx->println(pass);


  gfx->setCursor(15, 191);
  gfx->printf("2 digit year: %2d", year);

}


void main_gui_create() {

  gfx->fillScreen(0x0);

  gfx->setTextColor(0xFFFF);
  gfx->setTextSize(2);
  gfx->setTextWrap(false);
  gfx->setCursor(14, 35);
  gfx->println("<-Logs|Settings->");

  gfx->drawRect(10, 10, 300, 220, 0xFFFF);

  gfx->setCursor(18, 14);
  gfx->println("-- Home --");

  gfx->setTextColor(0xF800);
  gfx->setCursor(210, 16);
  gfx->println("##/##/##");

  gfx->setCursor(246, 38);
  gfx->println("##:##");

  gfx->fillRect(19, 69, 205, 146, 0x1F);

  gfx->fillRect(231, 69, 72, 76, 0x7E8);

  gfx->drawRect(231, 151, 72, 63, 0xFFFF);

  gfx->drawLine(11, 58, 309, 58, 0xFFFF);

  gfx->setTextSize(1);
  gfx->setCursor(236, 157);
  gfx->println("Github:");

  gfx->setCursor(236, 172);
  gfx->println("genrl-apex");

}


void logs_gui_create(){

  client.connect(SERVER_IP, PORT);

  gfx->fillScreen(0x0);
  gfx->setTextColor(0xFFFF);
  gfx->setTextSize(1);
  gfx->setTextWrap(true);
  gfx->setCursor(0, 0);

  recieve = true;

  while (recieve == true){
    
    if (client.available()) {
      String msg = client.readStringUntil('\n');
      gfx->println(msg);
    }

    currentState_7 = digitalRead(BUTTON_PIN_7);

    if(lastState_7 == LOW && currentState_7 == HIGH){
      recieve = false;
      gfx->fillScreen(0x0);
      settings_gui_create();
    }
    lastState_7 = currentState_7;


    currentState_8 = digitalRead(BUTTON_PIN_8);

    if(lastState_8 == LOW && currentState_8 == HIGH){
      recieve = false;
      gfx->fillScreen(0x0);
      main_gui_create();
    }
    lastState_8 = currentState_8;

  }
}

/*###############   MAIN FUNCTIONS   ###############*/

void setup() {
  Serial.begin(9600);

  //start tft and set presets
  gfx->begin();
  gfx->setRotation(1);
  gfx->fillScreen(0x0);

  pinMode(BUTTON_PIN_7, INPUT_PULLUP);
  pinMode(BUTTON_PIN_8, INPUT_PULLUP);
  pinMode(BUTTON_PIN_9, INPUT_PULLUP);

  //draw gui
  main_gui_create();
 
  //start tq thread
  pthread_create(&thread1, NULL, update_tq_loop, NULL);

  //start wifi and loop connection attemps
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  //configure time
  configTime(gmt_off_set_sec, daylight_off_set_sec, ntp_server);
}


void loop() {

  //settings
  currentState_7 = digitalRead(BUTTON_PIN_7);

  if(lastState_7 == LOW && currentState_7 == HIGH){
    run = false;
    gfx->fillScreen(0x0);
    settings_gui_create();
  }
  lastState_7 = currentState_7;


  //main menu
  currentState_8 = digitalRead(BUTTON_PIN_8);

  if(lastState_8 == LOW && currentState_8 == HIGH){
    run = true;
    gfx->fillScreen(0x0);
    main_gui_create();
  }
  lastState_8 = currentState_8;


  //logs 
  currentState_9 = digitalRead(BUTTON_PIN_9);

  if(lastState_9 == LOW && currentState_9 == HIGH){
    run = false;
    gfx->fillScreen(0x0);
    logs_gui_create();
  }
  lastState_9 = currentState_9;

}