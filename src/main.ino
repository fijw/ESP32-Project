  // IMPORTS
#include <TFT_eSPI.h>


// IMPORTS INITIALIZATION
TFT_eSPI tft = TFT_eSPI();


// UTILITIES SECTION
void logToSerialAndTFT(String message, int yOffset = -1)
{
  Serial.println(message); // Send to PuTTY

  static int cursorY = 10; // Top margin
  if (yOffset >= 0) cursorY = yOffset;

  // Set the logging text colors & display the log,
  // then increase cursorY
  if (1 == 1)
  {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(message, 10, cursorY, 2);

    cursorY += 20;
  }

  // Reset the screen if full
  if (cursorY > tft.height() - 20)
  {
    tft.fillScreen(TFT_BLACK);

    tft.drawString("", 10, 10, 2);
    tft.drawString("   ====================================", 10, 30, 2);
    tft.drawString("   ESP32 Touchscreen Board Test", 10, 50, 2);
    tft.drawString("   made by Kairos", 10, 70, 2);
    tft.drawString("   ====================================", 10, 90, 2);
    tft.drawString("", 10, 110, 2);

    cursorY = 20 + 110;
  }
}
// UTILITIES SECTION


// MAIN SECTION
void setup()
{
  Serial.begin(115200);

  // Turn on the ESP32 LCD Backlight
  if (1 == 1)
  {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
  }

  // Initialize TFT, set to Portrait, & color the screen in
  if (1 == 1)
  {
    tft.init();

    tft.setRotation(0);
    tft.fillScreen(TFT_BLACK);
  }

  // Log the initialization of the ESP32 Board
  if (1 == 1)
  {
    logToSerialAndTFT("");
    logToSerialAndTFT("   ====================================");
    logToSerialAndTFT("   ESP32 Touchscreen Board Test");
    logToSerialAndTFT("   made by Kairos");
    logToSerialAndTFT("   ====================================");
    logToSerialAndTFT("");
    logToSerialAndTFT("Ready for touchscreen interactions!");
    logToSerialAndTFT("");
  }
}

void loop()
{
  uint16_t x, y;

  // Log every touch
  if (tft.getTouch(&x, &y))
  {
    // Correctly mapped coords...
    String coords = "[TOUCH COORDS]: " + String(x) + ", " + String(y);
    logToSerialAndTFT(coords);
  }
}
// MAIN SECTION
