/*
 * Design and Development of Warehouse Robot
 * Circuit 1 - Arduino Mega 2560 R3: RFID destination selection,
 * ultrasonic obstacle avoidance and differential drive.
 *
 * Reproduced verbatim from the project report annexure
 * ("Annexure For Arduino Mega", MHB4448 Final Report, May 2023).
 *
 * Libraries: SPI (bundled), MFRC522 by GithubCommunity.
 * Board: Arduino Mega 2560.
 *
 * NOTE: This file is the as-submitted sketch. Known defects and
 * inconsistencies with the report body are catalogued in docs/errata.md
 * and are deliberately NOT fixed here, so that this repository remains a
 * faithful record of the submitted work.
 */

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN); // Create MFRC522 instance.

int in1=7;
int in2=6;

int in3=5;
int in4=4;

int a=0;

const int trigPin1 = A0;
const int echoPin1 = A1;
// defines variables
long duration1;
int distance1;

const int trigPin2 = A2;
const int echoPin2 = A3;
// defines variables
long duration2;
int distance2;

const int trigPin3 = A4;
const int echoPin3 = A5;
// defines variables
long duration3;
int distance3;

int dist1;
int dist2;
int dist3;

void setup()
{
  Serial.begin(9600); // Initiate a serial communication
  SPI.begin(); // Initiate SPI bus
  mfrc522.PCD_Init(); // Initiate MFRC522
  Serial.println("Approximate your card to the reader...");
  Serial.println();

  pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);

  pinMode(trigPin1, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin1, INPUT); // Sets the echoPin as an Input
  pinMode(trigPin2, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin2, INPUT); // Sets the echoPin as an Input
  pinMode(trigPin3, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin3, INPUT); // Sets the echoPin as an Input
}
void loop()
{/*
  Forward_Direction();
  delay(3000);
  stop();
  delay(5000);*/

  int dist1 = urs1();
  int dist2 = urs2();
  int dist3 = urs3();
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent())
  {
    return;
  }
  // Select one of the cards
  if ( ! mfrc522.PICC_ReadCardSerial())
  {
    return;
  }
  //Show UID on serial monitor
  Serial.print("UID White tag :");
  String content= "";
  byte letter;
  for (byte i = 0; i < mfrc522.uid.size; i++)
  {

    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  Serial.println();
  Serial.print("Message : ");
  content.toUpperCase();
//Right_Turn
  if (content.substring(1) == "63 64 5F A0" && dist1 > 20 && dist2>20 && dist3>20) //change here the UID of the card/cards that you want to give access
  {

    Serial.println("Authorized access RD");
    Serial.println();
    delay(500);
    Forward_Direction();

    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    Right_Turn();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    Forward_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    BackWard_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    Left_Turn();

    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    BackWard_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);

  }

//Left_Turn

else if (content.substring(1) == "90 52 CB 50" && dist1>20 && dist2>20 && dist3>20 )

  {
    Serial.println("Authorized access LD");
    Serial.println();
    delay(500);
    Forward_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);

    stop();
    delay(2000);
    Left_Turn();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    Forward_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    BackWard_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);

    Right_Turn();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);
    BackWard_Direction();
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    pause();delay(500);
    stop();
    delay(2000);

  }

else
  {
    Serial.println(" Access denied");
    delay(3000);
  }

}

void Forward_Direction()
{
// pause();
  digitalWrite(in1,LOW);
  digitalWrite(in2,HIGH);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);
  //pause();
  //val();
  Serial.println("FOR");

}
void BackWard_Direction()
{
  //pause();
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,HIGH);
  //pause();
  //val();

  Serial.println("BACK");

}
void Right_Turn()
{
  //pause();
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  digitalWrite(in3,HIGH);
  digitalWrite(in4,LOW);
  //pause();
  //val();
  Serial.println("RIGHT");

}
void Left_Turn()
{
  //pause();

  digitalWrite(in1,LOW);
  digitalWrite(in2,HIGH);
  digitalWrite(in3,LOW);
  digitalWrite(in4,HIGH);
  //pause();
  //val();
  Serial.println("LEFT");

}

void stop()
{
// pause();
  digitalWrite(in1,LOW);
  digitalWrite(in2,LOW);
  digitalWrite(in3,LOW);
  digitalWrite(in4,LOW);
  //pause();
  //val();
  Serial.println("STop");

}

int urs1(){
  // Clears the trigPin

  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration1 = pulseIn(echoPin1, HIGH);
  // Calculating the distance
  distance1 = duration1 * 0.034 / 2;
  // Prints the distance on the Serial Monitor
  //Serial.print("Distance: ");
  //Serial.println(distance);

  return distance1;
}

int urs2(){
  // Clears the trigPin

  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration2 = pulseIn(echoPin2, HIGH);
  // Calculating the distance
  distance2 = duration2 * 0.034 / 2;
  // Prints the distance on the Serial Monitor
  //Serial.print("Distance: ");
  //Serial.println(distance);

  return distance2;
}

int urs3(){
  // Clears the trigPin

  digitalWrite(trigPin3, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin3, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin3, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration3 = pulseIn(echoPin3, HIGH);
  // Calculating the distance
  distance3 = duration3 * 0.034 / 2;
  // Prints the distance on the Serial Monitor
  //Serial.print("Distance: ");
  //Serial.println(distance);

  return distance3;
}

void val(){
  int dist1 = urs1();
  int dist2 = urs2();
  int dist3 = urs3();
  }

void pause(){
  int dist1 = urs1();
  int dist2 = urs2();
  int dist3 = urs3();

//Serial.print(di1);
//Serial.print(" ");
//Serial.print(di2);
if (dist1<20 || dist2<20 || dist3<20){

  stop();
/* BackWard_Direction();
  Left_Turn();
  BackWard_Direction();
  stop();*/

  //Serial.println("pause");
/*Serial.print(dist1);
Serial.print(" ");
Serial.print(dist2);
Serial.print(" ");
Serial.print(dist3);
Serial.println();*/
// delay(2000);
}

}
