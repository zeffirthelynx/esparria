#include <FastLED.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);

const int block_size = 15;
const int world_h = 32;
const int world_w = 256;
uint8_t world[world_w * world_h];


int16_t player_x = 0;
int16_t player_y = 0;

constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
constexpr uint16_t color_grass  = rgb565(10, 255, 10);
constexpr uint16_t color_player = rgb565(10, 25, 240);
constexpr uint16_t color_dirt   = rgb565(59, 42, 34);
constexpr uint16_t color_stone  = rgb565(110, 110, 110);

void worldgen(uint16_t seed) {
  for (uint16_t x = 0; x < world_w; x++) {
    uint8_t n = inoise8(x * 18 + seed);

    uint16_t ground_y = map(n, 0, 255, 4, 12);

    for (uint16_t y = 0; y < world_h; y++) {
      if (y < ground_y)          world[y * world_w + x] = 0;
      else if (y == ground_y)    world[y * world_w + x] = 1;
      else if (y < ground_y + 4) world[y * world_w + x] = 2;
      else                       world[y * world_w + x] = 3;
    }
  } 
}

void setup() {
  tft.init(); 
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  spr.createSprite(240, 135);
  
  worldgen(123456);
}

uint8_t getcell(uint16_t x, uint16_t y) {
  return world[y * world_w + x];
}

void loop() {
  spr.fillSprite(TFT_BLACK);


  player_y -= 2; 

  for (uint16_t y = 0; y < world_h; y++) {
    for (uint16_t x = 0; x < world_w; x++) {
      uint8_t cell = getcell(x, y);
      if (cell == 0) continue;

      uint16_t color = color_stone;
      if (cell == 1) color = color_grass;
      else if (cell == 2) color = color_dirt;

      spr.fillRect(x * block_size + player_x, y * block_size + player_y, block_size, block_size, color);
    }
  }


  spr.fillRect(112, 60, block_size, block_size, color_player);

  spr.pushSprite(0, 0);
  delay(30);
}
