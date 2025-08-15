#include "unihiker_k10.h"

// 8-8-8 RGB to 32-bit color
#define C32(r, g, b) (((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b)

uint32_t _palette32[] =
{
    C32(0, 0, 0),
    C32(255, 0, 0),     // 1 red
    C32(222, 151, 81),  // 2 brown
    C32(255, 0, 255),   // 3 pink
    C32(0, 0, 0),
    C32(0, 255, 255),   // 5 cyan
    C32(71, 84, 255),   // 6 mid blue
    C32(255, 184, 81),  // 7 lt brown
    C32(0, 0, 0),
    C32(255, 255, 0),   // 9 yellow
    C32(0, 0, 0),
    C32(33, 33, 255),   // 11 blue
    C32(0, 255, 0),     // 12 green
    C32(71, 84, 174),   // 13 aqua
    C32(255, 184, 174), // 14 lt pink
    C32(222, 222, 255), // 15 whiteish
};

/******************************************************************************/
/*   drawIndexedmap                                                           */
/******************************************************************************/
void drawIndexedmap(UNIHIKER_K10* k10, uint8_t* indexmap, int16_t x, uint16_t y) 
{
    byte i = 0;
    int start_x = 0;
    uint32_t color = _palette32[indexmap[0]];
    for (byte tmpY = 0; tmpY < 8; tmpY++) {
        byte width = 1;
        for (byte tmpX = 0; tmpX < 8; tmpX++) {
            uint32_t next_color = _palette32[indexmap[++i]];
            
            if ((color != next_color && width >= 1) || tmpX == 7)  {
                start_x = x + tmpX - width + 1;
                k10->canvas->canvasLine(start_x, y + tmpY,
                                        start_x + width, y + tmpY,
                                        color);
                
                color = next_color;
                width = 0;
            }
            width++;
        }
    }
}
