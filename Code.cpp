#include <Adafruit_NeoPixel.h>

#define NEOP 9     // Neopixel data pin
#define REDB 11    // Red button
#define BLUEB 5    // Blue button
#define YELLOWB 6  // Yellow button
#define GREENB 10  // Green button
#define BUZZER 8   // Passive buzzer pin
#define NUM_PIXELS 12

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_PIXELS, NEOP, NEO_GRB + NEO_KHZ800);

int turn = 1;
int click = 0;
bool over = false;
int digitalred = 0;
int digitalblue = 0;
int digitalyellow = 0;
int digitalgreen = 0;
int simon[100] = {0};

void setup() 
{
  int playagain = 0;
  randomSeed(analogRead(0));

  while(playagain == 0)
  {
    Serial.begin(115200);
    playagain = 1;
    turn = 1;
    click = 0;
    over = false;

    for(int i = 0 ; i < 100; i++)
    {
      simon[i] = random(1, 5);
    }

    pinMode(REDB, INPUT_PULLUP);
    pinMode(BLUEB, INPUT_PULLUP);
    pinMode(YELLOWB, INPUT_PULLUP);
    pinMode(GREENB, INPUT_PULLUP);
    pinMode(BUZZER, OUTPUT);   // Buzzer pin initialized

    strip.begin();
    strip.setBrightness(100);

    tone(BUZZER, 440); delay(200); // A4
    tone(BUZZER, 494); delay(200); // B4
    tone(BUZZER, 523); delay(200); // C5
    noTone(BUZZER);

    for(int t = 0; t < 100 && !over; t++)//start the game
    {
      for(int i = 1; i < turn; i++) // Show pattern
      {
        if(simon[i] == 1) red();
        else if(simon[i] == 2) blue();
        else if(simon[i] == 3) yellow();
        else green();
      }

      for(int i = 1; i < turn; i++) // Player input
      {
        click = 0;
        while(click == 0)
        {
          digitalred = digitalRead(REDB);
          digitalblue = digitalRead(BLUEB);
          digitalyellow = digitalRead(YELLOWB);
          digitalgreen = digitalRead(GREENB);

          if(digitalred == 0)
          { 
            click = 1; red(); 
          }
          else if(digitalblue == 0)
          { 
            click = 2; blue(); 
          }
          else if(digitalyellow == 0)
          { 
            click = 3; yellow(); 
          }
          else if(digitalgreen == 0)
          { 
            click = 4; green(); 
          }
        }

        if(click != simon[i])
        {
          over = true;
          end();
          i = turn;
        }
        delay(200);
      }

      turn++;

      if(!over) 
      {
        good();
      }
    }

    playagain = 1;
    while(playagain == 1)
    {
      digitalred = digitalRead(REDB);
      digitalblue = digitalRead(BLUEB);
      digitalyellow = digitalRead(YELLOWB);
      digitalgreen = digitalRead(GREENB);

      if(digitalred == 0 || digitalblue == 0 || digitalyellow == 0 || digitalgreen == 0)
      {
        playagain = 0;
        strip.clear(); 
        strip.show();
        delay(1000);
      }
    }
  }
}

void loop() 
{

}

void red()
{
  tone(BUZZER, 261); // C4
  strip.setPixelColor(0, strip.Color(255, 0, 0));
  strip.setPixelColor(1, strip.Color(255, 0, 0));
  strip.setPixelColor(2, strip.Color(255, 0, 0));
  strip.show();
  delay(700);
  noTone(BUZZER); // Turn off buzzer after sound
  strip.clear(); 
  strip.show();
  delay(100);
}

void blue()
{
  tone(BUZZER, 329); // E4
  strip.setPixelColor(3, strip.Color(0, 0, 255));
  strip.setPixelColor(4, strip.Color(0, 0, 255));
  strip.setPixelColor(5, strip.Color(0, 0, 255));
  strip.show();
  delay(700);
  noTone(BUZZER); // Turn off buzzer after sound
  strip.clear(); 
  strip.show();
  delay(100);
}

void yellow()
{
  tone(BUZZER, 392); // G4
  strip.setPixelColor(6, strip.Color(255, 255, 0));
  strip.setPixelColor(7, strip.Color(255, 255, 0));
  strip.setPixelColor(8, strip.Color(255, 255, 0));
  strip.show();
  delay(700);
  noTone(BUZZER); // Turn off buzzer after sound
  strip.clear(); 
  strip.show();
  delay(100);
}

void green()
{
  tone(BUZZER, 523); // C5
  strip.setPixelColor(9, strip.Color(0, 255, 0));
  strip.setPixelColor(10, strip.Color(0, 255, 0));
  strip.setPixelColor(11, strip.Color(0, 255, 0));
  strip.show();
  delay(700);
  noTone(BUZZER); // Turn off buzzer after sound
  strip.clear(); 
  strip.show();
  delay(100);
}

void good()
{
  tone(BUZZER, 880); // A5
  for(int i = 0; i < 12; i++)
  {
    strip.setPixelColor(i, strip.Color(255, 255, 255));
  }
  strip.show();
  delay(300);
  noTone(BUZZER); // Turn off buzzer after sound
  strip.clear(); 
  strip.show();
  delay(100);
}

void end()
{
  tone(BUZZER, 523); delay(200); // C5
  tone(BUZZER, 392); delay(200); // G4
  tone(BUZZER, 261); delay(400); // C4
  noTone(BUZZER); // Turn off buzzer after sound

  for(int i = 0; i < 12; i++)
  {
    strip.setPixelColor(i, strip.Color(255, 0, 0));
  }
  strip.show();
}

