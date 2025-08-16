#include <FastLED.h>
#include "ledTrophy.h"  // led functions
#include "trophy.h"     // physical trophy info

volatile uint8_t ledMode =  0;

uint8_t cycleCount = 0;     // A simple counter for each loop iteration, fine if it overflows




void setup() { 

    initLedStrip();
    

    pinMode(LED_DEBUG_PIN, OUTPUT);

    // Button interrupt
    // pinMode(INTR_PIN, INPUT_PULLUP);
    // attachInterrupt(digitalPinToInterrupt(INTR_PIN), btnIntrHandler, CHANGE);

    Serial.begin(9600);
}

void loop() { 
    
    int ticDelay = CYCLE_DUR/TIC_COUNT;  // tic delay is ms

    setHeartsOff();

    // for (uint8_t tick = 0; tick < TIC_COUNT; tick++)
    // {
        // uint8_t fade = 25*(tick+1);
        // Serial.println((int)fadeAmount);
        // fadeLightRange(6, 14, fadeAmount);

        modeHeartOneOn(cycleCount);
        // modeHeartOffWithFade(cycleCount, tick);
        // modeHeartOneOnWithFade(cycleCount, tick);
        // modeHeartOneOnWithFadeInOut(cycleCount, tick);
        // modeHeartSolidShift(cycleCount);
        // modeHeartFade(cycleCount, tick);


        delay(CYCLE_DUR);
    // }
    // setHearts();

    
    // switch(ledMode) {
    //     case 0:
    //         modeColorRotate(cycleCount);
    //         break;
            
    //     case 1:
    //         modeHeartDefault(cycleCount);
    //         break;

    //     default:
    //         modeHeartDefault(cycleCount);
    //         break;
    // }

    

    // // End of loop wait and increament
    // delay(500);
    if(++cycleCount >= HEART_COUNT)
        cycleCount = 0;
}




void btnIntrHandler() {
    ledMode++; // Move to next led mode
    delay(5);  // a delay is pretty much a lazy debounce right?
}
