# esparria
<img width="1728" height="985" alt="5222210444578203964" src="https://github.com/user-attachments/assets/8fcc3c48-0207-4d16-84fe-4b2aee812e37" />

terraria-like demake on esp 32

# requirements
You need to **install this libraries:**
 - `FastLED` for perlin noise and world generation
 - `TFT_eSPI` for rendering game world and controlling screen

# arduino-cli building 
   `arduino-cli compile --upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32doit-devkit-v1 ~/Arduino/esparria`
# controls and settings

Joystick **pins** can be controlled in

    const int PIN_JOY_X  = 34;
    const int PIN_JOY_Y  = 35;
    const int PIN_JOY_SW = 33;

World gen **seed** can be changed in  
`const int seed = 15`
     
Button **pins** can be changed in 

  

    const int PIN_BTN_Place = 26;
    const int PIN_BTN_Remove = 27;
    const int PIN_BTN_Swap = 25;
# thanks
inty for zeffirka sprite
[![CC BY-NC-SA 4.0](https://creativecommons.org/wp-content/themes/vocabulary-theme/vocabulary/svg/cc/license_badges/big/by_nc_sa.svg)](https://creativecommons.org)

