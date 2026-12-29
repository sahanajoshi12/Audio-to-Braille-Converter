#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define NUM_SERVOS 6

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define MIN_PULSE 150  // Pulse length for 0 degrees
#define MAX_PULSE 375  // Pulse length for 90 degrees

const int servoPins[NUM_SERVOS] = {0, 1, 2, 3, 4, 5}; // Servo pins for the six dots

#define IR_SENSOR_PIN 6 // Pin connected to the IR sensor
#define BUZZER_PIN 7    // Pin connected to the buzzer

// Servo initial positions
const uint8_t initialAngles[NUM_SERVOS] = {0, 0, 0, 0, 0, 0};

// Servo final positions
const uint8_t finalAngles[NUM_SERVOS] = {20, 0, 20, 20, 0, 20};

void setup() 
{
    pwm.begin();
    pwm.setPWMFreq(60); // Analog servos run at ~60 Hz updates
    Serial.begin(9600); // Initialize serial communication
    Serial1.begin(9600); // Initialize Bluetooth communication on Serial1
    pinMode(IR_SENSOR_PIN, INPUT); // Set IR sensor pin as input
    pinMode(BUZZER_PIN, OUTPUT); // Set buzzer pin as output
    Serial.println("Bluetooth Braille Display ready");
}

void loop() 
{
    if (Serial1.available()) 
    {
        String inputString = Serial1.readStringUntil('\n'); // Read the input string until newline character
        inputString.trim(); // Remove leading and trailing whitespaces

        if (inputString.length() > 0) // Check if the input string is not empty
        {
            Serial.print("Received message: ");
            Serial.println(inputString);

            displayBraille(inputString);
        }
    }

    checkIRSensor();
}

void checkIRSensor()
{
    // Check the IR sensor
    if (digitalRead(IR_SENSOR_PIN) == HIGH) 
    {
        // Object detected
        digitalWrite(BUZZER_PIN, HIGH); // Turn on the buzzer
        delay(100); // Buzzer on duration
        digitalWrite(BUZZER_PIN, LOW); // Turn off the buzzer
        delay(100); // Buzzer off duration
    }
}

int angletopulse(int ang) 
{
    return map(ang, 0, 90, MIN_PULSE, MAX_PULSE);
}

void displayBraille(String message) 
{
    int messageLength = message.length();

    for (int i = 0; i < messageLength; i++)
    {
        char letter = message.charAt(i);
        int braille[6];
        brailleMap(letter, braille);

        while (digitalRead(IR_SENSOR_PIN) != HIGH) 
        {
            delay(100); // Wait for the hand to be detected
        }

        // Turn on the buzzer when starting to display a character
        digitalWrite(BUZZER_PIN, HIGH);

        // Sweep motion for each servo
        for (int angle = 0; angle <= 90; angle += 1) 
        {
            for (int j = 0; j < NUM_SERVOS; j++) 
            {
                int targetAngle = braille[j] ? finalAngles[j] : initialAngles[j];
                int currentAngle = map(angle, 0, 90, initialAngles[j], targetAngle);
                pwm.setPWM(servoPins[j], 0, angletopulse(currentAngle));
            }
            delay(15); // Delay between each step in the sweep motion
        }

        // Delay before moving to the next character
        delay(2000);

        // Turn off the buzzer after displaying the character
        digitalWrite(BUZZER_PIN, LOW);

        // Reset all servo pins with sweeping motion
        for (int angle = 90; angle >= 0; angle -= 1) 
        {
            for (int j = 0; j < NUM_SERVOS; j++) 
            {
                int targetAngle = braille[j] ? finalAngles[j] : initialAngles[j];
                int currentAngle = map(angle, 0, 90, initialAngles[j], targetAngle);
                pwm.setPWM(servoPins[j], 0, angletopulse(currentAngle));
            }
            delay(15); // Delay between each step in the sweep motion
        }

        // Additional delay before resetting servos completely
        delay(500);
    }
}

void brailleMap(char letter, int braille[6]) 
{
    // Normalize the letter to uppercase
    letter = toupper(letter);
    // Braille encoding for A-Z
    switch (letter) 
    {
        case 'A': 
            braille[0] = 1; braille[1] = 0; braille[2] = 0; braille[3] = 0; braille[4] = 0; braille[5] = 0; 
            break;
        case 'B': 
            braille[0] = 1; braille[1] = 1; braille[2] = 0; braille[3] = 0; braille[4] = 0; braille[5] = 0; 
            break;
        case 'C': 
            braille[0] = 1; braille[1] = 0; braille[2] = 0; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'D': 
            braille[0] = 1; braille[1] = 0; braille[2] = 0; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'E': 
            braille[0] = 1; braille[1] = 0; braille[2] = 0; braille[3] = 0; braille[4] = 1; braille[5] = 0;
            break;
        case 'F': 
            braille[0] = 1; braille[1] = 1; braille[2] = 0; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'G': 
            braille[0] = 1; braille[1] = 1; braille[2] = 0; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'H': 
            braille[0] = 1; braille[1] = 1; braille[2] = 0; braille[3] = 0; braille[4] = 1; braille[5] = 0; 
            break;
        case 'I': 
            braille[0] = 0; braille[1] = 1; braille[2] = 0; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'J': 
            braille[0] = 0; braille[1] = 1; braille[2] = 0; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'K': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 0; braille[4] = 0; braille[5] = 0; 
            break;
        case 'L': 
            braille[0] = 1; braille[1] = 1; braille[2] = 1; braille[3] = 0; braille[4] = 0; braille[5] = 0;
            break;
        case 'M': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'N': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'O': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 0; braille[4] = 1; braille[5] = 0;
            break;
        case 'P': 
            braille[0] = 1; braille[1] = 1; braille[2] = 1; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'Q': 
            braille[0] = 1; braille[1] = 1; braille[2] = 1; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'R': 
            braille[0] = 1; braille[1] = 1; braille[2] = 1; braille[3] = 0; braille[4] = 1; braille[5] = 0; 
            break;
        case 'S': 
            braille[0] = 0; braille[1] = 1; braille[2] = 1; braille[3] = 1; braille[4] = 0; braille[5] = 0; 
            break;
        case 'T': 
            braille[0] = 0; braille[1] = 1; braille[2] = 1; braille[3] = 1; braille[4] = 1; braille[5] = 0; 
            break;
        case 'U': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 0; braille[4] = 0; braille[5] = 1; 
            break;
        case 'V': 
            braille[0] = 1; braille[1] = 1; braille[2] = 1; braille[3] = 0; braille[4] = 0; braille[5] = 1;
            break;
        case 'W': 
            braille[0] = 0; braille[1] = 1; braille[2] = 0; braille[3] = 1; braille[4] = 1; braille[5] = 1; 
            break;
        case 'X': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 1; braille[4] = 0; braille[5] = 1; 
            break;
        case 'Y': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 1; braille[4] = 1; braille[5] = 1; 
            break;
        case 'Z': 
            braille[0] = 1; braille[1] = 0; braille[2] = 1; braille[3] = 0; braille[4] = 1; braille[5] = 1; 
            break;
        default: 
            braille[0] = 0; braille[1] = 0; braille[2] = 0; braille[3] = 0; braille[4] = 0; braille[5] = 0;
            break;
    }
}
