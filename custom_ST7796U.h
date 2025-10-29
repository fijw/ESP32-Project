// ==== ST7796 3.5" ESP32 Display (E32R35T) ====

#define ST7796_DRIVER
#define TFT_WIDTH  320
#define TFT_HEIGHT 480

#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  4
#define TFT_BL   27

#define TOUCH_CS 33
#define SD_CS    5

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8

#define SPI_FREQUENCY  27000000
#define SPI_READ_FREQUENCY  16000000

#define SUPPORT_TRANSACTIONS