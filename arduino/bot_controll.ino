// ===== IBT-2 (BTS7960) DIFFERENTIAL DRIVE (WASD) =====

// -------- LEFT MOTOR (M1) --------
const int M1_RPWM = 10;
const int M1_LPWM = 11;
const int M1_REN  = 5;
const int M1_LEN  = 6;

// -------- RIGHT MOTOR (M2) --------
const int M2_RPWM = 3;
const int M2_LPWM = 4;
const int M2_REN  = 7;
const int M2_LEN  = 8;

int speedVal = 200;
int turnSpeed = 120;

void setup() {
  Serial.begin(9600);

  pinMode(M1_RPWM, OUTPUT);
  pinMode(M1_LPWM, OUTPUT);
  pinMode(M1_REN, OUTPUT);
  pinMode(M1_LEN, OUTPUT);

  pinMode(M2_RPWM, OUTPUT);
  pinMode(M2_LPWM, OUTPUT);
  pinMode(M2_REN, OUTPUT);
  pinMode(M2_LEN, OUTPUT);

  // ENABLE BOTH MOTORS
  // digitalWrite(M1_REN, HIGH);
  // digitalWrite(M1_LEN, HIGH);
  // digitalWrite(M2_REN, HIGH);
  // digitalWrite(M2_LEN, HIGH);

  stopAll();
  Serial.println("WASD Ready");
}

void loop() {
  if (Serial.available()>0) {
    char cmd = (char)Serial.read();

    switch (cmd) {

      case 'w':   // FORWARD
        moveForward();
        Serial.println("Forward");
        break;

      case 's':   // BACKWARD
        moveBackward();
        Serial.println("Backward");
        break;

      case 'a':   // TURN LEFT
        turnLeft();
        Serial.println("Left");
        break;

      case 'd':   // TURN RIGHT
        turnRight();
        Serial.println("Right");
        break;

      case 'x':   // STOP
        stopAll();
        Serial.println("Stop");
        break;
      
    }
  }
}

// ===== MOTION FUNCTIONS =====

void moveForward() {
  analogWrite(M1_RPWM, 0);
  analogWrite(M1_LPWM, speedVal);

  analogWrite(M2_RPWM, speedVal);
  analogWrite(M2_LPWM, 0);

  digitalWrite(M1_REN, LOW);
  digitalWrite(M1_LEN, HIGH);
  digitalWrite(M2_REN, HIGH);
  digitalWrite(M2_LEN, LOW);
  
  
}

void moveBackward() {
  analogWrite(M1_RPWM, speedVal);
  analogWrite(M1_LPWM, 0);

  analogWrite(M2_RPWM, 0);
  analogWrite(M2_LPWM, speedVal);

  digitalWrite(M1_REN, HIGH);
  digitalWrite(M1_LEN, LOW);
  digitalWrite(M2_REN, LOW);
  digitalWrite(M2_LEN, HIGH);
}

void turnLeft() {
  analogWrite(M1_RPWM, 0);
  analogWrite(M1_LPWM, turnSpeed);   // left motor slow backward

  analogWrite(M2_RPWM, 0);
  analogWrite(M2_LPWM, turnSpeed);           // right motor forward

  digitalWrite(M1_REN, LOW);
  digitalWrite(M1_LEN, HIGH);
  digitalWrite(M2_REN, 0);
  digitalWrite(M2_LEN, 1);
}

void turnRight() {
  analogWrite(M1_RPWM, turnSpeed);
  analogWrite(M1_LPWM, 0);           // left motor forward

  analogWrite(M2_RPWM, turnSpeed);
  analogWrite(M2_LPWM, 0);   // right motor slow backward

  digitalWrite(M1_REN, HIGH);
  digitalWrite(M1_LEN, LOW);
  digitalWrite(M2_REN, HIGH);
  digitalWrite(M2_LEN, LOW);
}

void stopAll() {
  analogWrite(M1_RPWM, 0);
  analogWrite(M1_LPWM, 0);
  analogWrite(M2_RPWM, 0);
  analogWrite(M2_LPWM, 0);

  digitalWrite(M1_REN, LOW);
  digitalWrite(M1_LEN, LOW);
  digitalWrite(M2_REN, LOW);
  digitalWrite(M2_LEN, LOW);

}