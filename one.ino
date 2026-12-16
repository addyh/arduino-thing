// Control for one motor, has two pins for control and one for speed:
const int H_BRIDGE_IN1 = 2;
const int H_BRIDGE_IN2 = 3;
const int H_BRIDGE_ENA = 9; // Speed control pin

// Control for the other motor, has two pins for control and one for speed:
const int H_BRIDGE_IN3 = 4;
const int H_BRIDGE_IN4 = 5;
const int H_BRIDGE_ENB = 10; // Speed control pin

void setup()
{
	Serial.begin(9600); // Start the Serial Monitor at 9600 baud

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

void stop(int in1, int in2)
{
	digitalWrite(in1, LOW);
	digitalWrite(in2, LOW);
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
* In this `loop()` function, the motors are engaged to follow
* the same repeating pattern (with a 2s delay in between):
*
* 1. Move the first motor forward at full speed while the second motor is stopped
* 2. Stop the first motor and move the second motor forward at full speed
* 3. Stop all the motors
* 4. Make both the motors spin half speed in the opposite direction (backward)
* 5. Stop all the motors
*
* We defined functions for moving the motors forward, backward,
* and stopping them to ease the readability of the code and
* make it easier to maintain. The functions are defined above
* the `loop()` function.
*/
void loop()
{
	setSpeed(127, H_BRIDGE_ENA);
	setSpeed(127, H_BRIDGE_ENB);

	if (0.01723 * readUltrasonicDistance(12, 6) < 15) {
		stop(H_BRIDGE_IN1, H_BRIDGE_IN2);
		stop(H_BRIDGE_IN3, H_BRIDGE_IN4);
	} else {
		forward(H_BRIDGE_IN1, H_BRIDGE_IN2);
		forward(H_BRIDGE_IN3, H_BRIDGE_IN4);
	}
	delay(10); // Delay a little bit to improve simulation performance

}
