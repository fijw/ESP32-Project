#include <TFT_eSPI.h> // IMPORTS


TFT_eSPI tft = TFT_eSPI(); // IMPORTS INITIALIZATION


// DEFINITIONS SECTION
#define X_TOUCH_OFFSET -75
#define Y_TOUCH_OFFSET 75

#define BACKGROUND_COLOR TFT_BLACK
#define TEXT_COLOR TFT_WHITE

#define APP_WIDTH 100
#define APP_HEIGHT 100

#define CURSOR_Y_SIZE 10
#define FONT_SIZE 2

#define SERIAL_SPEED 115200
// DEFINITIONS SECTION


// STRUCTS
struct Button
{
  int x, y, w, h;

  String label;
  uint16_t color;
};


// VARIABLES
Button buttons[]
= {
  {50, 150, APP_WIDTH, APP_HEIGHT, "Red", TFT_RED},
  {200, 150, APP_WIDTH, APP_HEIGHT, "Green", TFT_GREEN},
  {125, 220, APP_WIDTH, APP_HEIGHT, "Blue", TFT_BLUE}
};


// UTILITIES SECTION
void logToSerialAndTFT(String message, int yOffset = -1)
{
  Serial.println(message); // Send to PuTTY

  static int cursorY = CURSOR_Y_SIZE; // Top margin
  if (yOffset >= 0) cursorY = yOffset;

  // Set the logging text colors & display the log,
  // then increase cursorY
  if (1 == 1)
  {
    tft.setTextColor(TEXT_COLOR, BACKGROUND_COLOR);
    tft.drawString(message, 10, cursorY, FONT_SIZE);

    cursorY += CURSOR_Y_SIZE * FONT_SIZE;
  }

  // Reset the screen if full
  if (cursorY > tft.height() - (CURSOR_Y_SIZE * FONT_SIZE))
  {
    tft.fillScreen(BACKGROUND_COLOR);

    for (Button &btn : buttons) { drawButton(btn); }

    cursorY = CURSOR_Y_SIZE;
  }
}


void drawButton(const Button &btn)
{
  tft.fillRect(btn.x, btn.y, btn.w, btn.h, btn.color);

  tft.setTextColor(BACKGROUND_COLOR);
  tft.drawCentreString(btn.label, btn.x + btn.w / 2, btn.y + (btn.h / 2) - 8, 2);
}

bool isTouchInsideButton(uint16_t tx, uint16_t ty, const Button &btn)
{
  return
  (
    tx >= btn.x
    && tx <= btn.x + btn.w
    && ty >= btn.y
    && ty <= btn.y + btn.h
  );
}
// UTILITIES SECTION


// MAIN SECTION
void setup()
{
  Serial.begin(SERIAL_SPEED);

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
    tft.fillScreen(BACKGROUND_COLOR);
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

  for (Button &btn : buttons) { drawButton(btn); }
}

void loop()
{
  uint16_t x, y;

  // Log every touch
  if (tft.getTouch(&x, &y))
  {
    uint16_t temp = x; x = y; y = temp;

    x += X_TOUCH_OFFSET;
    y += Y_TOUCH_OFFSET;

    for (Button &btn : buttons)
    {
      if (isTouchInsideButton(x, y, btn))
      {
        logToSerialAndTFT("[BUTTON PRESS]: " + btn.label);

        // Draw the screen as the button's color and redraw all buttons
        if (1 == 1)
        {
          tft.fillScreen(btn.color);

          for (Button &btn : buttons) { drawButton(btn); }
        }
      }
    }
  }
}
// MAIN SECTION
