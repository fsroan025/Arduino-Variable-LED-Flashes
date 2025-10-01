unsigned long currentMillis = 0;








// Green LED
int greenLED = 11;

unsigned long greenPreviousMillis = 0;
const unsigned long greenPeriod = 500;
unsigned long greenState = LOW;

void GreenBlink()
{
  if (greenState == LOW)
  {
    greenState = HIGH;
  }

  else
  {
    greenState = LOW;
  }
  digitalWrite(greenLED, greenState);
}









// Yellow LED
int yellowLED = 10;

unsigned long yellowPreviousMillis = 0;
unsigned long yellowFadeValue = 0;
const unsigned long yellowFadeRate = 1;
const unsigned long yellowUpdateRate = 5;

void YellowFade()
{
  if (yellowFadeValue < 255)
  {
    yellowFadeValue += yellowFadeRate;
  }

  else
  {
    yellowFadeValue = 0;
  }

  analogWrite(yellowLED, yellowFadeValue);
}










// Red LED
int redLED = 9;

unsigned long redPreviousMillis = 0;
unsigned long redFadeValue = 0;
const unsigned long redFadeRate = 1;
const unsigned long redUpdateRate = 5;

unsigned long redSwitchMillis = 0;
const unsigned long redSwitchRate = 500;
char redState = 0;

void RedStateManager()
{
  switch (redState)
    {
      // Fade In
      case 0:
      {
        RedFadeIn();

        if (redFadeValue >= 255)
        {
          redState = 2;
          redSwitchMillis = currentMillis;
        }
        break;
      }

      // Fade Out
      case 1:
      {
        RedFadeOut();

        if (redFadeValue <= 0)
        {
          redState = 2;
          redSwitchMillis = currentMillis;
        }

        break;
      }

      // Fade Switch
      case 2:
      {
        if ((currentMillis - redSwitchMillis) >= redSwitchRate)
        {
          if (redFadeValue >= 255)
          {
            redState = 1;
          }

          else if (redFadeValue <= 0)
          {
            redState = 0;
          }
        }
      }
    }
}

void RedFadeIn()
{
  redFadeValue += redFadeRate;
  
  analogWrite(redLED, redFadeValue);
}

void RedFadeOut()
{
  redFadeValue -= redFadeRate;
  
  analogWrite(redLED, redFadeValue);
}












void setup() {
  // put your setup code here, to run once:
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}













void loop() {
  // put your main code here, to run repeatedly:
  currentMillis = millis();
  
  // Green LED
  if((currentMillis - greenPreviousMillis) >= greenPeriod)
  {
    greenPreviousMillis = currentMillis;
    GreenBlink();
  }






  // Yellow LED
  if ((currentMillis - yellowPreviousMillis) >= yellowUpdateRate)
  {
    yellowPreviousMillis = currentMillis;
    YellowFade();
  }






  // Red LED
  if ((currentMillis - redPreviousMillis) >= redUpdateRate)
  {
    redPreviousMillis = currentMillis;
    RedStateManager();
  }
}


