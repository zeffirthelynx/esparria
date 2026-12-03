#include <FastLED.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
TFT_eSprite player_spr = TFT_eSprite(&tft);

const int seed = 15;

const int block_size = 15;
const int world_h = 32;
const int world_w = 256;
uint8_t world[world_w * world_h];

const int PIN_JOY_X  = 34;
const int PIN_JOY_Y  = 35;
const int PIN_JOY_SW = 33;
const int PIN_BTN_Place = 26;
const int PIN_BTN_Remove = 27;
const int PIN_BTN_Swap = 25;
int8_t selected_block_id = 1;
const int max_blocks = 6;
int8_t last_dir_x = 1;
int8_t last_dir_y = 0;
int16_t px = 10 * block_size;
int16_t py = 0;
int16_t vx = 0;
int16_t vy = 0;
bool onGround = false;
bool lastSwapState = false;
// 'zeffirka__', 15x15px
const uint16_t zeffirka [] PROGMEM = {
  0x5462, 0x21c1, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x21c1, 0x5462, 0x21c1, 
  0x58a2, 0x32c2, 0x32c2, 0x0000, 0x0000, 0x2a42, 0x0000, 0x2a42, 0x0000, 0x0000, 0x32c2, 0x32c2, 0x58a2, 0x21c1, 0x0000, 0x32c2, 
  0x7d68, 0x4304, 0x32c2, 0x2a42, 0x4c25, 0x2a42, 0x2a42, 0x4c25, 0x32c2, 0x4304, 0x7d68, 0x32c2, 0x0000, 0x0000, 0x32c2, 0x7d68, 
  0x7d68, 0x4304, 0x32c2, 0x4c25, 0x4c25, 0x4c25, 0x32c2, 0x4304, 0x7d68, 0x7d68, 0x32c2, 0x0000, 0x0000, 0x32c2, 0x7d68, 0x64c5, 
  0x64c5, 0x32c2, 0x32c2, 0x6505, 0x6505, 0x32c2, 0x64c5, 0x64c5, 0x7d68, 0x32c2, 0x0000, 0x0000, 0x32c2, 0x32c2, 0x64c5, 0x6505, 
  0x6505, 0x6505, 0x6505, 0x6505, 0x6505, 0x6505, 0x64c5, 0x6505, 0x32c2, 0x0000, 0x0000, 0x0000, 0x32c2, 0x6505, 0x6505, 0x18e2, 
  0x6505, 0x6505, 0x6505, 0x18e2, 0x6505, 0x6505, 0x32c2, 0x0000, 0x0000, 0x0000, 0x0000, 0x6505, 0x6505, 0x18e2, 0x6505, 0x18e2, 
  0x6505, 0x18e2, 0x6505, 0x18e2, 0x6505, 0x6505, 0x0000, 0x0000, 0x0000, 0x0000, 0x32c2, 0x6505, 0x6505, 0x6505, 0x6505, 0x6505, 
  0x6505, 0x6505, 0x6505, 0x6505, 0x32c2, 0x0000, 0x0000, 0x0000, 0x32c2, 0x32c2, 0x6505, 0x6505, 0xae50, 0xae50, 0x2a04, 0xae50, 
  0xae50, 0x6505, 0x6505, 0x32c2, 0x32c2, 0x0000, 0x0000, 0x32c2, 0x6505, 0xae50, 0xae50, 0x18e2, 0xae50, 0x18e2, 0xae50, 0x18e2, 
  0xae50, 0xae50, 0x6505, 0x6505, 0x0000, 0x0000, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0x18e2, 0xae50, 0x18e2, 0xae50, 0xae50, 
  0xae50, 0xae50, 0xae50, 0x0000, 0x5b69, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 0xae50, 
  0xae50, 0xae50, 0x5b69, 0x5b69, 0xae50, 0xae50, 0x5b69, 0x5b69, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x5b69, 0xae50, 0xae50, 
  0xae50, 0x5b69, 0x0000, 0x5b69, 0xae50, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xae50, 0x5b69, 
  0x0000
};
constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
constexpr uint16_t color_grass  = rgb565(49, 145, 19);
constexpr uint16_t color_player = rgb565(10, 25, 240);
constexpr uint16_t color_dirt   = rgb565(59, 42, 34);
constexpr uint16_t color_wood   = rgb565(138, 92, 69);
constexpr uint16_t color_leaf   = rgb565(14, 71, 30);
constexpr uint16_t color_stone  = rgb565(110, 110, 110);
constexpr uint16_t color_yellow  = rgb565(220,220, 11);
constexpr uint16_t color_sky  = rgb565(181, 255, 251);
constexpr uint16_t color_orange  = rgb565(227, 110, 14);
void worldgen(uint16_t seed) {
  randomSeed(seed);
  for (uint16_t x = 0; x < world_w; x++) {
    uint8_t n = inoise8(x * 18 + seed);
    uint16_t ground_y = map(n, 0, 255, 6, 16);

for (uint16_t y = 0; y < world_h; y++) {
  if (y < ground_y) {
    world[y * world_w + x] = 0;
  } else if (y == ground_y) {
    world[y * world_w + x] = 1;
    if (random(100) < 15) {
      settree(x, y - 1);
    }
  } else if (y < ground_y + 4) {
    world[y * world_w + x] = 2;
  } else {
    world[y * world_w + x] = 3;
  }
}

  } 
}

void settree(int16_t x, int16_t y) {
  if ((getcell(x-1, y+1)!=1) and (getcell(x-1, y+1)!=2))  {setcell (x-1, y+1, 4);}
  if ((getcell(x-1, y+2)!=1) and (getcell(x-1, y+2)!=2)) {setcell (x-1, y+2, 4);}
  setcell(x - 1, y, 4);
  setcell(x - 1, y - 1, 4);
  setcell(x - 1, y - 2, 4);
  setcell(x - 1, y - 3, 4);
  setcell(x - 1, y - 4, 4);

  setcell(x - 2, y - 5, 5);
  setcell(x - 1, y - 5, 5);
  setcell(x,     y - 5, 5);

  setcell(x - 2, y - 6, 5);
  setcell(x - 1, y - 6, 5);
  setcell(x,     y - 6, 5);

  setcell(x - 2, y - 7, 5);
  setcell(x - 1, y - 7, 5);
  setcell(x,     y - 7, 5);
}

uint8_t getcell(int16_t x, int16_t y) {
  if (x < 0 || x >= world_w || y < 0 || y >= world_h) return 3;
  return world[y * world_w + x];
}
void setcell(int16_t x, int16_t y, int8_t block) {
  if (x < 0 || x >= world_w || y < 0 || y >= world_h) return;
   world[y * world_w + x] = block;
}
void updatePhysics() {
  px += vx;
  int16_t cx = (px + 7) / block_size;
  int16_t cy = (py + 7) / block_size;

  for (int16_t y = cy - 1; y <= cy + 1; y++) {
    for (int16_t x = cx - 1; x <= cx + 1; x++) {
      if (getcell(x, y) != 0) {
        int16_t bx = x * block_size;
        int16_t by = y * block_size;
        if (abs(px - bx) < block_size && abs(py - by) < block_size) {
          if (vx > 0) px = bx - block_size;
          if (vx < 0) px = bx + block_size;
        }
      }
    }
  }

  py += vy;
  onGround = false;
  cx = (px + 7) / block_size;
  cy = (py + 7) / block_size;

  for (int16_t y = cy - 1; y <= cy + 1; y++) {
    for (int16_t x = cx - 1; x <= cx + 1; x++) {
      if (getcell(x, y) != 0) {
        int16_t bx = x * block_size;
        int16_t by = y * block_size;
        if (abs(px - bx) < block_size && abs(py - by) < block_size) {
          if (vy > 0) {
            py = by - block_size;
            vy = 0;
            onGround = true;
          } else if (vy < 0) {
            py = by + block_size;
            vy = 0;
          }
        }
      }
    }
  }
}

void setup() {
  pinMode(13, OUTPUT);
  player_spr.createSprite(15, 15);

player_spr.pushImage(0, 0, 15, 15, zeffirka);
  tft.init(); 
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  spr.createSprite(240, 135);
  spr.setSwapBytes(true);
  pinMode(PIN_JOY_SW, INPUT_PULLUP);
  pinMode(PIN_BTN_Place, INPUT_PULLUP);
  pinMode(PIN_BTN_Remove, INPUT_PULLUP);
   pinMode(PIN_BTN_Swap, INPUT_PULLUP);
   digitalWrite(13, HIGH);
   delay(500);
  worldgen(seed);
digitalWrite(13, LOW); 
}

void loop() { 


  int rawX = analogRead(PIN_JOY_X);
  int rawY = analogRead(PIN_JOY_Y);
  bool btnJump = (digitalRead(PIN_JOY_SW) == LOW);
  bool btnPlace = (digitalRead(PIN_BTN_Place) == LOW);
  bool btnRemove = (digitalRead(PIN_BTN_Remove) == LOW);
  bool btnSwap = (digitalRead(PIN_BTN_Swap) == LOW);
  uint16_t testColor = TFT_RED;

  if (btnPlace) {
    int16_t cx = (px + 7) / block_size;
  int16_t cy = (py + 7) / block_size;
   setcell(cx + last_dir_x, cy + last_dir_y, selected_block_id);
  }
  if (btnRemove) {
    int16_t cx = (px + 7) / block_size;
  int16_t cy = (py + 7) / block_size;
   setcell(cx + last_dir_x, cy + last_dir_y, 0);
  }
 if (btnSwap && !lastSwapState) {
  if (selected_block_id < max_blocks) {
    selected_block_id++;
  } else {
    selected_block_id = 1;
  }
}
lastSwapState = btnSwap;

  vx = 0;
  if (rawY < 1200) {
    vx = 3;
    last_dir_x = 1;
    last_dir_y = 0;
  } else if (rawY > 2800) {
    vx = -3;
    last_dir_x = -1;
    last_dir_y = 0;
  } else if (rawX < 1200) {
    last_dir_x = 0;
    last_dir_y = -1;
  } else if (rawX > 2800) {
    last_dir_x = 0;
    last_dir_y = 1;
  }

  if ((rawX < 1200 || btnJump) && onGround) {
    vy = -9;
  }

  vy += 1;
  if (vy > 10) vy = 10;

  updatePhysics();

  int16_t cam_x = px - 112;
  int16_t cam_y = py - 60;

  spr.fillSprite(color_sky);

  for (uint16_t y = 0; y < world_h; y++) {
    int16_t screen_y = y * block_size - cam_y;
    if (screen_y < -block_size || screen_y > 135) continue;

    for (uint16_t x = 0; x < world_w; x++) {
      int16_t screen_x = x * block_size - cam_x;
      if (screen_x < -block_size || screen_x > 240) continue;

      uint8_t cell = getcell(x, y);
      if (cell == 0) continue;

      uint16_t color = color_stone;
      if (cell == 1) color = color_grass;
      else if (cell == 2) color = color_dirt;
      else if (cell == 3) color = color_stone;
      else if (cell == 4) color = color_wood;
      else if (cell == 5) color = color_leaf;
      else if (cell == 6) color = color_orange;
      spr.fillRect(screen_x, screen_y, block_size, block_size, color);
    }
  }
  int16_t cx = (px + 7) / block_size;
  int16_t cy = (py + 7) / block_size;
  int16_t csx = cx * block_size - cam_x + last_dir_x * block_size;
  int16_t csy = cy * block_size - cam_y + last_dir_y * block_size;
  spr.fillRect(csx, csy, block_size, block_size, color_yellow);
  player_spr.pushToSprite(&spr, 112, 60, 0x0000);

  spr.pushSprite(0, 0);
  delay(25);
}
