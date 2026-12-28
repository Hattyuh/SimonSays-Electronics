// C++ code

//Used libraries
using namespace std;

//Function prototypes so my code is more organized
void beep(int pin, int wait);
void correctSignal();
void incorrectSignal();
void signal();
int buttonPress(int button, int led);
void start();

//Naming and declaring pins...
//Basically pinning pins (pun intended) to  
int redLED = 4;
int blueLED = 3;
int greenLED = 2;

int redBUTTON = 7;
int blueBUTTON = 6;
int greenBUTTON = 5;

//Declaring needed variables
int gameState = 1;
bool inputsEnabled = true;
bool textToggle = true;
int currentRound = 1;
int pressedButton = 0;
const int maxRounds = 100;
int machinePattern[maxRounds];
int playerPattern[maxRounds];

// Set up panel
void setup()
{
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  
  pinMode(redBUTTON, INPUT);
  pinMode(blueBUTTON, INPUT);
  pinMode(greenBUTTON, INPUT);
  
  //Opening up communication chanel
  Serial.begin(9600);
  randomSeed(analogRead(0));
  Serial.println("Setup Finished...");
  delay(1000);
  
}

void loop()
{
  //TODO
  // 1 RESET ARRAYS: When I get back to the idle state the arrays have to be cleared. 
  // 2 REWORK HOW MACHINE PATTERNS GETS STORED (THE SIMON WAY)
  // 3 REFINE FLOW BETWEEN GAME STATES (feels off for now, gotta check)
  // 4 CLEAN DEBUGGING OUTPUTS (too much output make everything seem like all over the place)
  
  //IDLE STATE CODE
  if (gameState == 1)
  {
    
    if (textToggle)
    {
    	Serial.println("IDLE STATE");
      	int currentRound = 1;
      	textToggle = false;
      
      	//TODO 1
      
      	for (int i = 0; i < 3; i++)
        {
          signal();
        } 
    }
    
    pressedButton = getInput();
    
    if (pressedButton == redBUTTON || pressedButton == blueBUTTON || pressedButton == greenBUTTON)
    {
    	signal();
      	Serial.print("Chosen button ");	
        Serial.println(pressedButton);
      	pressedButton = 0;
      	inputsEnabled = false;
      	gameState = 2;
    }    
  }
  
  //SHOW STATE CODE
  if (gameState == 2)
  {
    
    if (textToggle)
    {
    	Serial.println("SHOW STATE");
      	textToggle = false;	
      	Serial.print("Round ");	
        Serial.print(currentRound);
        Serial.println(" starting...");
    }
    delay(1000);
    
    for (int i = 0; i < currentRound; i++)
    {
      	//TODO 2
      	int randomColor = random(2, 5);
      	machinePattern[i] = randomColor;
      	beep(randomColor, 500);
      
      	Serial.print("Chosen color ");	
        Serial.println(machinePattern[i]);
    }
    textToggle = true;
    gameState++;
  }
  
  //INPUT STATE CODE
  if (gameState == 3)
  {
    
    if (textToggle)
    {
    	Serial.println("INPUT STATE");
      	textToggle = false;
      	inputsEnabled = true;
    }
    int j = 0;
    while (j < currentRound)
    {
    	pressedButton = getInput();
      	if (pressedButton == redBUTTON || pressedButton == blueBUTTON || pressedButton == greenBUTTON)
        {
        	beep(pressedButton - 3, 500);
          	playerPattern[j] = pressedButton - 3;
          
          	if (playerPattern[j] != machinePattern[j])
            {
            	incorrectSignal();
                textToggle = true;
                inputsEnabled = true;
                currentRound = 0;
                gameState = 0;
              	j = currentRound;
            }
          	
          	pressedButton = 0;
          	
          	if (gameState == 3)
            {
            	j++;
            }        	
        } 		
    }
    
    textToggle = true;
    inputsEnabled = false;
    gameState++;  
  }
  
  //RESULT STATE CODE
  if (gameState == 4)
  {
    if (textToggle)
    {
    	Serial.println("RESULT STATE");
      	textToggle = false;
    }
    
    Serial.println("Machine pattern");
    for (int i = 0; i < currentRound; i++)
    {
    	Serial.println(machinePattern[i]);
    }
    
    Serial.println("Player pattern");
    for (int i = 0; i < currentRound; i++)
    {
    	Serial.println(playerPattern[i]);
    }
    
    for (int i = 0; i < currentRound; i++)
    {
    	if (playerPattern[i] != machinePattern[i])
        {
          	incorrectSignal();
        	textToggle = true;
          	inputsEnabled = true;
          	currentRound = 0;
    		gameState = 0;
        }
    }
    
    correctSignal();
    textToggle = true;
    inputsEnabled = true;
    currentRound++;
    gameState = 2;
  }
}

void beep(int pin, int wait)
{
	digitalWrite(pin, HIGH);
  	delay(wait); // Wait for 500 millisecond(s)
    digitalWrite(pin, LOW);
  	delay(wait); // Wait for 500 millisecond(s)
}

void correctSignal()
{
  for (int i = 0; i < 3; i++)
  {
  	beep(greenLED, 250);
  }
}

void incorrectSignal()
{
  for (int i = 0; i < 3; i++)
  {
  	beep(redLED, 250);
  }
}

void signal()
{
  	digitalWrite(redLED, HIGH);
  	digitalWrite(blueLED, HIGH);
  	digitalWrite(greenLED, HIGH);
  	delay(500); // Wait for 250 millisecond(s)
    digitalWrite(redLED, LOW);
  	digitalWrite(blueLED, LOW);
  	digitalWrite(greenLED, LOW);
  	delay(250); // Wait for 250 millisecond(s)
}

int getInput()
{
  	int redButtonState = digitalRead(redBUTTON);
  	int blueButtonState = digitalRead(blueBUTTON);
  	int greenButtonState = digitalRead(greenBUTTON);
  
  	if (redButtonState == HIGH) 
    {
      Serial.println("Red button is pressed");
      return redBUTTON;
    }
  	if (blueButtonState == HIGH) 
    {
      Serial.println("Blue button is pressed");
      return blueBUTTON;
    }
  	if (greenButtonState == HIGH) 
    {
      Serial.println("Green button is pressed");
      return greenBUTTON;
    }
}

int recordPress(int button, int led)
{
	int buttonState = digitalRead(button);
  	bool isPressed = false;
  
  	if (buttonState == HIGH) 
    {
      digitalWrite(led, HIGH);
      beep(led, 500);
      Serial.println("Button is pressed");
       
    }
    else 
    {
      digitalWrite(led, LOW);
      delay(250); // Wait for 1000 millisecond(s)
      inputsEnabled = false;
    }
  	
}


