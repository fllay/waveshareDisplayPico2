#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// -------- Pin mapping (CONFIRMED) --------
#define TFT_DC   16
#define TFT_CS   17
#define TFT_SCK  18
#define TFT_MOSI 19
#define TFT_RST  20
#define TFT_BL   21

// -------- LCD object --------
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  // Backlight ON
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // SPI setup (custom pins)
  SPI.setSCK(TFT_SCK);
  SPI.setTX(TFT_MOSI);
  SPI.begin();

  // Hard reset LCD
  pinMode(TFT_RST, OUTPUT);
  digitalWrite(TFT_RST, LOW);
  delay(50);
  digitalWrite(TFT_RST, HIGH);
  delay(50);

  // Init ST7789 (1.47" 172x320)
  tft.init(172, 320);
  tft.setRotation(1);

  // Clear screen
  tft.fillScreen(ST77XX_BLACK);

  // Draw text
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 140);
  tft.println("Hello World!");
}

void loop() {}