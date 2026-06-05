#include <NewPing.h>

#define IN1 24
#define IN2 25
#define IN3 26
#define IN4 27
#define ENA 28   
#define ENB 29   


#define TRIG_FRONT 36
#define ECHO_FRONT 37

#define TRIG_LEFT 38
#define ECHO_LEFT 39

#define TRIG_RIGHT 40
#define ECHO_RIGHT 41


#define WATER_SENSOR A7


#define BUZZER 42
#define LED 43

#define MAX_DISTANCE 200
#define SAFE_DISTANCE 20

NewPing sonarFront(TRIG_FRONT, ECHO_FRONT, MAX_DISTANCE);
NewPing sonarLeft(TRIG_LEFT, ECHO_LEFT, MAX_DISTANCE);
NewPing sonarRight(TRIG_RIGHT, ECHO_RIGHT, MAX_DISTANCE);

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  Serial.begin(9600);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

void leftTurn() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

void rightTurn() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

void stopRover() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void loop() {
  int waterValue = analogRead(WATER_SENSOR);
  if (waterValue > 500) {   
    stopRover();
    digitalWrite(BUZZER, HIGH);
    digitalWrite(LED, HIGH);
    Serial.println("WATER FOUND!");
    while (1); 
  }

  int distFront = sonarFront.ping_cm();
  int distLeft  = sonarLeft.ping_cm();
  int distRight = sonarRight.ping_cm();

  Serial.print("Front: "); Serial.print(distFront);
  Serial.print("  Left: "); Serial.print(distLeft);
  Serial.print("  Right: "); Serial.println(distRight);

  if (distFront > SAFE_DISTANCE && distFront != 0) {
    forward();
  } else {
    stopRover();
    delay(200);

    if ((distLeft > SAFE_DISTANCE || distLeft == 0) && distLeft > distRight) {
      leftTurn();
      delay(400);
    } else if ((distRight > SAFE_DISTANCE || distRight == 0)) {
      rightTurn();
      delay(400);
    } else {
      backward();
      delay(400);
      rightTurn();
      delay(400);
    }
    stopRover();
  }
}
