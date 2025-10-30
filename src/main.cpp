#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <math.h>
#include <pgmspace.h>

// --- Auto mode cycling ---
bool     autoCycle        = true;      // start cycling by default (set false to stop)
uint32_t cycleIntervalMs  = 10000;     // 10 seconds per mode
uint32_t lastModeSwitchMs = 0;

/* ===================== Matrix: two 16x16 side-by-side => 32x16 ===================== */
#define PIN_DATA 14
#define PANEL_W  16
#define PANEL_H  16
#define PANELS_X 2
#define PANELS_Y 1
#define WIDTH    (PANEL_W * PANELS_X)   // 32
#define HEIGHT   (PANEL_H * PANELS_Y)   // 16
#define NUM_LEDS (WIDTH * HEIGHT)

/* ---------- LEFT panel (fixed typical mapping) ---------- */
const uint8_t P1_SERPENTINE = 1;
const uint8_t P1_ORIGIN_TOP = 1;
const uint8_t P1_ORIGIN_LEFT= 1;

/* ---------- RIGHT panel (runtime flips) ---------- */
uint8_t P2_SERPENTINE = 1;
uint8_t P2_ORIGIN_TOP = 1;
uint8_t P2_ORIGIN_LEFT= 1;

/* ---------- Per-panel rotation (0,90,180,270) ---------- */
uint16_t P1_ROT = 90;
uint16_t P2_ROT = 90;

/* ---------- Strip & timing ---------- */
Adafruit_NeoPixel strip(NUM_LEDS, PIN_DATA, NEO_GRB + NEO_KHZ800);
uint16_t frameDelayMs = 18;     // global step (lower = faster)

/* ===================== Mapping helpers ===================== */
static inline void rotLocal(uint8_t &x, uint8_t &y, uint16_t rotDeg){
  uint8_t ox=x, oy=y;
  switch(rotDeg % 360){
    case 0:   break;
    case 90:  x = (uint8_t)(PANEL_H - 1 - oy); y = ox; break;            // CW
    case 180: x = (uint8_t)(PANEL_W - 1 - ox); y = (uint8_t)(PANEL_H - 1 - oy); break;
    case 270: x = oy; y = (uint8_t)(PANEL_W - 1 - ox); break;            // CCW
  }
}

static inline uint16_t mapInPanel(uint8_t x, uint8_t y,
                                  uint8_t serp, uint8_t top, uint8_t left) {
  if (!left)  x = (PANEL_W - 1) - x;
  if (!top)   y = (PANEL_H - 1) - y;
  if (serp) return (y & 1) ? (y * PANEL_W + (PANEL_W - 1 - x))
                           : (y * PANEL_W + x);
  return y * PANEL_W + x;
}

uint16_t XY(uint8_t gx, uint8_t gy) {
  if (gx >= WIDTH)  gx = WIDTH-1;
  if (gy >= HEIGHT) gy = HEIGHT-1;

  uint8_t panelX = gx / PANEL_W;         // 0 = left, 1 = right
  uint8_t lx     = gx % PANEL_W;
  uint8_t ly     = gy % PANEL_H;
  uint16_t base  = panelX * (PANEL_W * PANEL_H);

  if (panelX == 0){
    rotLocal(lx, ly, P1_ROT);
    return base + mapInPanel(lx, ly, P1_SERPENTINE, P1_ORIGIN_TOP, P1_ORIGIN_LEFT);
  } else {
    rotLocal(lx, ly, P2_ROT);
    return base + mapInPanel(lx, ly, P2_SERPENTINE, P2_ORIGIN_TOP, P2_ORIGIN_LEFT);
  }
}

static inline void setXY(uint8_t x, uint8_t y, uint32_t c){ strip.setPixelColor(XY(x,y), c); }
static inline uint32_t RGB(uint8_t r,uint8_t g,uint8_t b){ return strip.Color(r,g,b); }
static inline uint32_t HSV16(uint16_t h, uint8_t s=255, uint8_t v=255){
  return strip.gamma32(strip.ColorHSV(h, s, v));
}
static inline void clearAll(){ for (uint16_t i=0;i<NUM_LEDS;i++) strip.setPixelColor(i,0); }

/* ===================== 5x7 Font (ASCII 32..90) ===================== */
const uint8_t FONT5x7[][5] PROGMEM = {
  /* 32 ' ' */ {0x00,0x00,0x00,0x00,0x00},
  /* 33 '!' */ {0x00,0x00,0x5F,0x00,0x00},
  /* 34 '"'*/  {0x00,0x07,0x00,0x07,0x00},
  /* 35 '#' */ {0x14,0x7F,0x14,0x7F,0x14},
  /* 36 '$' */ {0x24,0x2A,0x7F,0x2A,0x12},
  /* 37 '%' */ {0x23,0x13,0x08,0x64,0x62},
  /* 38 '&' */ {0x36,0x49,0x55,0x22,0x50},
  /* 39 '''*/  {0x00,0x05,0x03,0x00,0x00},
  /* 40 '(' */ {0x00,0x1C,0x22,0x41,0x00},
  /* 41 ')' */ {0x00,0x41,0x22,0x1C,0x00},
  /* 42 '*' */ {0x14,0x08,0x3E,0x08,0x14},
  /* 43 '+' */ {0x08,0x08,0x3E,0x08,0x08},
  /* 44 ',' */ {0x00,0x50,0x30,0x00,0x00},
  /* 45 '-' */ {0x08,0x08,0x08,0x08,0x08},
  /* 46 '.' */ {0x00,0x60,0x60,0x00,0x00},
  /* 47 '/' */ {0x20,0x10,0x08,0x04,0x02},
  /* 48 '0' */ {0x3E,0x51,0x49,0x45,0x3E},
  /* 49 '1' */ {0x00,0x42,0x7F,0x40,0x00},
  /* 50 '2' */ {0x42,0x61,0x51,0x49,0x46},
  /* 51 '3' */ {0x21,0x41,0x45,0x4B,0x31},
  /* 52 '4' */ {0x18,0x14,0x12,0x7F,0x10},
  /* 53 '5' */ {0x27,0x45,0x45,0x45,0x39},
  /* 54 '6' */ {0x3C,0x4A,0x49,0x49,0x30},
  /* 55 '7' */ {0x01,0x71,0x09,0x05,0x03},
  /* 56 '8' */ {0x36,0x49,0x49,0x49,0x36},
  /* 57 '9' */ {0x06,0x49,0x49,0x29,0x1E},
  /* 58 ':' */ {0x00,0x36,0x36,0x00,0x00},
  /* 59 ';' */ {0x00,0x56,0x36,0x00,0x00},
  /* 60 '<' */ {0x08,0x14,0x22,0x41,0x00},
  /* 61 '=' */ {0x14,0x14,0x14,0x14,0x14},
  /* 62 '>' */ {0x00,0x41,0x22,0x14,0x08},
  /* 63 '?' */ {0x02,0x01,0x51,0x09,0x06},
  /* 64 '@' */ {0x32,0x49,0x79,0x41,0x3E},
  /* 65 'A' */ {0x7E,0x11,0x11,0x11,0x7E},
  /* 66 'B' */ {0x7F,0x49,0x49,0x49,0x36},
  /* 67 'C' */ {0x3E,0x41,0x41,0x41,0x22},
  /* 68 'D' */ {0x7F,0x41,0x41,0x22,0x1C},
  /* 69 'E' */ {0x7F,0x49,0x49,0x49,0x41},
  /* 70 'F' */ {0x7F,0x09,0x09,0x09,0x01},
  /* 71 'G' */ {0x3E,0x41,0x49,0x49,0x7A},
  /* 72 'H' */ {0x7F,0x08,0x08,0x08,0x7F},
  /* 73 'I' */ {0x00,0x41,0x7F,0x41,0x00},
  /* 74 'J' */ {0x20,0x40,0x41,0x3F,0x01},
  /* 75 'K' */ {0x7F,0x08,0x14,0x22,0x41},
  /* 76 'L' */ {0x7F,0x40,0x40,0x40,0x40},
  /* 77 'M' */ {0x7F,0x02,0x0C,0x02,0x7F},
  /* 78 'N' */ {0x7F,0x04,0x08,0x10,0x7F},
  /* 79 'O' */ {0x3E,0x41,0x41,0x41,0x3E},
  /* 80 'P' */ {0x7F,0x09,0x09,0x09,0x06},
  /* 81 'Q' */ {0x3E,0x41,0x51,0x21,0x5E},
  /* 82 'R' */ {0x7F,0x09,0x19,0x29,0x46},
  /* 83 'S' */ {0x46,0x49,0x49,0x49,0x31},
  /* 84 'T' */ {0x01,0x01,0x7F,0x01,0x01},
  /* 85 'U' */ {0x3F,0x40,0x40,0x40,0x3F},
  /* 86 'V' */ {0x1F,0x20,0x40,0x20,0x1F},
  /* 87 'W' */ {0x7F,0x20,0x18,0x20,0x7F},
  /* 88 'X' */ {0x63,0x14,0x08,0x14,0x63},
  /* 89 'Y' */ {0x07,0x08,0x70,0x08,0x07},
  /* 90 'Z' */ {0x61,0x51,0x49,0x45,0x43}
};

int fontIndex(char ch){
  if (ch==' ') return 0;
  if (ch>='!' && ch<='Z') return (ch - '!' + 1);
  return -1; // unsupported
}

int drawChar5x7(int x, int y, char ch, uint32_t color){
  int idx = fontIndex(ch); if (idx<0) return 6;
  for (uint8_t col=0; col<5; col++){
    uint8_t bits = pgm_read_byte(&FONT5x7[idx][col]);
    for (uint8_t row=0; row<7; row++){
      if (bits & (1<<(6-row))) setXY(x+col, y+row, color);
    }
  }
  return 6; // 5px + 1px spacing
}

int drawText5x7(int ox, int oy, const String& s, uint32_t color, int count=-1){
  int x = ox; int n = (count<0)? s.length() : min((int)s.length(), count);
  for (int i=0;i<n;i++) x += drawChar5x7(x, oy, s.charAt(i), color);
  return x - ox;
}

/* ===================== MODE 1: Rainbow flow ===================== */
// (Rainbow variables moved from MODE 3)

/* ===================== MODE 2: Inward Arrows ===================== */
void drawInwardArrows(){
  uint32_t arrowColor = HSV16((millis() / 30) % 65535, 255, 200);
  
  // Animation offset - arrows move toward center
  int animOffset = (millis() / 150) % 8; // 0-7 pixel animation cycle
  
  // LEFT ARROW pointing right (>)
  int leftBase = 2 + animOffset; // moves from left toward center
  
  // Arrow shaft (horizontal line)
  for (int x = leftBase; x < leftBase + 5; x++) {
    setXY(x, 8, arrowColor); // middle horizontal line
  }
  
  // Arrow head (triangle pointing right)
  setXY(leftBase + 5, 8, arrowColor);     // tip
  setXY(leftBase + 4, 7, arrowColor);     // upper diagonal
  setXY(leftBase + 4, 9, arrowColor);     // lower diagonal
  setXY(leftBase + 3, 6, arrowColor);     // upper diagonal
  setXY(leftBase + 3, 10, arrowColor);    // lower diagonal
  
  // RIGHT ARROW pointing left (<)
  int rightBase = 29 - animOffset; // moves from right toward center
  
  // Arrow shaft (horizontal line)
  for (int x = rightBase; x > rightBase - 5; x--) {
    setXY(x, 8, arrowColor); // middle horizontal line
  }
  
  // Arrow head (triangle pointing left)
  setXY(rightBase - 5, 8, arrowColor);    // tip
  setXY(rightBase - 4, 7, arrowColor);    // upper diagonal
  setXY(rightBase - 4, 9, arrowColor);    // lower diagonal
  setXY(rightBase - 3, 6, arrowColor);    // upper diagonal
  setXY(rightBase - 3, 10, arrowColor);   // lower diagonal
}

/* ===================== MODE 3: Text Display ===================== */
void drawText(){
  String text = "HELLO WORLD";
  uint32_t color = HSV16(43690, 255, 200); // Cyan color
  
  // Fix text centering - "HELLO WORLD" is 11 chars = 11*6-1 = 65 pixels
  // But our display is only 32 pixels wide, so we need to use shorter text
  text = "HELLO";
  
  // Calculate position to center the text properly
  int textWidth = text.length() * 6 - 1; // 5*6-1 = 29 pixels
  int x = (WIDTH - textWidth) / 2;        // (32-29)/2 = 1.5 -> 1
  int y = (HEIGHT - 7) / 2;              // (16-7)/2 = 4.5 -> 4
  
  drawText5x7(x, y, text, color);
}

/* ===================== MODE 4: Bricks + Ball ===================== */
/* Brick grid: bricks are 2x2 blocks near the top */
const uint8_t BRICK_W = 2, BRICK_H = 2;
const uint8_t BRICK_COLS = WIDTH / BRICK_W;     // 16
const uint8_t BRICK_ROWS = 6;                   // 6 rows => 12 px tall
bool bricks[BRICK_ROWS][BRICK_COLS];

float ballX = WIDTH * 0.5f;
float ballY = HEIGHT - 3;
float ballVX = 0.65f;   // pixels per frame
float ballVY = -0.55f;
uint32_t brickSeedHue = 0;

void resetBricks(){
  for (uint8_t r=0;r<BRICK_ROWS;r++)
    for (uint8_t c=0;c<BRICK_COLS;c++)
      bricks[r][c] = true;
  brickSeedHue = (millis()/10) % 65535;
  ballX = WIDTH * 0.5f;
  ballY = HEIGHT - 3;
  ballVX = 0.75f; ballVY = -0.60f;
}

void drawBricks(){
  for (uint8_t r=0;r<BRICK_ROWS;r++){
    for (uint8_t c=0;c<BRICK_COLS;c++){
      if (!bricks[r][c]) continue;
      // Color by row/col for variety
      uint16_t h = (brickSeedHue + (r*1200 + c*600)) % 65535;
      uint32_t col = HSV16(h, 240, 180);
      uint8_t x0 = c*BRICK_W, y0 = r*BRICK_H;
      for (uint8_t dy=0; dy<BRICK_H; dy++)
        for (uint8_t dx=0; dx<BRICK_W; dx++)
          setXY(x0+dx, y0+dy, col);
    }
  }
}

void updateBall(){
  // Move
  float nx = ballX + ballVX;
  float ny = ballY + ballVY;

  // Wall bounce
  if (nx < 1){ nx = 1; ballVX = -ballVX; }
  if (nx > WIDTH-2){ nx = WIDTH-2; ballVX = -ballVX; }
  if (ny < 1){ ny = 1; ballVY = -ballVY; }
  if (ny > HEIGHT-2){ ny = HEIGHT-2; ballVY = -fabs(ballVY); } // bounce upward from bottom

  // Brick collision (check cell the center moves into)
  uint8_t cellX = (uint8_t)roundf(nx);
  uint8_t cellY = (uint8_t)roundf(ny);
  if (cellY < BRICK_ROWS*BRICK_H){
    uint8_t bc = cellX / BRICK_W;
    uint8_t br = cellY / BRICK_H;
    if (br < BRICK_ROWS && bc < BRICK_COLS && bricks[br][bc]){
      bricks[br][bc] = false;           // knock it out
      ballVY = -ballVY;                 // simple bounce
      ny = ballY + ballVY;              // apply after bounce
    }
  }

  ballX = nx; ballY = ny;
}

void drawBall(){
  uint32_t c = RGB(255,255,200);
  setXY((uint8_t)roundf(ballX), (uint8_t)roundf(ballY), c);
}

uint16_t rainbowBaseHue = 0;
uint8_t  rainbowSat = 255;
uint8_t  rainbowVal = 120;      // also affected by strip.setBrightness()
float    rainbowSpeed = 0.40f;  // hue step per frame
int8_t   rainbowDir = 1;

void drawRainbow(){
  rainbowBaseHue = (rainbowBaseHue + (uint16_t)(rainbowSpeed * 256 * rainbowDir)) % 65535;
  for (uint8_t y=0; y<HEIGHT; y++){
    for (uint8_t x=0; x<WIDTH; x++){
      // slight diagonal phase so it "moves"
      uint16_t h = (rainbowBaseHue + (x*350) + (y*180)) % 65535;
      setXY(x,y, HSV16(h, rainbowSat, rainbowVal));
    }
  }
}

/* ===================== Mode switch & serial ===================== */
uint8_t MODE = 1; // 1=rainbow, 2=arrows, 3=text, 4=bricks
uint8_t lastMODE = 0; // Track mode changes

void printHelp(){
  Serial.println(F("\n=== 32x16 Modes Framework ==="));
  Serial.println(F("cycle on|off          : enable/disable auto mode rotate"));
  Serial.println(F("cycle <ms>            : set interval (e.g., 10000 = 10s)"));
  Serial.println(F("m 1            : Mode 1 = rainbow flow"));
  Serial.println(F("m 2            : Mode 2 = inward arrows"));
  Serial.println(F("m 3            : Mode 3 = text display"));
  Serial.println(F("m 4            : Mode 4 = bricks + ball"));
  Serial.println(F("speed <ms>     : frame delay (e.g., 10..60)"));
  Serial.println(F("b <0..255>     : brightness"));
  Serial.println(F("rot p1 <0|90|180|270>   : rotate LEFT panel"));
  Serial.println(F("rot p2 <0|90|180|270>   : rotate RIGHT panel"));
  Serial.println(F("flip left/top/serp      : flip RIGHT panel mapping"));
  Serial.println(F("reset bricks   : reset brick field (mode 2)"));
  Serial.println(F("rain sat <0-255> | rain val <0-255> | rain speed <0.05-2.0> | rain dir +/-1"));
  Serial.println(F("h              : help"));
}

void handleSerial(){
  static String line;
  while (Serial.available()){
    char ch = Serial.read();
    if (ch=='\n' || ch=='\r'){
      if (line.length()){
        if (line=="h") printHelp();
        else if (line=="m 1"){ MODE=1; Serial.println(F("Mode 1: rainbow")); }
        else if (line=="m 2"){ MODE=2; Serial.println(F("Mode 2: arrows")); }
        else if (line=="m 3"){ MODE=3; Serial.println(F("Mode 3: text")); }
        else if (line=="m 4"){ MODE=4; Serial.println(F("Mode 4: bricks")); }
        else if (line.startsWith("speed ")){
          int v = line.substring(6).toInt();
          frameDelayMs = (uint16_t) constrain(v, 5, 120);
          Serial.print(F("frameDelayMs=")); Serial.println(frameDelayMs);
        } else if (line.startsWith("b ")){
          int v = constrain(line.substring(2).toInt(), 0, 255);
          strip.setBrightness((uint8_t)v); strip.show();
          Serial.print(F("brightness=")); Serial.println(v);
        } else if (line.startsWith("rot p1 ")){
          P1_ROT = (uint16_t) line.substring(7).toInt(); Serial.print(F("P1_ROT=")); Serial.println(P1_ROT);
        } else if (line.startsWith("rot p2 ")){
          P2_ROT = (uint16_t) line.substring(7).toInt(); Serial.print(F("P2_ROT=")); Serial.println(P2_ROT);
        } else if (line=="flip left"){ P2_ORIGIN_LEFT ^= 1;  Serial.print(F("P2_ORIGIN_LEFT=")); Serial.println(P2_ORIGIN_LEFT); }
        else if (line=="flip top")  { P2_ORIGIN_TOP  ^= 1;  Serial.print(F("P2_ORIGIN_TOP="));  Serial.println(P2_ORIGIN_TOP); }
        else if (line=="flip serp") { P2_SERPENTINE  ^= 1;  Serial.print(F("P2_SERPENTINE="));  Serial.println(P2_SERPENTINE); }
        else if (line=="reset bricks"){ resetBricks(); Serial.println(F("Bricks reset")); }
        else if (line.startsWith("rain sat ")){ rainbowSat = (uint8_t)constrain(line.substring(9).toInt(),0,255); }
        else if (line.startsWith("rain val ")){ rainbowVal = (uint8_t)constrain(line.substring(9).toInt(),0,255); }
        else if (line.startsWith("rain speed ")){ rainbowSpeed = constrain(line.substring(11).toFloat(), 0.05f, 2.0f); }
        else if (line.startsWith("rain dir ")){ rainbowDir = (int8_t)constrain(line.substring(9).toInt(), -1, 1); if (rainbowDir==0) rainbowDir=1; }
        else if (line=="cycle on"){  autoCycle = true;  Serial.println(F("autoCycle=ON")); }
      else if (line=="cycle off"){ autoCycle = false; Serial.println(F("autoCycle=OFF")); }
      else if (line.startsWith("cycle ")){
        uint32_t v = (uint32_t)line.substring(6).toInt();
        if (v >= 1000 && v <= 600000) { cycleIntervalMs = v; Serial.print(F("cycleIntervalMs=")); Serial.println(cycleIntervalMs); }
      }
      // If user switches mode manually, reset the timer:
      else if (line=="m 1"){ MODE=1; lastModeSwitchMs = millis(); Serial.println(F("Mode 1: rainbow")); }
      else if (line=="m 2"){ MODE=2; lastModeSwitchMs = millis(); Serial.println(F("Mode 2: arrows")); }
      else if (line=="m 3"){ MODE=3; lastModeSwitchMs = millis(); Serial.println(F("Mode 3: text")); }
      else if (line=="m 4"){ MODE=4; lastModeSwitchMs = millis(); Serial.println(F("Mode 4: bricks")); }

        else { Serial.println(F("(unknown) type 'h'")); 
        }
        line = "";
      }
    } else {
      if (line.length() < 64) line += ch;
    }
  }
}

/* ===================== Setup / Loop ===================== */
void setup(){
  Serial.begin(115200);
  delay(30);
  strip.begin();
  strip.setBrightness(70);
  clearAll(); strip.show();
  lastModeSwitchMs = millis();

  // Start with bricks ready
  resetBricks();

  printHelp();
  Serial.println(F("Tip: confirm panel orientation with 'rot p1 ...' and 'rot p2 ...'"));
}

void loop(){
  handleSerial();

  // Auto mode rotation
  if (autoCycle && (millis() - lastModeSwitchMs >= cycleIntervalMs)) {
    MODE = (MODE % 4) + 1;                // cycles 1 -> 2 -> 3 -> 4 -> 1 ...
    lastModeSwitchMs = millis();
  }

  // Reset bricks when entering brick mode
  if (MODE != lastMODE) {
    if (MODE == 4) {
      resetBricks();
    }
    lastMODE = MODE;
  }

  static uint32_t lastMs=0;
  uint32_t now = millis();
  if (now - lastMs < frameDelayMs) return;
  lastMs = now;

  clearAll();

  if (MODE==1){
    drawRainbow();

  } else if (MODE==2){
    drawInwardArrows();

  } else if (MODE==3){
    drawText();

  } else { // MODE==4
    drawBricks();
    updateBall();
    drawBall();
  }

  strip.show();
}