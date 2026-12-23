
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

// ======================================
// ESP8266 PIN CONFIGURATION
// ======================================

#define DATA_PIN 13
#define CLK_PIN  14
#define CS_PIN   15

// ======================================
// MAX7219 CONFIGURATION
// ======================================

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MODULES 4

#define DISPLAY_WIDTH  8
#define DISPLAY_HEIGHT 32

MD_MAX72XX mx(
  HARDWARE_TYPE,
  DATA_PIN,
  CLK_PIN,
  CS_PIN,
  MODULES
);

// ======================================
// WIFI ACCESS POINT
// ======================================

const char* AP_SSID = "LED-MATRIX";
const char* AP_PASSWORD = "12345678";

ESP8266WebServer server(80);

// ======================================
// DISPLAY MODES
// ======================================

enum DisplayMode {
  MODE_TEXT,
  MODE_CLOCK,
  MODE_DATE,
  MODE_CLOCK_DATE
};

DisplayMode displayMode = MODE_TEXT;

// ======================================
// DISPLAY SETTINGS
// ======================================

char message[65] = "Hello Guys";
char displayMessage[65] = "Hello Guys";

int scrollY = 0;
int textHeight = 0;

int scrollSpeed = 100;
int brightness = 3;
int letterGap = 1;

bool mirrorLetters = true;
bool scrollDown = false;

unsigned long previousTime = 0;
unsigned long previousClockUpdate = 0;

// ======================================
// CLOCK SETTINGS
// ======================================

bool clockValid = false;

time_t clockBaseEpoch = 0;
unsigned long clockSyncMillis = 0;

// ======================================
// FONT STRUCTURE
// ======================================

struct Glyph {
  char character;
  const char* rows[7];
};

// ======================================
// FONT: UPPERCASE, LOWERCASE, NUMBERS
// ======================================

const Glyph font[] = {

  {'A', {"01110","10001","10001","11111","10001","10001","10001"}},
  {'B', {"11110","10001","10001","11110","10001","10001","11110"}},
  {'C', {"01111","10000","10000","10000","10000","10000","01111"}},
  {'D', {"11110","10001","10001","10001","10001","10001","11110"}},
  {'E', {"11111","10000","10000","11110","10000","10000","11111"}},
  {'F', {"11111","10000","10000","11110","10000","10000","10000"}},
  {'G', {"01111","10000","10000","10111","10001","10001","01111"}},
  {'H', {"10001","10001","10001","11111","10001","10001","10001"}},
  {'I', {"11111","00100","00100","00100","00100","00100","11111"}},
  {'J', {"00111","00010","00010","00010","10010","10010","01100"}},
  {'K', {"10001","10010","10100","11000","10100","10010","10001"}},
  {'L', {"10000","10000","10000","10000","10000","10000","11111"}},
  {'M', {"10001","11011","10101","10101","10001","10001","10001"}},
  {'N', {"10001","11001","10101","10011","10001","10001","10001"}},
  {'O', {"01110","10001","10001","10001","10001","10001","01110"}},
  {'P', {"11110","10001","10001","11110","10000","10000","10000"}},
  {'Q', {"01110","10001","10001","10001","10101","10010","01101"}},
  {'R', {"11110","10001","10001","11110","10100","10010","10001"}},
  {'S', {"01111","10000","10000","01110","00001","00001","11110"}},
  {'T', {"11111","00100","00100","00100","00100","00100","00100"}},
  {'U', {"10001","10001","10001","10001","10001","10001","01110"}},
  {'V', {"10001","10001","10001","10001","10001","01010","00100"}},
  {'W', {"10001","10001","10001","10101","10101","10101","01010"}},
  {'X', {"10001","10001","01010","00100","01010","10001","10001"}},
  {'Y', {"10001","10001","01010","00100","00100","00100","00100"}},
  {'Z', {"11111","00001","00010","00100","01000","10000","11111"}},

  {'a', {"00000","00000","01110","00001","01111","10001","01111"}},
  {'b', {"10000","10000","11110","10001","10001","10001","11110"}},
  {'c', {"00000","00000","01111","10000","10000","10000","01111"}},
  {'d', {"00001","00001","01111","10001","10001","10001","01111"}},
  {'e', {"00000","00000","01110","10001","11111","10000","01111"}},
  {'f', {"00110","01001","01000","11100","01000","01000","01000"}},
  {'g', {"00000","01111","10001","10001","01111","00001","01110"}},
  {'h', {"10000","10000","11110","10001","10001","10001","10001"}},
  {'i', {"00100","00000","01100","00100","00100","00100","01110"}},
  {'j', {"00010","00000","00110","00010","00010","10010","01100"}},
  {'k', {"10000","10000","10010","10100","11000","10100","10010"}},
  {'l', {"01100","00100","00100","00100","00100","00100","01110"}},
  {'m', {"00000","00000","11010","10101","10101","10101","10101"}},
  {'n', {"00000","00000","11110","10001","10001","10001","10001"}},
  {'o', {"00000","00000","01110","10001","10001","10001","01110"}},
  {'p', {"00000","11110","10001","10001","11110","10000","10000"}},
  {'q', {"00000","01111","10001","10001","01111","00001","00001"}},
  {'r', {"00000","00000","10110","11001","10000","10000","10000"}},
  {'s', {"00000","00000","01111","10000","01110","00001","11110"}},
  {'t', {"01000","01000","11100","01000","01000","01001","00110"}},
  {'u', {"00000","00000","10001","10001","10001","10011","01101"}},
  {'v', {"00000","00000","10001","10001","10001","01010","00100"}},
  {'w', {"00000","00000","10001","10101","10101","10101","01010"}},
  {'x', {"00000","00000","10001","01010","00100","01010","10001"}},
  {'y', {"00000","10001","10001","10001","01111","00001","01110"}},
  {'z', {"00000","00000","11111","00010","00100","01000","11111"}},

  {'0', {"01110","10001","10011","10101","11001","10001","01110"}},
  {'1', {"00100","01100","00100","00100","00100","00100","01110"}},
  {'2', {"01110","10001","00001","00010","00100","01000","11111"}},
  {'3', {"11110","00001","00001","01110","00001","00001","11110"}},
  {'4', {"00010","00110","01010","10010","11111","00010","00010"}},
  {'5', {"11111","10000","10000","11110","00001","00001","11110"}},
  {'6', {"01110","10000","10000","11110","10001","10001","01110"}},
  {'7', {"11111","00001","00010","00100","01000","01000","01000"}},
  {'8', {"01110","10001","10001","01110","10001","10001","01110"}},
  {'9', {"01110","10001","10001","01111","00001","00001","01110"}},

  {':', {"00000","00100","00100","00000","00100","00100","00000"}},
  {'-', {"00000","00000","00000","11111","00000","00000","00000"}}
};

#define FONT_COUNT (sizeof(font) / sizeof(font[0]))

// ======================================
// GET CHARACTER
// ======================================

const Glyph* getGlyph(char c) {
  for (int i = 0; i < FONT_COUNT; i++) {
    if (font[i].character == c)
      return &font[i];
  }

  return nullptr;
}

// ======================================
// EMOJI LIBRARY
// Each emoji is an 8x8 bitmap.
// ======================================

struct Emoji {
  const char* shortcode;
  const char* name;
  uint8_t rows[8];
};


const Emoji emojis[] = {

  {":smile:", "Smile",
   {0x3C,0x42,0xA5,0x81,0xA5,0x99,0x42,0x3C}},

  {":heart:", "Heart",
   {0x00,0x66,0xFF,0xFF,0x7E,0x3C,0x18,0x00}},

  {":cool:", "Cool",
   {0x3C,0x42,0xBD,0x81,0xBD,0xA5,0x42,0x3C}},

  {":laugh:", "Laugh",
   {0x3C,0x42,0xA5,0x81,0x99,0xA5,0x42,0x3C}},

  {":sad:", "Sad",
   {0x3C,0x42,0xA5,0x81,0x81,0x99,0x66,0x3C}},

  {":fire:", "Fire",
   {0x18,0x18,0x3C,0x3C,0x7E,0x7E,0x3C,0x18}},

  {":star:", "Star",
   {0x18,0x18,0x7E,0x3C,0xFF,0x24,0x42,0x00}},

  {":music:", "Music",
   {0x0E,0x0E,0x0A,0x0A,0x0A,0x7A,0x78,0x00}},

  {":sun:", "Sun",
   {0x18,0x5A,0x3C,0xFF,0x3C,0x5A,0x18,0x00}},

  {":moon:", "Moon",
   {0x1C,0x38,0x70,0x60,0x70,0x38,0x1C,0x00}},

  // ==================================
  // NEW EMOJIS
  // ==================================

  {":wink:", "Wink",
   {0x3C,0x42,0xA1,0x81,0x87,0x99,0x42,0x3C}},

  {":angry:", "Angry",
   {0x3C,0x42,0x99,0xA5,0x81,0xBD,0x42,0x3C}},

  {":love:", "Love",
   {0x66,0xFF,0xFF,0x7E,0x3C,0x18,0x00,0x00}},

  {":cry:", "Cry",
   {0x3C,0x42,0xA5,0x81,0x99,0x99,0x42,0x3C}},

  {":sleep:", "Sleep",
   {0x3C,0x42,0x81,0x81,0x99,0x42,0x3C,0x00}},

  {":shock:", "Shock",
   {0x3C,0x42,0xA5,0x81,0x81,0xBD,0x42,0x3C}},

  {":ghost:", "Ghost",
   {0x3C,0x7E,0xDB,0xDB,0xFF,0xFF,0xA5,0x00}},

  {":skull:", "Skull",
   {0x3C,0x7E,0xDB,0xFF,0x7E,0x3C,0x24,0x00}},

  {":check:", "Check",
   {0x00,0x01,0x03,0x86,0xCC,0x78,0x30,0x00}},

  {":cross:", "Cross",
   {0x81,0x42,0x24,0x18,0x18,0x24,0x42,0x81}},

  {":bell:", "Bell",
   {0x18,0x3C,0x3C,0x3C,0x7E,0x7E,0x18,0x00}},

  {":phone:", "Phone",
   {0x3C,0x42,0x42,0x42,0x42,0x42,0x7E,0x00}},

  {":home:", "Home",
   {0x18,0x3C,0x7E,0xDB,0x99,0x99,0xFF,0x00}},

  {":car:", "Car",
   {0x00,0x18,0x3C,0x7E,0xFF,0xA5,0xA5,0x00}},

  {":rocket:", "Rocket",
   {0x18,0x3C,0x7E,0xDB,0x18,0x18,0x24,0x00}},

  {":coffee:", "Coffee",
   {0x3C,0x42,0x7E,0x7E,0x7E,0x3C,0x18,0x00}},

  {":gift:", "Gift",
   {0x66,0x99,0xFF,0xFF,0xFF,0xFF,0x7E,0x00}},

  {":crown:", "Crown",
   {0x42,0x66,0xFF,0xDB,0xDB,0xFF,0x7E,0x00}},

  {":diamond:", "Diamond",
   {0x18,0x3C,0x7E,0xFF,0x7E,0x3C,0x18,0x00}},

  {":lightning:", "Lightning",
   {0x18,0x30,0x60,0xFF,0x0C,0x18,0x30,0x00}},

  {":water:", "Water",
   {0x18,0x3C,0x7E,0x7E,0x3C,0x18,0x00,0x00}},

  {":rainbow:", "Rainbow",
   {0x3C,0x42,0x81,0x81,0x42,0x24,0x18,0x00}},

  {":tree:", "Tree",
   {0x18,0x3C,0x7E,0xFF,0x3C,0x3C,0x7E,0x00}},

  {":flower:", "Flower",
   {0x18,0x5A,0x3C,0xFF,0x3C,0x5A,0x18,0x00}},

  {":earth:", "Earth",
   {0x3C,0x42,0x99,0xBD,0xA5,0x99,0x42,0x3C}},

  {":robot:", "Robot",
   {0x3C,0x7E,0xDB,0xFF,0xBD,0xA5,0x7E,0x00}},

  {":key:", "Key",
   {0x38,0x44,0x44,0x38,0x10,0x30,0x20,0x00}},

  {":clock:", "Clock",
   {0x3C,0x42,0x99,0x91,0x89,0x42,0x3C,0x00}},

  {":wifi:", "WiFi",
   {0x7E,0x81,0x3C,0x42,0x18,0x24,0x00,0x18}}
};

#define EMOJI_COUNT (sizeof(emojis) / sizeof(emojis[0]))

// ======================================
// FIND EMOJI SHORTCODE
// ======================================

int findEmoji(
  const char* text,
  int &matchedLength
) {
  matchedLength = 0;

  for (int i = 0; i < EMOJI_COUNT; i++) {

    int length = strlen(emojis[i].shortcode);

    if (strncmp(
      text,
      emojis[i].shortcode,
      length
    ) == 0) {

      matchedLength = length;
      return i;
    }
  }

  return -1;
}

// ======================================
// SET DISPLAY PIXEL
// ======================================

void setVerticalPixel(
  int x,
  int y,
  bool state
) {
  if (x < 0 || x >= 8 ||
      y < 0 || y >= 32)
    return;

  int module = y / 8;
  int localY = y % 8;

  int driverColumn = module * 8 + x;

  mx.setPoint(
    localY,
    driverColumn,
    state
  );
}

// ======================================
// DRAW NORMAL CHARACTER
// ======================================

void drawRotatedChar(
  char c,
  int yPosition
) {
  const Glyph* g = getGlyph(c);

  if (g == nullptr)
    return;

  for (int y = 0; y < 7; y++) {

    for (int x = 0; x < 5; x++) {

      if (g->rows[y][x] == '1') {

        int rotatedX = 6 - y;
        int rotatedY = x;

        if (mirrorLetters)
          rotatedX = 7 - rotatedX;

        setVerticalPixel(
          rotatedX,
          yPosition + rotatedY,
          true
        );
      }
    }
  }
}

// ======================================
// DRAW 8x8 EMOJI
// ======================================

void drawEmoji(
  int emojiIndex,
  int yPosition
) {
  if (emojiIndex < 0 ||
      emojiIndex >= EMOJI_COUNT)
    return;

  const Emoji* emoji = &emojis[emojiIndex];

  for (int y = 0; y < 8; y++) {

    for (int x = 0; x < 8; x++) {

      bool pixel =
        emoji->rows[y] & (0x80 >> x);

      if (pixel) {

        // Rotate 90 degrees clockwise.

        int rotatedX = 7 - y;
        int rotatedY = x;

        if (mirrorLetters)
          rotatedX = 7 - rotatedX;

        setVerticalPixel(
          rotatedX,
          yPosition + rotatedY,
          true
        );
      }
    }
  }
}

// ======================================
// CALCULATE MESSAGE WIDTH
// ======================================

int calculateTextHeight(const char* text) {

  int width = 0;

  for (int i = 0; text[i] != '\0'; ) {

    int matchedLength = 0;

    int emojiIndex = findEmoji(
      text + i,
      matchedLength
    );

    if (emojiIndex >= 0) {

      width += 8 + letterGap;
      i += matchedLength;

    } else {

      width += 5 + letterGap;
      i++;
    }
  }

  return width;
}

// ======================================
// DRAW COMPLETE MESSAGE
// ======================================

void drawMessage(int offset) {

  mx.clear();

  int position = offset;

  for (int i = 0; displayMessage[i] != '\0'; ) {

    int matchedLength = 0;

    int emojiIndex = findEmoji(
      displayMessage + i,
      matchedLength
    );

    if (emojiIndex >= 0) {

      drawEmoji(
        emojiIndex,
        position
      );

      position += 8 + letterGap;
      i += matchedLength;

    } else {

      char c = displayMessage[i];

      if (c != ' ') {
        drawRotatedChar(c, position);
      }

      position += 5 + letterGap;
      i++;
    }
  }
}

// ======================================
// RESET SCROLL
// ======================================

void resetScroll() {

  textHeight = calculateTextHeight(
    displayMessage
  );

  if (scrollDown)
    scrollY = -textHeight;
  else
    scrollY = DISPLAY_HEIGHT;
}

// ======================================
// SET DISPLAY MESSAGE
// ======================================

void setDisplayMessage(
  const char* newText
) {

  strncpy(
    displayMessage,
    newText,
    sizeof(displayMessage) - 1
  );

  displayMessage[
    sizeof(displayMessage) - 1
  ] = '\0';

  textHeight = calculateTextHeight(
    displayMessage
  );
}

// ======================================
// GET CURRENT LOCAL TIME
// ======================================

bool getCurrentTime(struct tm &timeInfo) {

  if (!clockValid)
    return false;

  unsigned long elapsed =
    (millis() - clockSyncMillis) / 1000;

  time_t currentTime =
    clockBaseEpoch + elapsed;

  gmtime_r(
    &currentTime,
    &timeInfo
  );

  return true;
}

// ======================================
// UPDATE CLOCK / DATE MESSAGE
// ======================================

void updateClockDisplay() {

  if (displayMode == MODE_TEXT) {
    setDisplayMessage(message);
    return;
  }

  struct tm timeInfo;

  if (!getCurrentTime(timeInfo)) {
    setDisplayMessage("No Time");
    return;
  }

  char buffer[65];

  char timeText[16];
  char dateText[16];

  snprintf(
    timeText,
    sizeof(timeText),
    "%02d:%02d:%02d",
    timeInfo.tm_hour,
    timeInfo.tm_min,
    timeInfo.tm_sec
  );

  snprintf(
    dateText,
    sizeof(dateText),
    "%02d-%02d-%04d",
    timeInfo.tm_mday,
    timeInfo.tm_mon + 1,
    timeInfo.tm_year + 1900
  );

  switch (displayMode) {

    case MODE_CLOCK:

      snprintf(
        buffer,
        sizeof(buffer),
        "%s",
        timeText
      );

      break;

    case MODE_DATE:

      snprintf(
        buffer,
        sizeof(buffer),
        "%s",
        dateText
      );

      break;

    case MODE_CLOCK_DATE:

      snprintf(
        buffer,
        sizeof(buffer),
        "%s %s",
        timeText,
        dateText
      );

      break;

    default:

      snprintf(
        buffer,
        sizeof(buffer),
        "%s",
        message
      );

      break;
  }

  setDisplayMessage(buffer);
}

// ======================================
// DASHBOARD HTML
// ======================================

const char dashboard[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>LED Matrix Studio</title>

<style>

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 20px;
  background: #080d18;
  color: #eaf2ff;
  font-family: Arial, sans-serif;
}

.container {
  max-width: 650px;
  margin: auto;
}

.header {
  padding: 22px;
  border: 1px solid #23334e;
  border-radius: 18px;
  background: linear-gradient(135deg,#14233c,#101827);
  margin-bottom: 18px;
}

.header h1 {
  margin: 0;
  font-size: 25px;
  color: #39d8ff;
}

.header p {
  color: #9baec7;
  font-size: 13px;
}

.status {
  display: inline-block;
  padding: 7px 12px;
  background: #123b35;
  color: #4dffb0;
  border-radius: 20px;
  font-size: 12px;
}

.card {
  background: #111b2c;
  border: 1px solid #263650;
  border-radius: 16px;
  padding: 20px;
  margin-bottom: 15px;
}

h3 {
  margin-top: 0;
  color: #46d8ff;
}

label {
  display: block;
  margin: 15px 0 8px;
  color: #b8c7dc;
  font-size: 14px;
}

input[type=text], select {
  width: 100%;
  padding: 14px;
  border-radius: 10px;
  border: 1px solid #304561;
  background: #091322;
  color: white;
  outline: none;
  font-size: 16px;
}

input[type=range] {
  width: 100%;
  accent-color: #27cfff;
  cursor: pointer;
}

.value {
  float: right;
  color: #43dcff;
  font-weight: bold;
}

button {
  border: 0;
  padding: 14px;
  border-radius: 10px;
  width: 100%;
  background: #12bce9;
  color: #07111d;
  font-weight: bold;
  font-size: 15px;
  cursor: pointer;
  margin-top: 15px;
}

button:active {
  transform: scale(.98);
}

.toggle {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 12px 0;
  border-bottom: 1px solid #263650;
}

.toggle input {
  width: 20px;
  height: 20px;
  accent-color: #12c8f5;
}

.secondary {
  background: #253953;
  color: white;
}

.footer {
  text-align: center;
  color: #71839c;
  font-size: 12px;
  padding: 15px;
}

#statusMessage {
  color: #4dffb0;
  text-align: center;
  font-size: 13px;
  min-height: 18px;
}

.clockInfo {
  color: #91a9c5;
  font-size: 12px;
  line-height: 1.6;
  margin-top: 12px;
}

/* ==================================
   EMOJI BUTTONS
================================== */

.emojiGrid {
  display: grid;
  grid-template-columns: repeat(5, 1fr);
  gap: 9px;
}

.emojiButton {
  background: #203650;
  color: white;
  padding: 12px 4px;
  border-radius: 12px;
  margin: 0;
  font-size: 23px;
  border: 1px solid #34516f;
}

.emojiButton small {
  display: block;
  font-size: 10px;
  margin-top: 5px;
  color: #a9bfd6;
}

.emojiHelp {
  color: #91a9c5;
  font-size: 12px;
  line-height: 1.6;
  margin-top: 12px;
}

</style>

</head>

<body>

<div class="container">

<div class="header">

<h1>LED MATRIX STUDIO</h1>

<p>ESP8266 Wireless Display Controller</p>

<span class="status">● DEVICE CONNECTED</span>

</div>

<!-- DISPLAY MODE -->

<div class="card">

<h3>▣ Display Mode</h3>

<label>Select What to Display</label>

<select id="mode" onchange="applySettings()">

<option value="text">Text - Custom Scrolling Text</option>
<option value="clock">Clock - HH:MM:SS</option>
<option value="date">Date - DD-MM-YYYY</option>
<option value="clockdate">Clock + Date - Both</option>

</select>

<div class="clockInfo">
Clock uses your phone's local time and date.
Keep this dashboard open for automatic synchronization.
</div>

</div>

<!-- TEXT CONTROL -->

<div class="card">

<h3>✦ Text Control</h3>

<label>Display Message</label>

<input
  type="text"
  id="text"
  maxlength="40"
  value="Hello Guys"
  placeholder="Enter text or emoji shortcode"
>

<button onclick="applySettings()">
APPLY TEXT
</button>

</div>

<!-- EMOJI CONTROL -->

<div class="card">

<h3>Emoji Studio</h3>

<p class="emojiHelp">
Tap an emoji to insert its shortcode into your message.
You can also type shortcodes manually.
</p>

<div class="emojiGrid">

<button class="emojiButton"
onclick="insertEmoji(':smile:')">
Smile
<small>Smile</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':heart:')">
Heart
<small>Heart</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':cool:')">
Cool
<small>Cool</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':laugh:')">
Laugh
<small>Laugh</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':sad:')">
Sad
<small>Sad</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':fire:')">
Fire
<small>Fire</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':star:')">
Star
<small>Star</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':music:')">
Music
<small>Music</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':sun:')">
Sun
<small>Sun</small>
</button>

<button class="emojiButton"
onclick="insertEmoji(':moon:')">
Moon
<small>Moon</small>
</button>

</div>

<div class="emojiHelp">

Shortcodes:
<br>
:smile: :heart: :cool: :laugh: :sad:
<br>
:fire: :star: :music: :sun: :moon:

</div>

<button class="secondary"
onclick="applySettings()">
APPLY EMOJI MESSAGE
</button>

</div>

<!-- SPEED -->

<div class="card">

<h3>◷ Animation Speed</h3>

<label>
Scrolling Delay
<span class="value" id="speedValue">100 ms</span>
</label>

<input
  type="range"
  id="speed"
  min="20"
  max="1000"
  value="100"
  oninput="speedValue.innerText=this.value+' ms'"
>

</div>

<!-- BRIGHTNESS -->

<div class="card">

<h3>☀ Brightness</h3>

<label>
LED Intensity
<span class="value" id="brightValue">3 / 15</span>
</label>

<input
  type="range"
  id="brightness"
  min="0"
  max="15"
  value="3"
  oninput="brightValue.innerText=this.value+' / 15'"
>

</div>

<!-- DIRECTION -->

<div class="card">

<h3>↕ Scrolling Direction</h3>

<label>Animation Direction</label>

<select id="direction">

<option value="up">Bottom to Top</option>
<option value="down">Top to Bottom</option>

</select>

</div>

<!-- FONT SETTINGS -->

<div class="card">

<h3>▤ Font Settings</h3>

<div class="toggle">

<span>Horizontal Mirror</span>

<input
  type="checkbox"
  id="mirror"
  checked
>

</div>

<button onclick="applySettings()">
APPLY ALL SETTINGS
</button>

</div>

<!-- PRESETS -->

<div class="card">

<h3>Quick Actions</h3>

<button class="secondary"
onclick="setPreset('HELLO GUYS')">
HELLO GUYS
</button>

<button class="secondary"
onclick="setPreset('Welcome')">
Welcome
</button>

<button class="secondary"
onclick="setPreset('Hello World')">
Hello World
</button>

<button class="secondary"
onclick="setPreset('Angad Pal')">
Angad Pal
</button>

<button class="secondary"
onclick="setPreset('ESP8266')">
ESP8266
</button>

<button class="secondary"
onclick="setPreset('Hello :smile: :heart:')">
Hello (:Smile:) (:Heart:)
</button>

<button class="secondary"
onclick="setPreset('Welcome :star: :fire:')">
Welcome (:Star:) (:Fire:)
</button>

</div>

<p id="statusMessage"></p>

<div class="footer">

LED MATRIX STUDIO · ESP8266

<br>

Wireless Control Dashboard

</div>

</div>

<script>

const $ = id => document.getElementById(id);

// ======================================
// INSERT EMOJI SHORTCODE
// ======================================

function insertEmoji(code) {

  const input = $("text");

  const start = input.selectionStart;
  const end = input.selectionEnd;

  const current = input.value;

  input.value =
    current.substring(0, start) +
    code +
    current.substring(end);

  input.focus();

  const newPosition = start + code.length;

  input.setSelectionRange(
    newPosition,
    newPosition
  );

}

// ======================================
// QUICK PRESETS
// ======================================

async function setPreset(text) {

  $("text").value = text;

  $("mode").value = "text";

  await applySettings();

}

// ======================================
// APPLY SETTINGS
// ======================================

async function applySettings() {

  const params = new URLSearchParams();

  params.set("text", $("text").value);

  params.set("speed", $("speed").value);

  params.set("brightness", $("brightness").value);

  params.set("direction", $("direction").value);

  params.set("mode", $("mode").value);

  params.set(
    "mirror",
    $("mirror").checked ? "1" : "0"
  );

  $("statusMessage").innerText =
    "Updating display...";

  try {

    const response = await fetch(
      "/set?" + params.toString()
    );

    if (!response.ok)
      throw new Error("Update failed");

    const result = await response.json();

    $("statusMessage").innerText =
      result.ok
      ? "✓ Display updated successfully"
      : "Update failed";

  }

  catch(error) {

    $("statusMessage").innerText =
      "Connection error. Check Wi-Fi.";

  }

}

// ======================================
// PHONE LOCAL TIME SYNCHRONIZATION
// ======================================

async function syncClock() {

  try {

    const localEpoch = Math.floor(
      Date.now() / 1000
    ) - new Date().getTimezoneOffset() * 60;

    await fetch(
      "/time?epoch=" + localEpoch
    );

  }

  catch(error) {

    console.log("Clock sync failed");

  }

}

syncClock();

setInterval(syncClock, 1000);

</script>

</body>
</html>

)rawliteral";

// ======================================
// UPDATE CUSTOM MESSAGE
// ======================================

void updateMessage(String input) {

  int index = 0;

  for (unsigned int i = 0;
       i < input.length() &&
       index < sizeof(message) - 1;
       i++) {

    char c = input[i];

    // Accept all characters supported by
    // the font, plus spaces and shortcode syntax.

    if (getGlyph(c) != nullptr ||
        c == ' ') {

      message[index++] = c;

    } else if (
      c == ':' ||
      c == '-'
    ) {

      message[index++] = c;

    }
  }

  message[index] = '\0';

  if (index == 0)
    strcpy(message, "Hello Guys");
}

// ======================================
// WEBPAGE HANDLER
// ======================================

void handleRoot() {

  server.send_P(
    200,
    "text/html",
    dashboard
  );
}

// ======================================
// CLOCK SYNCHRONIZATION HANDLER
// ======================================

void handleTime() {

  if (server.hasArg("epoch")) {

    long receivedEpoch =
      server.arg("epoch").toInt();

    if (receivedEpoch > 1704067200L) {

      clockBaseEpoch =
        (time_t)receivedEpoch;

      clockSyncMillis = millis();

      clockValid = true;
    }
  }

  server.send(
    200,
    "application/json",
    "{\"ok\":true}"
  );
}

// ======================================
// SETTINGS HANDLER
// ======================================

void handleSettings() {

  DisplayMode oldMode = displayMode;

  if (server.hasArg("text")) {
    updateMessage(server.arg("text"));
  }

  if (server.hasArg("speed")) {

    scrollSpeed = constrain(
      server.arg("speed").toInt(),
      20,
      1000
    );
  }

  if (server.hasArg("brightness")) {

    brightness = constrain(
      server.arg("brightness").toInt(),
      0,
      15
    );

    mx.control(
      MD_MAX72XX::INTENSITY,
      brightness
    );
  }

  if (server.hasArg("direction")) {

    scrollDown =
      server.arg("direction") == "down";
  }

  if (server.hasArg("mirror")) {

    mirrorLetters =
      server.arg("mirror") == "1";
  }

  if (server.hasArg("mode")) {

    String mode = server.arg("mode");

    if (mode == "text")
      displayMode = MODE_TEXT;

    else if (mode == "clock")
      displayMode = MODE_CLOCK;

    else if (mode == "date")
      displayMode = MODE_DATE;

    else if (mode == "clockdate")
      displayMode = MODE_CLOCK_DATE;
  }

  if (displayMode != MODE_TEXT) {

    updateClockDisplay();

  } else {

    setDisplayMessage(message);

  }

  // Restart scrolling after settings change.

  if (oldMode != displayMode) {
    resetScroll();
  } else {
    resetScroll();
  }

  server.send(
    200,
    "application/json",
    "{\"ok\":true}"
  );
}

// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  mx.begin();

  mx.control(
    MD_MAX72XX::INTENSITY,
    brightness
  );

  mx.clear();

  setDisplayMessage(message);

  resetScroll();

  // Start Wi-Fi hotspot.

  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );

  Serial.println();
  Serial.println("LED MATRIX STUDIO");
  Serial.println("--------------------");

  Serial.print("WiFi: ");
  Serial.println(AP_SSID);

  Serial.print("Password: ");
  Serial.println(AP_PASSWORD);

  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  // Web server routes.

  server.on("/", handleRoot);

  server.on("/set", handleSettings);

  server.on("/time", handleTime);

  server.begin();

  Serial.println("Web server started");
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {

  server.handleClient();

  unsigned long currentTime = millis();

  // Update clock text once per second.

  if (displayMode != MODE_TEXT &&
      currentTime - previousClockUpdate >= 1000) {

    previousClockUpdate = currentTime;

    updateClockDisplay();
  }

  // Scrolling animation.

  if (currentTime - previousTime >=
      (unsigned long)scrollSpeed) {

    previousTime = currentTime;

    drawMessage(scrollY);

    if (scrollDown) {

      // Top to bottom.

      scrollY++;

      if (scrollY > DISPLAY_HEIGHT)
        resetScroll();

    } else {

      // Bottom to top.

      scrollY--;

      if (scrollY < -textHeight)
        resetScroll();
    }
  }
}
