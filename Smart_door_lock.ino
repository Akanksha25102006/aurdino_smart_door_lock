#include <Servo.h>         // For the Servo
#include <LiquidCrystal.h> // For the LCD
#include <Keypad.h>        // For the Keypad

// --- Define the Secret PIN ---
const char SECRET_PIN[5] = "1234"; // 4-digit PIN (change this to your own)
char userInput[5];                 // To store the user's input
int inputCounter = 0;              // To count how many keys are pressed

// --- Servo Setup ---
Servo myServo;             // Create a servo object
const int servoPin = 10;   // Servo signal pin (must be a PWM pin ~)
const int lockedPos = 0;   // Servo position when locked (degrees)
const int unlockedPos = 90; // Servo position when unlocked (degrees)

// --- LCD Setup ---
// Initialize the library with the pin numbers:
// LiquidCrystal lcd(RS, E, DB4, DB5, DB6, DB7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// --- Keypad Setup ---
const byte ROWS = 4; // Four rows
const byte COLS = 4; // Four columns

// Define the character map for the keypad
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Define the Arduino pins used for the rows
byte rowPins[ROWS] = {9, 8, 7, 6}; // R1, R2, R3, R4

// Define the Arduino pins used for the columns
byte colPins[COLS] = {A0, A1, A2, A3}; // C1, C2, C3, C4

// Initialize an instance of the Keypad class
Keypad customKeypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


// --- MAIN PROGRAM ---

void setup() {
  // Initialize the servo
  myServo.attach(servoPin); // Attach the servo
  myServo.write(lockedPos); // Start in the locked position
  
  // Initialize the LCD
  lcd.begin(16, 2);
  displayPrompt(); // Show the "Enter PIN" message
}

void loop() {
  // Get the key that is currently being pressed
  char key = customKeypad.getKey();

  // Check if a key was pressed
  if (key) {
    // If the clear key (*) is pressed, reset the input
    if (key == '*') {
      resetInput();
    }
    // If any other key is pressed (and we haven't entered 4 digits yet)
    else if (inputCounter < 4) {
      userInput[inputCounter] = key; // Store the key
      lcd.print("*");                // Print a '*' to the LCD for security
      inputCounter++;                // Move to the next position
    }

    // When 4 digits are entered, check the PIN
    if (inputCounter == 4) {
      checkPIN();
    }
  }
}

// --- HELPER FUNCTIONS ---

/**
 * @brief Displays the initial "Enter PIN:" prompt on the LCD.
 */
void displayPrompt() {
  lcd.clear();
  lcd.print("Enter PIN:");
  lcd.setCursor(0, 1); // Move to the second line
}

/**
 * @brief Resets the user input and clears the display.
 */
void resetInput() {
  inputCounter = 0;
  // Clear the userInput array
  for (int i = 0; i < 4; i++) {
    userInput[i] = 0;
  }
  displayPrompt(); // Show the "Enter PIN" prompt again
}

/**
 * @brief Checks the entered PIN against the secret PIN.
 */
void checkPIN() {
  // Compare the input with the secret PIN
  // strncmp returns 0 if they are equal
  if (strncmp(userInput, SECRET_PIN, 4) == 0) {
    // PIN Correct
    lcd.clear();
    lcd.print("PIN Correct!");
    lcd.setCursor(0, 1);
    lcd.print("Unlocked!");
    myServo.write(unlockedPos); // Move servo to unlock position
    delay(3000);                // Wait 3 seconds
    myServo.write(lockedPos);   // Re-lock the servo
  } else {
    // PIN Incorrect
    lcd.clear();
    lcd.print("Wrong PIN!");
    lcd.setCursor(0, 1);
    lcd.print("Try Again.");
    delay(2000); // Wait 2 seconds
  }
  
  // Reset for the next try, regardless of success
  resetInput();
}
