/* Trophy.h
mostly #defines regarding the physical layout and configration of the trophy
*/
#ifndef TROPHY_H_
#define TROPHY_H_


// Heart Information
#define HEART_COUNT         6
#define LEDS_PER_HEART      28

// Display Information
#define TIC_COUNT           10 // Tics per seconds
#define CYCLE_DUR           10 // duration of each heart's effect in ms


// LED Strip Information
#define LED_COUNT           HEART_COUNT * LEDS_PER_HEART
#define LED_PIN             6
#define LED_BRIGHTNESS      200 //half, full? IDK


// Button
#define INTR_PIN            2// Is there an interrupt on this pin?


// Other
#define STOP_HAMMERTIME     500 //ms
#define LED_DEBUG_PIN       8

#endif //TROPHY_H_