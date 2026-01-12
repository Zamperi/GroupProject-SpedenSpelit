#include "buttons.h"

extern int buttonNumber;                                // Painetun napin numeron
volatile int pcint2PinLow = 0;                          // Mistä pinnistä keskeytys on tullut
volatile unsigned long lastInterruptTime = 0;           // Aika viimeisimmästä keskeytyksestä
const unsigned long debounceDelay = 50;                 // Asetetaan Debounce-viiveeksi 50 millisekuntia
int previousPinStates[7];                               // Taulukko, johon tallennetaan kunkin pinnin edellinen tila

void initButtonsAndButtonInterrupts(void) {
// Funktio, jossa alustetaan pinnit 2-6 kytkinkäyttöön sekä aktivoidaan ja sallitaan keskeytykset.
  for (int i = 2; i < 7; i++) {
    pinMode(i, INPUT_PULLUP);
    previousPinStates[i] = HIGH;
  }
  PCICR = B00000100;
  PCMSK2 = B01111100;

  interrupts();
}

ISR(PCINT2_vect) {
/*  
  Keskeytyspalvelin, joka aktivoituu kun joku pinneistä 2-6 vaihtaa tilaa. 
  Mikäli debounce-viive on ylittynyt ja tilanvaihdos on tapahtunut HIGH --> LOW, 
  tallennetaan pinnin numero, jossa muutos on tapahtunut.
*/
  unsigned long currentTime = millis();
  if (currentTime - lastInterruptTime > debounceDelay) {
    for (int i = 2; i < 7; i++) {
      int currentPinState = digitalRead(i);
      if (previousPinStates[i] == HIGH && currentPinState == LOW) {
        pcint2PinLow = i;
        buttonNumber = pcint2PinLow - 2;
        lastInterruptTime = currentTime;
      }
      else if (previousPinStates[i] == LOW && currentPinState == HIGH) {
        lastInterruptTime = currentTime;
      }
      previousPinStates[i] = currentPinState; 
    }
  }
}
