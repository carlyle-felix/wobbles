#include <Arduino.h>
#include <Servo.h>

// pins
#define BASE 6
#define SHOULDER 5
#define ELBOW 4
#define WRIST 3
#define GRIPPER 2

// homing
#define BASE_HOME 90
#define SHOULDER_HOME 0
#define ELBOW_HOME 90
#define WRIST_HOME 0
#define GRIPPER_OPEN 60 
#define GRIPPER_CLOSED 105

// servos
Servo base;
Servo shoulder;
Servo elbow;
Servo wrist;
Servo gripper;

// prototypes
void rotate(int svo, int *cur, int deg);

// current positions of servos
int b, s, e, w, g; 

// home in setup
void setup()
{
  base.attach(BASE);
  b = BASE_HOME;
  base.write(b);
  delay(200);

  shoulder.attach(SHOULDER);
  s = SHOULDER_HOME;
  shoulder.write(s);
  delay(200);

  elbow.attach(ELBOW);
  e = ELBOW_HOME;
  elbow.write(e);
  delay(200);

  wrist.attach(WRIST);
  w = WRIST_HOME;
  wrist.write(w);
  delay(200);

  gripper.attach(GRIPPER);
  g = GRIPPER_OPEN;
  gripper.write(g);
  delay(200);
}

void loop()
{
  rotate(BASE, &b, 135);
  rotate(SHOULDER, &s, 90);
  rotate(WRIST, &w, 45);
  rotate(ELBOW, &e, 60);
  rotate(SHOULDER, &s, 165);
  rotate(GRIPPER, &g, GRIPPER_CLOSED);
  rotate(SHOULDER, &s, 150);

  rotate(ELBOW, &e, ELBOW_HOME);
  rotate(SHOULDER, &s, SHOULDER_HOME);
  rotate(WRIST, &w, WRIST_HOME);

  rotate(BASE, &b, 45);
  rotate(SHOULDER, &s, 90);
  rotate(WRIST, &w, 45);
  rotate(ELBOW, &e, 60);
  rotate(SHOULDER, &s, 165);
  rotate(GRIPPER, &g, GRIPPER_OPEN);
  rotate(SHOULDER, &s, 150);


  rotate(ELBOW, &e, ELBOW_HOME);
  rotate(SHOULDER, &s, SHOULDER_HOME);
  rotate(WRIST, &w, WRIST_HOME);
  rotate(BASE, &b, BASE_HOME);
}

void rotate(int svo, int *cur, int deg)
{
  if (*cur < deg) {
      while (*cur < deg) {
        ++(*cur);

        switch (svo) {
          case 2: gripper.write(*cur);
                  break;
          case 3: wrist.write(*cur);
                  break;
          case 4: elbow.write(*cur);
                  break;
          case 5: shoulder.write(*cur);
                  break;
          case 6: base.write(*cur);
                  break;
        }

        delay(20);
      }
  } else { 
      while (*cur > deg) {
        --(*cur);

        switch (svo) {
          case 2: gripper.write(*cur);
                  break;
          case 3: wrist.write(*cur);
                  break;
          case 4: elbow.write(*cur);
                  break;
          case 5: shoulder.write(*cur);
                  break;
          case 6: base.write(*cur);
                  break;
        }

        delay(20);
      }
  }
}