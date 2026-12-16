const int H_BRIDGE_IN1 = 2;
const int H_BRIDGE_IN2 = 3;
const int H_BRIDGE_IN3 = 4;
const int H_BRIDGE_IN4 = 5;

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

void setup()
{
	pinMode(H_BRIDGE_IN1, OUTPUT);
	pinMode(H_BRIDGE_IN2, OUTPUT);
	pinMode(H_BRIDGE_IN3, OUTPUT);
	pinMode(H_BRIDGE_IN4, OUTPUT);
}

void loop()
{
	if (0.01723 * readUltrasonicDistance(12, 6) < 15) {
		digitalWrite(H_BRIDGE_IN1, LOW);
		digitalWrite(H_BRIDGE_IN2, LOW);
		digitalWrite(H_BRIDGE_IN3, LOW);
		digitalWrite(H_BRIDGE_IN4, LOW);
	} else {
		digitalWrite(H_BRIDGE_IN1, HIGH);
		digitalWrite(H_BRIDGE_IN2, HIGH);
		digitalWrite(H_BRIDGE_IN3, HIGH);
		digitalWrite(H_BRIDGE_IN4, HIGH);
	}
	delay(10); // Delay a little bit to improve simulation performance
}
