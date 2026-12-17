// How many milliseconds the car should turn for
// (adjust for making turns last longer or shorter)
const int TURN_TIME_MS = 1000;

// How close to the wall before turning
// (adjust to start turning when closer or further away from a wall)
const int WALL_DETECTION_DISTANCE = 15;

// Control for one motor, has two pins for control and one for speed:
const int H_BRIDGE_IN1 = 2;
const int H_BRIDGE_IN2 = 3;
const int H_BRIDGE_ENA = 9; // Speed control pin

// Control for the other motor, has two pins for control and one for speed:
const int H_BRIDGE_IN3 = 4;
const int H_BRIDGE_IN4 = 5;
const int H_BRIDGE_ENB = 10; // Speed control pin

long randomNumber;

void setup()
{
	Serial.begin(9600); // Start the Serial Monitor at 9600 baud

	randomSeed(analogRead(0)); // Seed the random number generator

	// In the setup function, we need to tell the Arduino
	// which pins are used for input and output. We do this
	// using the 'pinMode()' function. The 'H_BRIDGE_IN1' and
	// 'H_BRIDGE_IN2' pins are used to control the motor, so
	// they are 'OUTPUT's. The same goes for 'H_BRIDGE_IN3' and
	// 'H_BRIDGE_IN4'.
	pinMode(H_BRIDGE_IN1, OUTPUT);
	pinMode(H_BRIDGE_IN2, OUTPUT);
	pinMode(H_BRIDGE_IN3, OUTPUT);
	pinMode(H_BRIDGE_IN4, OUTPUT);

	// The 'H_BRIDGE_ENA' and 'H_BRIDGE_ENB' pins are used to
	// control the speed of the motor, so they are 'OUTPUT's as well.
	pinMode(H_BRIDGE_ENA, OUTPUT);
	pinMode(H_BRIDGE_ENB, OUTPUT);
}

/**
* This function will set a motor to move forward.
*
* If you test this function with a motor and it is spinning
* backward, you can either:
* 1. Swap the 'H_BRIDGE_IN1' and 'H_BRIDGE_IN2' pins in the
* 'forward()' function, or
* 2. Swap the connections to the motor.
*
* ^ All this means is that the polarity of the motor is reversed
* and you need to adjust the connections accordingly.
*/
void forward(int in1, int in2)
{
	digitalWrite(in1, HIGH);
	digitalWrite(in2, LOW);
}

void carForward() {
	forward(H_BRIDGE_IN1, H_BRIDGE_IN2);
	forward(H_BRIDGE_IN3, H_BRIDGE_IN4);
}

/**
* This function will set a motor to move backward.
*
* Similarly to the 'forward()' function, if your motors
* are spinning forward the wrong direction - simply follow
* one of the options listed in the comment of the 'forward()'
* function.
*/
void backward(int in1, int in2)
{
	digitalWrite(in1, LOW);
	digitalWrite(in2, HIGH);
}

void carBackward() {
	backward(H_BRIDGE_IN1, H_BRIDGE_IN2);
	backward(H_BRIDGE_IN3, H_BRIDGE_IN4);
}

void stop(int in1, int in2)
{
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
}

void carStop() {
	stop(H_BRIDGE_IN1, H_BRIDGE_IN2);
	stop(H_BRIDGE_IN3, H_BRIDGE_IN4);
}

void left(int in1, int in2, int in3, int in4)
{
	forward(in1, in2);
	backward(in3, in4);
}

void carLeft() {
	left(H_BRIDGE_IN1, H_BRIDGE_IN2, H_BRIDGE_IN3, H_BRIDGE_IN4);
}

void right(int in1, int in2, int in3, int in4)
{
	backward(in1, in2);
	forward(in3, in4);
}

void carRight() {
	right(H_BRIDGE_IN1, H_BRIDGE_IN2, H_BRIDGE_IN3, H_BRIDGE_IN4);
}

void setSpeed(int speed, int en)
{
	analogWrite(en, speed);
}

long readUltrasonicDistance(int triggerPin, int echoPin)
{
	pinMode(triggerPin, OUTPUT); // Clear the trigger
	digitalWrite(triggerPin, LOW);
	delayMicroseconds(2);
	// Sets the trigger pin to HIGH state for 10 microseconds
	digitalWrite(triggerPin, HIGH);
	delayMicroseconds(10);
	digitalWrite(triggerPin, LOW);
	pinMode(echoPin, INPUT);
	// Reads the echo pin, and returns the sound wave travel time in microseconds
	return pulseIn(echoPin, HIGH);
}

/**
* We defined functions for moving the motors forward, backward,
* and stopping them to ease the readability of the code and
* make it easier to maintain. The functions are defined above
* the `loop()` function.
*/
void loop()
{
	setSpeed(127, H_BRIDGE_ENA);
	setSpeed(127, H_BRIDGE_ENB);

	if (0.01723 * readUltrasonicDistance(12, 6) < WALL_DETECTION_DISTANCE) {
		randomNumber = random(0, 10);
		if (randomNumber < 5) {
			carLeft();
			delay(TURN_TIME_MS);
		} else {
			carRight();
			delay(TURN_TIME_MS);
		}
	} else {
		carForward();
	}
	delay(10); // Delay a little bit to improve simulation performance

}
