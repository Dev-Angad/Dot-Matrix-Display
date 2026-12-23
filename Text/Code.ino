
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <string.h>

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
// DISPLAY SETTINGS
// ======================================

char message[65] = "Hello Guys";

int scrollY = 0;
int textHeight = 0;

int scrollSpeed = 100;
int brightness = 3;

int letterGap = 1;

bool mirrorLetters = true;
bool scrollDown = false;

unsigned long previousTime = 0;

// ======================================
// FONT STRUCTURE
// ======================================

struct Glyph
{
  char character;
  const char* rows[7];
};

// ======================================
// UPPERCASE + LOWERCASE FONT
// ======================================

const Glyph font[] =
{
  // UPPERCASE A-Z

  {'A', {"01110","10001","10001","11111",
         "10001","10001","10001"}},

  {'B', {"11110","10001","10001","11110",
         "10001","10001","11110"}},

  {'C', {"01111","10000","10000","10000",
         "10000","10000","01111"}},

  {'D', {"11110","10001","10001","10001",
         "10001","10001","11110"}},

  {'E', {"11111","10000","10000","11110",
         "10000","10000","11111"}},

  {'F', {"11111","10000","10000","11110",
         "10000","10000","10000"}},

  {'G', {"01111","10000","10000","10111",
         "10001","10001","01111"}},

  {'H', {"10001","10001","10001","11111",
         "10001","10001","10001"}},

  {'I', {"11111","00100","00100","00100",
         "00100","00100","11111"}},

  {'J', {"00111","00010","00010","00010",
         "10010","10010","01100"}},

  {'K', {"10001","10010","10100","11000",
         "10100","10010","10001"}},

  {'L', {"10000","10000","10000","10000",
         "10000","10000","11111"}},

  {'M', {"10001","11011","10101","10101",
         "10001","10001","10001"}},

  {'N', {"10001","11001","10101","10011",
         "10001","10001","10001"}},

  {'O', {"01110","10001","10001","10001",
         "10001","10001","01110"}},

  {'P', {"11110","10001","10001","11110",
         "10000","10000","10000"}},

  {'Q', {"01110","10001","10001","10001",
         "10101","10010","01101"}},

  {'R', {"11110","10001","10001","11110",
         "10100","10010","10001"}},

  {'S', {"01111","10000","10000","01110",
         "00001","00001","11110"}},

  {'T', {"11111","00100","00100","00100",
         "00100","00100","00100"}},

  {'U', {"10001","10001","10001","10001",
         "10001","10001","01110"}},

  {'V', {"10001","10001","10001","10001",
         "10001","01010","00100"}},

  {'W', {"10001","10001","10001","10101",
         "10101","10101","01010"}},

  {'X', {"10001","10001","01010","00100",
         "01010","10001","10001"}},

  {'Y', {"10001","10001","01010","00100",
         "00100","00100","00100"}},

  {'Z', {"11111","00001","00010","00100",
         "01000","10000","11111"}},

  // LOWERCASE a-z

  {'a', {"00000","00000","01110","00001",
         "01111","10001","01111"}},

  {'b', {"10000","10000","11110","10001",
         "10001","10001","11110"}},

  {'c', {"00000","00000","01111","10000",
         "10000","10000","01111"}},

  {'d', {"00001","00001","01111","10001",
         "10001","10001","01111"}},

  {'e', {"00000","00000","01110","10001",
         "11111","10000","01111"}},

  {'f', {"00110","01001","01000","11100",
         "01000","01000","01000"}},

  {'g', {"00000","01111","10001","10001",
         "01111","00001","01110"}},

  {'h', {"10000","10000","11110","10001",
         "10001","10001","10001"}},

  {'i', {"00100","00000","01100","00100",
         "00100","00100","01110"}},

  {'j', {"00010","00000","00110","00010",
         "00010","10010","01100"}},

  {'k', {"10000","10000","10010","10100",
         "11000","10100","10010"}},

  {'l', {"01100","00100","00100","00100",
         "00100","00100","01110"}},

  {'m', {"00000","00000","11010","10101",
         "10101","10101","10101"}},

  {'n', {"00000","00000","11110","10001",
         "10001","10001","10001"}},

  {'o', {"00000","00000","01110","10001",
         "10001","10001","01110"}},

  {'p', {"00000","11110","10001","10001",
         "11110","10000","10000"}},

  {'q', {"00000","01111","10001","10001",
         "01111","00001","00001"}},

  {'r', {"00000","00000","10110","11001",
         "10000","10000","10000"}},

  {'s', {"00000","00000","01111","10000",
         "01110","00001","11110"}},

  {'t', {"01000","01000","11100","01000",
         "01000","01001","00110"}},

  {'u', {"00000","00000","10001","10001",
         "10001","10011","01101"}},

  {'v', {"00000","00000","10001","10001",
         "10001","01010","00100"}},

  {'w', {"00000","00000","10001","10101",
         "10101","10101","01010"}},

  {'x', {"00000","00000","10001","01010",
         "00100","01010","10001"}},

  {'y', {"00000","10001","10001","10001",
         "01111","00001","01110"}},

  {'z', {"00000","00000","11111","00010",
         "00100","01000","11111"}}
};

#define FONT_COUNT (sizeof(font) / sizeof(font[0]))

// ======================================
// GET CHARACTER
// ======================================

const Glyph* getGlyph(char c)
{
  for (int i = 0; i < FONT_COUNT; i++)
  {
    if (font[i].character == c)
      return &font[i];
  }

  return nullptr;
}

// ======================================
// SET DISPLAY PIXEL
// ======================================

void setVerticalPixel(int x, int y, bool state)
{
  if (x < 0 || x >= 8 ||
      y < 0 || y >= 32)
    return;

  int module = y / 8;
  int localY = y % 8;

  int driverColumn = module * 8 + x;

  mx.setPoint(localY, driverColumn, state);
}

// ======================================
// DRAW ROTATED + MIRRORED CHARACTER
// ======================================

void drawRotatedChar(char c, int yPosition)
{
  const Glyph* g = getGlyph(c);

  if (g == nullptr)
    return;

  for (int y = 0; y < 7; y++)
  {
    for (int x = 0; x < 5; x++)
    {
      if (g->rows[y][x] == '1')
      {
        // 90-degree clockwise rotation
        int rotatedX = 6 - y;
        int rotatedY = x;

        // Horizontal mirror
        if (mirrorLetters)
        {
          rotatedX = 7 - rotatedX;
        }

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
// DRAW COMPLETE MESSAGE
// ======================================

void drawMessage(int offset)
{
  mx.clear();

  int position = offset;

  for (int i = 0; message[i] != '\0'; i++)
  {
    if (message[i] != ' ')
    {
      drawRotatedChar(
        message[i],
        position
      );
    }

    position += 5 + letterGap;
  }
}

// ======================================
// RESET SCROLL
// ======================================

void resetScroll()
{
  textHeight = strlen(message) * (5 + letterGap);

  if (scrollDown)
    scrollY = -textHeight;
  else
    scrollY = DISPLAY_HEIGHT;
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

</style>

</head>

<body>

<div class="container">

<div class="header">

<h1>LED MATRIX STUDIO</h1>

<p>ESP8266 Wireless Display Controller</p>

<span class="status">● DEVICE CONNECTED</span>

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
  placeholder="Enter your text"
>

<button onclick="applySettings()">
APPLY TEXT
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

<h3>⚡ Quick Actions</h3>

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

async function setPreset(text) {

  $("text").value = text;

  await applySettings();

}

async function applySettings() {

  const params = new URLSearchParams();

  params.set("text", $("text").value);

  params.set("speed", $("speed").value);

  params.set("brightness", $("brightness").value);

  params.set("direction", $("direction").value);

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

</script>

</body>
</html>

)rawliteral";

// ======================================
// UPDATE MESSAGE
// ======================================

void updateMessage(String input)
{
  int index = 0;

  for (unsigned int i = 0;
       i < input.length() && index < 40;
       i++)
  {
    char c = input[i];

    if ((c >= 'A' && c <= 'Z') ||
        (c >= 'a' && c <= 'z') ||
        c == ' ')
    {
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

void handleRoot()
{
  server.send_P(
    200,
    "text/html",
    dashboard
  );
}

// ======================================
// SETTINGS HANDLER
// ======================================

void handleSettings()
{
  if (server.hasArg("text"))
  {
    updateMessage(server.arg("text"));
  }

  if (server.hasArg("speed"))
  {
    scrollSpeed = constrain(
      server.arg("speed").toInt(),
      20,
      1000
    );
  }

  if (server.hasArg("brightness"))
  {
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

  if (server.hasArg("direction"))
  {
    scrollDown =
      server.arg("direction") == "down";
  }

  if (server.hasArg("mirror"))
  {
    mirrorLetters =
      server.arg("mirror") == "1";
  }

  resetScroll();

  server.send(
    200,
    "application/json",
    "{\"ok\":true}"
  );
}

// ======================================
// SETUP
// ======================================

void setup()
{
  Serial.begin(115200);

  mx.begin();

  mx.control(
    MD_MAX72XX::INTENSITY,
    brightness
  );

  mx.clear();

  resetScroll();

  // Start Wi-Fi hotspot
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

  server.on("/", handleRoot);

  server.on("/set", handleSettings);

  server.begin();

  Serial.println("Web server started");
}

// ======================================
// MAIN LOOP
// ======================================

void loop()
{
  server.handleClient();

  unsigned long currentTime = millis();

  if (currentTime - previousTime >=
      (unsigned long)scrollSpeed)
  {
    previousTime = currentTime;

    drawMessage(scrollY);

    if (scrollDown)
    {
      // Top to bottom
      scrollY++;

      if (scrollY > DISPLAY_HEIGHT)
        resetScroll();
    }
    else
    {
      // Bottom to top
      scrollY--;

      if (scrollY < -textHeight)
        resetScroll();
    }
  }
}
