#include <Arduino.h>
#include "FS.h"
#include <Preferences.h>
#include "DEV_Config.h"
#include "EPD.h"
#include "GUI_Paint.h"
#include "fonts.h"
#include <stdlib.h>
#include <LittleFS.h>
#include "csvHandler.h"
UBYTE *BlackImage;
int quoteIndex = 0;
Preferences prefs;
void setup()
{
    Serial.begin(115200);
     if (!LittleFS.begin(true)) {
    Serial.println("LittleFS mount failed!");
    }
    // Serial.println("Checking files in LittleFS:");
    // File root = LittleFS.open("/");
    // File file = root.openNextFile();
    // while(file){
    //     Serial.println(String(" - ") + file.name());
    //     Serial.print("File size: ");
    //     Serial.println(file.size());
    //     file = root.openNextFile();
    // }

    prefs.begin("quotes", false);

    quoteIndex = prefs.getInt("last", 0);

    Quote quote = readQuote(quoteIndex);
    Serial.print("Author: ");
    Serial.println(quote.author);

    Serial.print("Text: ");
    Serial.println(quote.text);
    DEV_Module_Init();
    EPD_4IN2_V2_Init();
    EPD_4IN2_V2_Clear();

    UWORD Imagesize = ((EPD_4IN2_V2_WIDTH % 8 == 0) ?
                      (EPD_4IN2_V2_WIDTH / 8) :
                      (EPD_4IN2_V2_WIDTH / 8 + 1)) * EPD_4IN2_V2_HEIGHT;

    BlackImage = (UBYTE *)malloc(Imagesize);

    Paint_NewImage(BlackImage, EPD_4IN2_V2_WIDTH, EPD_4IN2_V2_HEIGHT, 0, WHITE);
    Paint_SelectImage(BlackImage);
    Paint_Clear(WHITE);
    String concat = "-" + quote.author;
    Paint_DrawString_EN(10, 20, quote.text.c_str(), &Font20, WHITE, BLACK);
    Paint_DrawString_EN(10, 250, concat.c_str(), &Font16, WHITE, BLACK);

    EPD_4IN2_V2_Display(BlackImage);

    DEV_Delay_ms(2000);

    EPD_4IN2_V2_Sleep();

    quoteIndex++;
    if(quoteIndex > 2121){
        quoteIndex = 0;
    }
    prefs.putInt("last", quoteIndex);
    esp_sleep_enable_timer_wakeup(24ULL * 60ULL * 60ULL * 1000000ULL);
    esp_deep_sleep_start();
}

void loop() {}
