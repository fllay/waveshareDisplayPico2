/*
 Add this file with the folowing code
 Documents/Arduino/libraries/lv_conf.h

#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 0
#define LV_TICK_CUSTOM 1

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 1
#define LV_FONT_MONTSERRAT_24 1
*/


#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <lvgl.h>

// -------- Pin mapping --------
#define TFT_DC   16
#define TFT_CS   17
#define TFT_SCK  18
#define TFT_MOSI 19
#define TFT_RST  20
#define TFT_BL   21

// -------- Screen dimensions --------
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 172

// -------- LCD object --------
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// -------- LVGL display buffer --------
static lv_display_t *disp;
static lv_color_t buf[SCREEN_WIDTH * 10];  // Buffer for 10 lines

// -------- LVGL flush callback --------
void my_disp_flush(lv_display_t *disp_drv, const lv_area_t *area, uint8_t *px_map) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.writePixels((uint16_t *)px_map, w * h);
  tft.endWrite();

  lv_display_flush_ready(disp_drv);
}

void setup() {
  Serial.begin(115200);

  // Backlight ON
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // SPI setup
  SPI.setSCK(TFT_SCK);
  SPI.setTX(TFT_MOSI);
  SPI.begin();

  // Hard reset LCD
  pinMode(TFT_RST, OUTPUT);
  digitalWrite(TFT_RST, LOW);
  delay(50);
  digitalWrite(TFT_RST, HIGH);
  delay(50);

  // Init ST7789
  tft.init(172, 320);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  // -------- Initialize LVGL --------
  lv_init();

  // Create display
  disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
  lv_display_set_flush_cb(disp, my_disp_flush);
  lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

  // -------- Create simple UI --------
  lv_obj_t *label = lv_label_create(lv_screen_active());
  lv_label_set_text(label, "Hello LVGL!");
  lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

  Serial.println("LVGL 9.x initialized");
}

void loop() {
  lv_timer_handler();  // LVGL task handler
  delay(5);            // 5ms delay
}