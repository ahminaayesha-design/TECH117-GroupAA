#include <Servo.h>

const int trigPin = 12;
const int echoPin = 11;
const int ledRedPin = 7;   
const int ledGreenPin = 6; 
long duration;
int distance;
Servo myServo;

void setup() {
    pinMode(trigPin, OUTPUT); 
    pinMode(echoPin, INPUT);
    pinMode(ledRedPin, OUTPUT);  
    pinMode(ledGreenPin, OUTPUT);
    Serial.begin(9600);
    myServo.attach(9);
}

void loop() {
    
    for(int i=15; i<=165; i++){
        myServo.write(i);
        delay(30);
        distance = calculateDistance();
        Serial.print(i); 
        Serial.print(","); 
        Serial.print(distance);
        Serial.print(".");
        
        
        if(distance < 30){ 
            digitalWrite(ledRedPin, HIGH); 
            digitalWrite(ledGreenPin, LOW);  
        } else {
            digitalWrite(ledRedPin, LOW);    
            digitalWrite(ledGreenPin, HIGH); 
        }
    }
    
    
    delay(1000);
}

int calculateDistance(){
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
  
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    distance = duration * 0.034 / 2;
    return distance;
}
