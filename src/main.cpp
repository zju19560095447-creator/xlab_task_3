#include <Arduino.h>

const int IN1 = 14;
const int IN2 = 27;
const int IN3 = 26;
const int IN4 = 25;

const int motorPins[] = {IN1, IN2, IN3, IN4};
const int STEPS_PER_REVOLUTION = 4096;  // 28BYJ-48 in half-step mode.
const int STEP_DELAY_MS = 2;
const int PAUSE_MS = 1000;

const byte halfStepSequence[8][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1},
};

void writeStep(int stepIndex) {
    for (int i = 0; i < 4; i++) {
        digitalWrite(motorPins[i], halfStepSequence[stepIndex][i]);
    }
}

void stopMotor() {
    for (int i = 0; i < 4; i++) {
        digitalWrite(motorPins[i], LOW);
    }
}

void rotateOneRevolution(bool clockwise) {
    for (int step = 0; step < STEPS_PER_REVOLUTION; step++) {
        int sequenceIndex = clockwise ? step % 8 : 7 - (step % 8);
        writeStep(sequenceIndex);
        delay(STEP_DELAY_MS);
    }

    stopMotor();
}

void setup() {
    Serial.begin(115200);

    for (int i = 0; i < 4; i++) {
        pinMode(motorPins[i], OUTPUT);
        digitalWrite(motorPins[i], LOW);
    }

    Serial.println("28BYJ-48 stepper motor demo started.");
}

void loop() {
    Serial.println("Clockwise one revolution");
    rotateOneRevolution(true);

    delay(PAUSE_MS);

    Serial.println("Counterclockwise one revolution");
    rotateOneRevolution(false);

    delay(PAUSE_MS);
}
