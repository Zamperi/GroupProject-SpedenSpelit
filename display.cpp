#include "display.h"

// Määritellään näyttöjen käyttöön tarvittavat pinnit.
int SerialInput = 7;  // Sarjasisääntulo
int outEnable = 8;    // Näytön aktivointi
int latchClock = 9;   // Latch-kello
int shiftClock = 10;  // Siirtokello
int reset = 11;       // Resetointi

// Taulukko, joka sisältää bitit kaikille numeroille (0-9) 7-segmenttinäytölle
const uint8_t numbers[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

// Alustaa näytön käyttämät pinnit ja asettaa ne oikeaan tilaan
void initializeDisplay(void)
{
  pinMode(SerialInput, OUTPUT);    // Asetetaan SerialInput pinni ulostulotilaan
  pinMode(outEnable, OUTPUT);      // Asetetaan outEnable pinni ulostulotilaan
  pinMode(latchClock, OUTPUT);     // Asetetaan latchClock pinni ulostulotilaan
  pinMode(shiftClock, OUTPUT);     // Asetetaan shiftClock pinni ulostulotilaan
  pinMode(reset, OUTPUT);          // Asetetaan reset pinni ulostulotilaan
  digitalWrite(reset, HIGH);       // Varmistaa että näytönohjaus (shifter) piirit eivät ole reset tilassa
  digitalWrite(outEnable, LOW);   // Varmistaa että näytöt ovat käytössä 
}

// Siirtää sarjaportilla annetun numeron näytönohjauspiirille
void writeByte(uint8_t number, bool last)
{
  shiftOut(SerialInput, shiftClock, MSBFIRST, number); // Siirretään bitti kerrallaan data näytönohjauspiireille
  if (last)                          // Tarkistaa onko annettu numero viimeinen
  {
    digitalWrite(latchClock, HIGH);  // Liipaistaan latchClock datan kuittaamikseksi näytönohjauspiirille
    digitalWrite(latchClock, LOW);   // Palautetaan latchClock valmiiksi odottamaan seuraavaa syöttöä
  }
}

// Siirtää kymmenykset ja ykköset writeByte-funktiolle oikeassa järjestyksessä sekä toimittaa viimeisen numeron ilmoituksen
void writeHighAndLowNumber(uint8_t tens, uint8_t ones)
{
  writeByte(numbers[tens], false); // Lähetetään kymmenykset, ei viimeinen numero
  writeByte(numbers[ones], true);  // Lähetetään ykköset, viimeinen numero
}

// Prosessoi funktiolle annetun luvun kymmenyksiin ja ykkösiin sekä toimittaa ne writeHighAndLowNumber-funktiolle
void showResult(byte result)
{
  uint8_t tens = result / 10;        // Laskee kymmenykset
  uint8_t ones = result % 10;        // Laskee ykköset
  writeHighAndLowNumber(tens, ones); // Lähettää erotellut luvut seuraavalle funktiolle
}
