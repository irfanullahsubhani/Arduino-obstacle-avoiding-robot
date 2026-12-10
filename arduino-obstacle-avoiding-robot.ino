// ========== ULTRASONIC SENSOR ==========
#define trigPin 9
#define echoPin 10


// ========== L298N MOTOR DRIVER ==========
#define ENA 6
#define ENB 11

#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5


// Motor Speed (0-255)
int speedA = 75;
int speedB = 75;


long duration;
int distance;


// ========== SETUP ==========

void setup() {

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);


  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);


  stopCar();

  Serial.println("Robot Car Ready");
}



// ========== MOTOR FUNCTIONS ==========


void forward() {

  analogWrite(ENA, speedA);
  analogWrite(ENB, speedB);


  // LEFT SIDE MOTOR
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);


  // RIGHT SIDE MOTOR (REVERSED)
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}



void backward() {

  analogWrite(ENA, speedA);
  analogWrite(ENB, speedB);


  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);


  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}



void turnRight() {

  analogWrite(ENA, speedA);
  analogWrite(ENB, speedB);


  // Left side forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);


  // Right side backward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}



void stopCar() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);


  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);


  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}



// ========== ULTRASONIC ==========

int getDistance(){

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);


  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);


  digitalWrite(trigPin, LOW);


  duration = pulseIn(echoPin, HIGH, 30000);


  if(duration == 0){
    return 400;
  }


  distance = duration * 0.034 / 2;


  return distance;
}



// ========== MAIN LOOP ==========

void loop(){

  int dist = getDistance();


  Serial.print("Distance: ");
  Serial.print(dist);
  Serial.println(" cm");



  if(dist <= 15){


    Serial.println("Obstacle Detected");


    stopCar();
    delay(300);



    // Backward movement
    Serial.println("Backward");

    backward();
    delay(600);



    stopCar();
    delay(300);



    // Turn right
    Serial.println("Turn Right");

    turnRight();
    delay(700);



    stopCar();
    delay(200);

  }


  else{


    Serial.println("Forward");

    forward();

  }


  delay(100);
}
