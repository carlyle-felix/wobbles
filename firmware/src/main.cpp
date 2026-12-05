#include <Arduino.h>
#include <Servo.h>

// button pins
#define BUTTON 9

// prototypes
void rotate(int svo, int *cur, int deg);
void homeAll(void);
void write(int svo, int target);
void testSequence(void);

// servos 
Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo wristServo;
Servo gripperServo;

typedef struct {
    int pin;
    int homePos;
    int minPos;
    int maxPos;
    int curPos;
} Joint;

Joint base = {6, 90, 0, 180, 90};
Joint shoulder = {5, 0, 0, 180, 0};
Joint elbow = {4, 90, 0, 180, 90};
Joint wrist = {3, 0, 0, 180, 0};
Joint gripper = {2, 60, 0, 45, 60};

void setup()
{
    // base setup
    baseServo.attach(base.pin);
    baseServo.write(base.homePos);
    delay(200);

    // shoulder setup
    shoulderServo.attach(shoulder.pin);
    shoulderServo.write(shoulder.homePos);
    delay(200);

    // elbow setup
    elbowServo.attach(elbow.pin);
    elbowServo.write(elbow.homePos);
    delay(200);

    // wrist setup
    wristServo.attach(wrist.pin);
    wristServo.write(wrist.homePos);
    delay(200);

    // gripper setup
    gripperServo.attach(gripper.pin);
    gripperServo.write(gripper.homePos);
    delay(200);

    // button
    pinMode(BUTTON, INPUT);
}

void loop()
{
    if (digitalRead(BUTTON)) {
        testSequence();
    }
}

void write(int svo, int target)
{
    switch (svo) {
    case 2: gripperServo.write(target);     break;
    case 3: wristServo.write(target);       break;
    case 4: elbowServo.write(target);       break;
    case 5: shoulderServo.write(target);    break;
    case 6: baseServo.write(target);        break;
    }
}

void rotate(int svo, int *cur, int deg)
{
    if (*cur < deg) {
        while (*cur < deg) {
            ++(*cur);
            write(svo, *cur);
            delay(20);
        }
    }
    else {
        while (*cur > deg) {
            --(*cur);
            write(svo, *cur);
            delay(20);
        }
    }
}

void homeAll(void)
{
    rotate(base.pin, &base.curPos, base.homePos);
    delay(200);
    rotate(shoulder.pin, &shoulder.curPos, shoulder.homePos);
    delay(200);
    rotate(elbow.pin, &elbow.curPos, elbow.homePos);
    delay(200);
    rotate(wrist.pin, &wrist.curPos, wrist.homePos);
    delay(200);
    rotate(gripper.pin, &gripper.curPos, gripper.homePos);
    delay(200);
}

void testSequence(void)
{
    rotate(base.pin, &base.curPos, 135);
    rotate(shoulder.pin, &shoulder.curPos, 90);
    rotate(wrist.pin, &wrist.curPos, 45);
    rotate(elbow.pin, &elbow.curPos, 60);
    rotate(shoulder.pin, &shoulder.curPos, 165);
    rotate(gripper.pin, &gripper.curPos, gripper.maxPos);
    rotate(shoulder.pin, &shoulder.curPos, 150);

    rotate(elbow.pin, &elbow.curPos, elbow.homePos);
    rotate(shoulder.pin, &shoulder.curPos, shoulder.homePos);
    rotate(wrist.pin, &wrist.curPos, wrist.homePos);

    rotate(base.pin, &base.curPos, 45);
    rotate(shoulder.pin, &shoulder.curPos, 90);
    rotate(wrist.pin, &wrist.curPos, 45);
    rotate(elbow.pin, &elbow.curPos, 60);
    rotate(shoulder.pin, &shoulder.curPos, 165);
    rotate(gripper.pin, &gripper.curPos, gripper.minPos);
    rotate(shoulder.pin, &shoulder.curPos, 150);

    rotate(elbow.pin, &elbow.curPos, elbow.homePos);
    rotate(shoulder.pin, &shoulder.curPos, shoulder.homePos);
    rotate(wrist.pin, &wrist.curPos, wrist.homePos);
    rotate(base.pin, &base.curPos, base.homePos);
}