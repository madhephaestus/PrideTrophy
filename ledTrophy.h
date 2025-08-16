
#include <FastLED.h>
#include "trophy.h"

#ifndef LED_TROPHY_H_
#define LED_TROPHY_H_



// Initialize & Setup
void initLedStrip();
void setHeartsOff();
void setHearts();


// LED display modes
void modeHeartOff(uint8_t cycle);
void modeHeartOneOn(uint8_t cycle);
void modeHeartOffWithFade(uint8_t cycle, uint8_t tick);
void modeHeartOneOnWithFade(uint8_t cycle, uint8_t tick);
void modeHeartOneOnWithFadeInOut (uint8_t cycle, uint8_t tick);
void modeHeartColorRotate(uint8_t cycle);
void modeHeartSolidShift(uint8_t cycle);


// Helper Functions
void setHeartColor(uint8_t heartNumber, CRGB color);

void fadeLightRange(uint16_t from, uint16_t to, uint8_t fadeBy);
void fadeHeartByTick(uint8_t heartNumber);
void fadeAllByTick();

void brightenHeartByTick(uint8_t heartNumber);


#endif //LED_TROPHY_H_