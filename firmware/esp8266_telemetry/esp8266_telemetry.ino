/*
 * Design and Development of Warehouse Robot
 * Circuit 2 - ESP8266: GPS tracking, force-sensor payload monitoring,
 * theft buzzer and the on-board web server / dashboard.
 *
 * Reproduced verbatim from the project report annexure
 * ("For ESP8266 module", MHB4448 Final Report, May 2023).
 *
 * Libraries: TinyGPS++ by Mikal Hart, SoftwareSerial (bundled),
 *            ESP8266WiFi (bundled with the ESP8266 board package).
 * Board: NodeMCU 1.0 (ESP-12E Module).
 *
 * NOTE: This file is the as-submitted sketch. Known defects and
 * inconsistencies with the report body are catalogued in docs/errata.md
 * and are deliberately NOT fixed here, so that this repository remains a
 * faithful record of the submitted work. In particular the Wi-Fi SSID and
 * password below are the values printed in the report; change them to your
 * own network before flashing.
 */

#include <TinyGPS++.h>
#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>

TinyGPSPlus gps;
SoftwareSerial ss(4, 5);

const char* ssid = "BATMAN";
const char* password = "";
float latitude , longitude;
int year , month , date, hour , minute , second;
String date_str , time_str , lat_str , lng_str;
int pm;
WiFiServer server(80);

int forceSensorPin = A0;
int buzPin = 16;
int forceValue = 0;
int alert = 0;

void setup()
{
  Serial.begin(115200);
  ss.begin(9600);
  Serial.println();
  pinMode(buzPin, OUTPUT);
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password); //connecting to wifi

  while (WiFi.status() != WL_CONNECTED)// while wifi not connected
  {
    delay(500);
    Serial.print("."); //print "...."
  }
  Serial.println("");
  Serial.println("WiFi connected");
  server.begin();
  Serial.println("Server started");
  Serial.println(WiFi.localIP()); // Print the IP address
}

void loop()
{

  forceValue = analogRead(forceSensorPin);
  forceValue = forceValue/102.4;
  if (forceValue <= 800) {
    alert=1;
    digitalWrite(buzPin, HIGH);
    delay(500);
    digitalWrite(buzPin, LOW);
  }

  while (ss.available() > 0)
    if (gps.encode(ss.read()))
    {
     if (gps.location.isValid())
     {

       latitude = gps.location.lat();
       lat_str = String(latitude , 6); // latitude location is stored in a string
       longitude = gps.location.lng();
       lng_str = String(longitude , 6); //longitude location is stored in a string
     }
     if (gps.date.isValid()) //check whether gps date is valid
     {
       date_str = "";
       date = gps.date.day();
       month = gps.date.month();
       year = gps.date.year();
       if (date < 10)
         date_str = '0';
       date_str += String(date);// values of date,month and year are stored in a string
       date_str += " / ";

       if (month < 10)
         date_str += '0';
       date_str += String(month); // values of date,month and year are stored in a string
       date_str += " / ";
       if (year < 10)
         date_str += '0';
       date_str += String(year); // values of date,month and year are stored in a string
     }
     if (gps.time.isValid()) //check whether gps time is valid
     {
       time_str = "";
       hour = gps.time.hour();
       minute = gps.time.minute();
       second = gps.time.second();
       minute = (minute + 30); // converting to IST
       if (minute > 59)
       {
        minute = minute - 60;
        hour = hour + 1;
       }
       hour = (hour + 5) ;
       if (hour > 23)
        hour = hour - 24; // converting to IST
       if (hour >= 12) // checking whether AM or PM
        pm = 1;
       else
        pm = 0;
       hour = hour % 12;
       if (hour < 10)
        time_str = '0';
       time_str += String(hour); //values of hour,minute and time are stored in a string
       time_str += " : ";
       if (minute < 10)
        time_str += '0';
       time_str += String(minute); //values of hour,minute and time are stored in a string
       time_str += " : ";
       if (second < 10)
        time_str += '0';
       time_str += String(second); //values of hour,minute and time are stored in a string
       if (pm == 1)
        time_str += " PM ";
       else
        time_str += " AM ";
     }
    }

WiFiClient client = server.available(); // Check if a client has connected
  if (!client)
  {
    return;
  }
  // Prepare the response
  String s = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n <!DOCTYPE html lang='en'> <html> <head> <title>GPS DATA</title>";
  s += "<body>";
  s += "<div style='margin: 50px auto 30px auto;'><h1 style='text-align: center;'>Warehouse Robot</h1></div>";
  s += "<div> <table style='margin: 0 40%; width: 20%;'>";
  s += "<tr><th style='text-align: left;'>Status :</th><th id='pakage' style='text-align: left;'>Package is Safe</th></tr>";
  s += "<tr><th style='text-align: left;'>Package Weight :</th><th style='text-align: left;'>" + String(forceValue) + "</th></tr>";
  s += "<tr><th style='text-align: left;'>Latitude :</th><th style='text-align: left;'>" + lat_str + "</th></tr>";
  s += "<tr><th style='text-align: left;'>Longitude :</th><th style='text-align: left;'>" + lng_str + "</th></tr>";
  s += "</table></div>";
  s += "<div><h3 style='text-align: center;'>Current Location</h3><div style='text-align: center;'>";
  s += "<iframe src='https://maps.google.com/maps?q=" + String(lat_str) + "," + String(lng_str) +"&hl=en&z=14&amp;output=embed' width='1200' height='450' style='border:0;' allowfullscreen='' loading='lazy' referrerpolicy='no-referrer-when-downgrade'></iframe>";
  s += "</div></div>";
  s += "<script>let status =" + String(alert) +"; let pakageStatus = document.getElementById('pakage'); if(status == '1'){ pakageStatus.innerText = 'Stolen'; alert('Package Stolen'); } function autorefresh() { window.location.reload(); } setInterval(autorefresh, 10000);</script>";
  s += "</body> </html>";
  client.print(s); // all the values are send to the webpage
  delay(100);
}
