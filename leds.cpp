#include "leds.h"

// Määritellään ledien käyttämät anologi pinnit A2-A5, tilaan OUTPUT.
void initializeLeds()
{
pinMode(A2, OUTPUT); // Asetetaan A2-pinni ulostulotilaan
pinMode(A3, OUTPUT); // Asetetaan A3-pinni ulostulotilaan
pinMode(A4, OUTPUT); // Asetetaan A4-pinni ulostulotilaan
pinMode(A5, OUTPUT); // Asetetaan A5-pinni ulostulotilaan
clearAllLeds();      // Aluksi sammutetaan kaikki ledit
}

// Sytytetään ilmoitettu ledi.
void setLed(byte ledNumber)
{
  clearAllLeds();             // Sammutetaan kaikki ledit ennen uuden sytyttämistä
  switch (ledNumber) {
    case 0:
      digitalWrite(A2, HIGH); // Sytytetään ledi A2
      break;
    case 1:
      digitalWrite(A3, HIGH); // Sytytetään ledi A3
      break;
    case 2:
      digitalWrite(A4, HIGH); // Sytytetään ledi A4
      break;
    case 3:
      digitalWrite(A5, HIGH); // Sytytetään ledi A5
      break;
  } 
}

// Sammuttaa kaikki ledit.
void clearAllLeds()
{
  digitalWrite(A2, LOW); // Sammutetaan ledi A2
  digitalWrite(A3, LOW); // Sammutetaan ledi A3
  digitalWrite(A4, LOW); // Sammutetaan ledi A4
  digitalWrite(A5, LOW); // Sammutetaan ledi A5
}

// Sytytetään kaikki ledit.
void setAllLeds()
{
  digitalWrite(A2, HIGH); // Sytytetään ledi A2
  digitalWrite(A3, HIGH); // Sytytetään ledi A3
  digitalWrite(A4, HIGH); // Sytytetään ledi A4
  digitalWrite(A5, HIGH); // Sytytetään ledi A5
}

// Välkyttää neljää lediä binäärin perusteella lukuvälillä 0-15.
void show1()
{
  for(int i=0;i<16;i++){                 // Kiertää luvut 0-15 läpi samalla tarjoten seuraaville vaiheille binääriluvun
    digitalWrite(A2, bitRead(i,0));  // Ledi A2 sytytetään binäärin mukaisesti
    digitalWrite(A3, bitRead(i,1));  // Ledi A3 sytytetään binäärin mukaisesti
    digitalWrite(A4, bitRead(i,2));  // Ledi A4 sytytetään binäärin mukaisesti
    digitalWrite(A5, bitRead(i,3));  // Ledi A5 sytytetään binäärin mukaisesti
    delay(20);                     // Lisätään 100ms viive kierrosten väliin
  }
  clearAllLeds();                    // Sammutetaan kaikki ledit
}

// Ledit syttyy sarjassa kiihtyvällä nopeudella annetun kierronmäärän.
void show2(int rounds)
{
  int viive = 500;                // Alkuviive (500ms)
  for(int i=0;i<rounds;i++){
    setLed(0);                    // Sytytetään ensimmäinen ledi (A2)
    delay(viive);                 // Odotetaan nykyinen viive
    setLed(1);                    // Sytytetään toinen ledi (A3)
    delay(viive);                 // Odotetaan nykyinen viive
    setLed(2);                    // Sytytetään kolmas ledi (A4)
    delay(viive);                 // Odotetaan nykyinen viive
    setLed(3);                    // Sytytetään neljäs ledi (A5)
    delay(viive);                // Odotetaan nykyinen viive
    viive = min(100,viive-20);    // Pienennetään viivettä, muttei alle 100ms
  }
  clearAllLeds();                 // Sammutetaan lopuksi kaikki ledit
}

void victoryLeds() // Muokataan tätä vielä.
{
  for(int i=0;i<5;i++){
    // Sytytetään ulommaiset ledit (A2 ja A5)
    digitalWrite(A2, HIGH);
    digitalWrite(A5, HIGH);
    delay(100); // Odotetaan 100ms
    clearAllLeds(); // Sammutetaan kaikki ledit
    delay(100); // Odotetaan 100ms

    // Sytytetään sisemmät ledit (A3 ja A4)
    digitalWrite(A3, HIGH);
    digitalWrite(A4, HIGH);
    delay(100); // Odotetaan 100ms
    clearAllLeds(); // Sammutetaan kaikki ledit
    delay(100); // Odotetaan 100ms
  }
}