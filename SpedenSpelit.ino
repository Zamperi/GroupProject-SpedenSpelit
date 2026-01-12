#include "display.h"
#include "buttons.h"
#include "leds.h"
#include "SpedenSpelit.h"

unsigned long previousMillis = 0;
volatile int buttonNumber = -1;            // Nappien keskeytyksiä varten
volatile bool newTimerInterrupt;      // Ajastimen keskeytyksiä varten
bool gameStarted;        
volatile int countdown;
int countdownStart;
int currentIndex;
int maxRandom;
int minRandom;
int minGameSpeed;
int randomNumber;
int randomNumbers[100];
int userNumbers[100];

void setup()
{
  initButtonsAndButtonInterrupts();
  initializeTimer();
  initializeDisplay();
  initializeLeds();
}

void loop()
{
  if (buttonNumber >= 0)
  {
    // Aloita peli, jos peli ei ole käynnissä ja käyttäjä painaa nappia 4
    if (buttonNumber == 4 && !gameStarted) {
      startTheGame();
      buttonNumber = -1;
    }
    // Tarkista peli, jos peli on käynnissä ja käyttäjä painaa nappia 1-4
    else if (buttonNumber >= 0 && buttonNumber < 4 && gameStarted)
    {
      checkGame(buttonNumber);
      buttonNumber = -1;
    }
  }

  if (gameStarted && countdown <= 0) {
    stopTheGame();
  }

  if (newTimerInterrupt && gameStarted)
  {
      countdown--;

      if (countdown <= 0) {
        stopTheGame();
      }
    newTimerInterrupt = false; 
  }
}

void initializeTimer(void)
{
  noInterrupts();

  TCCR1A = 0;               // Nollaa Timer1:n kontrollirekisteri A
  TCCR1B = 0;               // Nollaa Timer1:n kontrollirekisteri B
  TCNT1  = 0;               //Nollaa Timer1

  //Aseta Timer 1 nopeuteen 1/10 Hz, jos kellotaajuus on 16 MHz
  OCR1A = 1562;            
  TCCR1B |= (1 << WGM12);   // CTC mode(Clear Timer on Compare Match)
  TCCR1B |= (1 << CS12) | (1 << CS10);    // Aseta jakajaksi 1024

  interrupts();
}

ISR(TIMER1_COMPA_vect)
{
    newTimerInterrupt = true;
}

  //Nollaa Timer1 ja alusta muuttujat
void initializeGame()
{
  TCNT1  = 0;
  currentIndex = 0;
  countdownStart = 10;
  countdown = 10;
  gameStarted = true;
  newTimerInterrupt = false;
  buttonNumber = -1;
  minGameSpeed = 1;
  randomNumber = -1;
  maxRandom = 4; // Lisätty testausta ja kehitystyötä varten
  minRandom = 0; // Lisätty testausta ja kehitystyötä varten
  for (int i = 0; i < 100; i++)
  {
    randomNumbers[i] = -1;
    userNumbers[i] = -1;
  }
}

void startTheGame()
{
  initializeGame();
  
  TIMSK1 |= (1 << OCIE1A); 

  setAllLeds();

  unsigned long ledsOnMillis = millis();
  while (millis() - ledsOnMillis < 2000) {
  }
  // Sammutetaan kaikki ledit kahden sekunnin jälkeen
  clearAllLeds();
  showResult(0);

  previousMillis = millis(); 
  generateRandomNumber(currentIndex);
}


void checkGame(byte lastButtonPress)
{
    storeUserInput(lastButtonPress);
    if (verifyInput()) {
        updateGameState();
        advanceToNextRound();
    } else {
        stopTheGame();
    }
}

//Generoi satunnainen luku ja sytytä vastaava ledi päälle
void generateRandomNumber(byte step)
{
  randomNumber = random(minRandom, maxRandom); 
  randomNumbers[step] = randomNumber;
  clearAllLeds();
  unsigned long ledsOnMillis = millis();  // Tallennetaan nykyinen aika
  while (millis() - ledsOnMillis < 75) {
  }

  setLed(randomNumber);
}

//Alla olevat funktiot lisätty modulaarisuuden vuoksi

void storeUserInput(byte lastButtonPress) {
    userNumbers[currentIndex] = lastButtonPress;
}

bool verifyInput() {
    return userNumbers[currentIndex] == randomNumbers[currentIndex];
}

void updateGameState() {
  if (currentIndex < 99) 
  {
    showResult(currentIndex + 1);
    
    if (currentIndex % 10 == 0 && currentIndex > 0) {
        countdownStart = max(countdownStart * 9 / 10, minGameSpeed);
    }
    countdown = countdownStart;
  } else {
      victoryLeds();
      stopTheGame();
    }
}

void advanceToNextRound() {
    currentIndex++;
    generateRandomNumber(currentIndex);
}

void stopTheGame()
{
  clearAllLeds();
  
  unsigned long previousMillis = 0;
  const long interval = 120;
  int i = 0;

  while (i < 10) {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      
      show1();
      i++;
    }
    
  }
  gameStarted = false;
  TIMSK1 &= ~(1 << OCIE1A); // Estä Timer1 keskeytykset
}