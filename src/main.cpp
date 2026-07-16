#include <Arduino.h>
#include <AccelStepper.h>

void Home();

enum PinName_Input
{
  TOP_PIN,
  BOTTOM_PIN,
  STOP_PIN,
  RUN_PIN,
  NUM_PINS_I
};
const int PINS_I[NUM_PINS_I] = {4, 5, 2, 3};
enum PinName_Output
{
  STEP,
  DIR,
  EN,
  NUM_PINS_O
};
const int PINS_O[NUM_PINS_O] = {6, 7, 8};

AccelStepper stepper(AccelStepper::DRIVER, PINS_O[STEP], PINS_O[DIR]);
const long int STEPS_PER_REV = 400; // Change this to what is selected on Stepper Driver

const long int MM_PER_REV = 2;                              // mm
const int SPEED = 3 * STEPS_PER_REV / MM_PER_REV;           // mm/second
const int ACCEL = 6 * STEPS_PER_REV / MM_PER_REV;           // mm/second^2
const int HOME_OFFSET = 3 * STEPS_PER_REV / MM_PER_REV;     // mm
const long int TOP_POS = 122L * STEPS_PER_REV / MM_PER_REV; // mm
const int HOME = 0;                                         // mm

bool run = false;

void setup()
{
  Serial.begin(9600);

  stepper.setMaxSpeed(SPEED);
  stepper.setAcceleration(ACCEL);

  // loops for pin mode setting
  for (int i = 0; i < NUM_PINS_I; i++)
  {
    pinMode(PINS_I[i], INPUT_PULLUP);
  }
  for (int i = 0; i < NUM_PINS_O; i++)
  {
    pinMode(PINS_O[i], OUTPUT);
  }

  Home();
}

void loop()
{
  // Checking Run button state
  if (!digitalRead(PINS_I[RUN_PIN]))
  {
    run = true;
    Serial.println("Button triggeer");
  }

  bool pos = true;
  while (run)
  {
    if (pos) // logic to bounce between HOME and TOP_POS
    {
      stepper.moveTo(HOME);
      Serial.println(HOME);
      pos = !pos;
    }
    else
    {
      stepper.moveTo(TOP_POS);
      Serial.println(TOP_POS);
      pos = !pos;
    }
    while (stepper.isRunning()) // runs till it hits the assigned pos
    {
      if (!digitalRead(PINS_I[STOP_PIN])) // break from loop, this is set by the interupt
      {
        run = false;
        Home();
        break;
      }
      stepper.run();
    }
  }
}

void Home()
{
  // Home logic
  Serial.println("Homing....");
  if (digitalRead(PINS_I[BOTTOM_PIN])) // if switch isn't being touched
  {
    // run down till it is
    stepper.moveTo(-100000);
    while (stepper.isRunning())
    {
      if (!digitalRead(PINS_I[BOTTOM_PIN])) // switched is touched
      {
        Serial.println("Bottom limit reached");
        stepper.stop();
        break;
      }
      stepper.run();
    }
    stepper.setCurrentPosition(0);
    stepper.moveTo(HOME_OFFSET);
    while (stepper.isRunning())
    {
      stepper.run();
    }
    stepper.setCurrentPosition(0);
  }
  else // if switch is being touched
  {
    stepper.setCurrentPosition(0);
    stepper.moveTo(HOME_OFFSET);
    while (stepper.isRunning())
    {
      stepper.run();
    }
    stepper.setCurrentPosition(0);
  }
  Serial.println("Homing Complete");
}
