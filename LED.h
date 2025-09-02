extern unsigned long currentMillis; // Declaration, not definition

class LED{
  public:
  int ledPin, ledState;

  public: LED(int pin){
    ledPin = pin;
    ledState = HIGH;
    pinMode(ledPin, OUTPUT);
    setTo(HIGH);
  }

  void setTo(int state){
    ledState = state;
    digitalWrite(ledPin, ledState);  // Update the actual LED
  }

};

// Define RGB led
class Flasher: public LED
{
	// Class Member Variables
	// These are initialized at startup
	unsigned long OnTime;     // milliseconds of on-time
  unsigned long OffTime;    // milliseconds of off-time
	// These maintain the current state
	unsigned long previousMillis;  	// will store last time LED was updated

  public:
  // Constructor - creates a Flasher 
  // and initializes the member variables and state  
  Flasher(int pin, unsigned long on, unsigned long off) : LED(pin) 
  {
    OnTime = on;
    OffTime = off;
	  previousMillis = 0;
  }
  /*Flasher(int pinRed, int pinGreen, int pinBlue, unsigned long on)
  {
    this->pinRed = pinRed;
    this->pinGreen = pinGreen;
    this->pinBlue = pinBlue;
    pinMode(this->pinRed, OUTPUT);     
    pinMode(this->pinGreen, OUTPUT);     
    pinMode(this->pinBlue, OUTPUT);     
      
    OnTime = on;
    
    ledState = HIGH; 
	  previousMillis = 0;
  }*/
  //Update led states
  void Update()
  {
    // check to see if it's time to change the state of the LED 
    if((ledState == LOW) && (currentMillis - previousMillis >= OnTime))
    {
    	ledState = HIGH;  // Turn it off
      previousMillis = currentMillis;  // Remember the time
      digitalWrite(ledPin, ledState);  // Update the actual LED
    }
    else if ((ledState == HIGH) && (currentMillis - previousMillis >= OffTime))
    {
      ledState = LOW;  // turn it on
      previousMillis = currentMillis;   // Remember the time
      digitalWrite(ledPin, ledState);	  // Update the actual LED
    }
  }
};
