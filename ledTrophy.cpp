#include "ledTrophy.h"


CRGB leds[LED_COUNT];

uint32_t rainbow[] = {
    CRGB::Red,
    CRGB::Orange,
    CRGB::Yellow,
    CRGB::Green,
    CRGB::Blue,
    CRGB::Purple
};


// Display Modes
// ----------------------------------------------------------------------------
void modeHeartOff(uint8_t cycle) {

    setHeartColor(0, CRGB::Red);
    setHeartColor(1, CRGB::Orange);
    setHeartColor(2, CRGB::Yellow);
    setHeartColor(3, CRGB::Green);
    setHeartColor(4, CRGB::Blue);
    setHeartColor(5, CRGB::Purple);

    // just want one heart off
    setHeartColor(cycle, CRGB::Black);
}

void modeHeartOneOn(uint8_t cycle) {
    setHeartsOff();
    setHeartColor(cycle, rainbow[cycle]);
}

void modeHeartOffWithFade(uint8_t cycle, uint8_t tick) {

    if(tick = 0)
        setHearts();
    
    switch(cycle)
    {
        case 0:
            fadeHeartByTick(0);
            break;
        case 1:
            fadeHeartByTick(1);
            break;
        case 2:
            fadeHeartByTick(2);
            break;
        case 3:
            fadeHeartByTick(3);
            break;
        case 4:
            fadeHeartByTick(4);
            break;
        case 5:
            fadeHeartByTick(5);
            break;
        default:
            setHearts();
            break;
    }

}

void modeHeartOneOnWithFade(uint8_t cycle, uint8_t tick) {
    if(tick = 0) {
        setHeartsOff();
        setHeartColor(cycle, rainbow[cycle]);
    }

    switch(cycle)
    {
        case 0:
            fadeHeartByTick(0);
            break;
        case 1:
            fadeHeartByTick(1);
            break;
        case 2:
            fadeHeartByTick(2);
            break;
        case 3:
            fadeHeartByTick(3);
            break;
        case 4:
            fadeHeartByTick(4);
            break;
        case 5:
            fadeHeartByTick(5);
            break;
        default:
            setHearts();
            break;
    }

}

void modeHeartOneOnWithFadeInOut (uint8_t currentHeart, uint8_t tick) {

    // currentHeart is coming up
    // lastHeart is dimming down


    // Get previous heart
    uint8_t lastHeart = 0xFF;
    if(currentHeart == 0)
        lastHeart = 5;
    else 
        lastHeart = currentHeart - 1;

    // Default for new round, last heart is fully bright and dimming, current heart if off and brightening
    if(tick == 0) {
        setHeartsOff();
        setHeartColor(lastHeart, rainbow[lastHeart]);
        Serial.print("TICK0: ");
        Serial.print((uint16_t)lastHeart);
        Serial.print(" ");
        Serial.println((uint16_t)currentHeart);
    }

    // Fade lastHeart
    fadeHeartByTick(lastHeart);
    
    // brighten currentHeart
    brightenHeartByTick(currentHeart);
}

void modeHeartColorRotate(uint8_t cycle){
    uint8_t heartPos = cycle;

    for(uint8_t colorPos = 0; colorPos < HEART_COUNT; colorPos++) {
        if (heartPos >= HEART_COUNT)
            heartPos = 0;
        setHeartColor(heartPos, rainbow[colorPos]);
        heartPos++;
    }
}

void modeHeartSolidShift(uint8_t cycle){
    uint8_t heart = cycle;

    for(; heart < HEART_COUNT; heart++) {
        setHeartColor(heart, rainbow[cycle]);
    }
}


// Helper Functions
// ----------------------------------------------------------------------------
void fadeLightRange(uint16_t from, uint16_t to, uint8_t fadeBy) {
    if (to > from)
        fadeLightBy(&leds[from], to - from, fadeBy);
        // fadeToBlackBy(&pLeds[from], to - from, fadeBy);
    FastLED.show();
}

void fadeHeartByTick(uint8_t heartNumber) {

    if(heartNumber > HEART_COUNT)
        return;

    digitalWrite(LED_DEBUG_PIN, HIGH);


    uint8_t ledHeartStart = LEDS_PER_HEART * heartNumber;
    uint8_t ledHeartEnd = ledHeartStart + LEDS_PER_HEART;

    uint8_t fadeAmount = (255/TIC_COUNT)*5;

    fadeLightRange(ledHeartStart, ledHeartEnd, fadeAmount);
}

void fadeAllByTick() {

    uint8_t fadeAmount = (255/TIC_COUNT)*5;
    fadeLightRange(0, LED_COUNT, fadeAmount);
}

void brightenLightRange(uint16_t from, uint16_t to, uint8_t brightenBy) {
    if(to > from) {
        for(uint16_t ind = from; ind < to; ind++)
        {
            CRGB color = leds[ind];
            leds[ind] += color.nscale8(brightenBy);
        }
    }
    FastLED.show();
}

void brightenHeartByTick(uint8_t heartNumber) {

    if(heartNumber > HEART_COUNT)
        return;

    digitalWrite(LED_DEBUG_PIN, HIGH);

    uint8_t from = LEDS_PER_HEART * heartNumber;
    uint8_t to = from + LEDS_PER_HEART;

    uint8_t brightenAmount = (255/TIC_COUNT)*5;

    // brightenLightRange(ledHeartStart, ledHeartEnd, brightenAmount);
    CRGB color = rainbow[heartNumber];

    for(uint16_t ind = from; ind < to; ind++)
    {
        // CRGB color = leds[ind];
        leds[ind] += color.nscale8(brightenAmount);
    }

    FastLED.show();

}


void setHeartColor(uint8_t heartNumber, CRGB color) {

    // check if invalid heart and kickout
    if(heartNumber > HEART_COUNT)
        return;

    digitalWrite(LED_DEBUG_PIN, HIGH);

    // Get start and end led positions for heart
    uint8_t ledHeartStart = LEDS_PER_HEART * heartNumber;
    uint8_t ledHeartEnd = ledHeartStart + LEDS_PER_HEART;

    //Set all pixels in that heart to 'color'
    for(uint8_t px = ledHeartStart; px < ledHeartEnd; px++) {
        leds[px] = color;
    }
    
    FastLED.show();
}

// Init & Setup Functions
// ----------------------------------------------------------------------------
void setHearts() {
        // Default to rainbow 
    setHeartColor(0, CRGB::Red);
    setHeartColor(1, CRGB::Orange);
    setHeartColor(2, CRGB::Yellow);
    setHeartColor(3, CRGB::Green);
    setHeartColor(4, CRGB::Blue);
    setHeartColor(5, CRGB::Purple); 
}

void setHeartsOff() {
    setHeartColor(0, CRGB::Black);
    setHeartColor(1, CRGB::Black);
    setHeartColor(2, CRGB::Black);
    setHeartColor(3, CRGB::Black);
    setHeartColor(4, CRGB::Black);
    setHeartColor(5, CRGB::Black);  
}

void initLedStrip() {
    // Let's go!
    FastLED.addLeds<NEOPIXEL, LED_PIN>(leds, LED_COUNT);  // GRB ordering is assumed
    FastLED.setBrightness(LED_BRIGHTNESS);

   setHearts();
}
