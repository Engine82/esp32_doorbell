#define BUTTON_PIN 21     //  GIOP21 pin connected to button
#define DEBOUNCE_TIME 25  // the debounce time in milliseconds

int lastSteadyState = LOW;
int lastFlickerableState = LOW;
int currentState;
int count = 0;

unsigned long lastDebounceTime = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(4, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  // Read state of the button
  currentState = digitalRead(BUTTON_PIN);

  // check to see if you just pressed the button
  // (i.e. the input went from LOW to HIGH), and you've waited long enough
  // since the last press to ignore any noise:

  // If the switch/button changed, due to noise or pressing:
  if (currentState != lastFlickerableState) {
    // reset the debouncing timer
    lastDebounceTime = millis();
    // save the the last flickerable state
    lastFlickerableState = currentState;
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_TIME) {
    // whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:

    // if the button state has changed:
    if(lastSteadyState == HIGH && currentState == LOW) {
      count++;
      digitalWrite(4, HIGH);
      Serial.print("The button is pressed  -  Count:");
      Serial.println(count);
    } else if (lastSteadyState == LOW && currentState == HIGH) {
      digitalWrite(4, LOW);
      Serial.println("The button is released");
    }

    // save the the last steady state
    lastSteadyState = currentState;
  }
}

