// Connection mode and include library 
#define REMOTEXY_MODE__ESP8266WIFI_LIB_POINT
#include <ESP8266WiFi.h>
#include <RemoteXY.h>
#include <Servo.h>
#include <SPI.h>
#include <Wire.h>

// RemoteXY connection settings 
#define REMOTEXY_WIFI_SSID "OTTO NINJA"
#define REMOTEXY_WIFI_PASSWORD "12345678"
#define REMOTEXY_SERVER_PORT 6377

// RemoteXY configurate  
#pragma pack(push, 1)
uint8_t RemoteXY_CONF[] =
  { 255,6,0,0,0,66,0,13,8,0,
  5,32,3,12,41,41,1,26,31,1,
  3,79,16,16,12,1,31,82,240,159,
  166,190,0,1,3,56,39,18,12,1,
  31,240,159,146,191,0,1,3,79,39,
  17,12,1,31,240,159,166,191,0,1,
  3,56,16,17,12,1,31,76,240,159,
  166,190,0 };
  
// Variables of control interface 
struct {

    // input variables
  int8_t J_x; // =-100..100 x-coordinate joystick position 
  int8_t J_y; // =-100..100 y-coordinate joystick position 
  uint8_t button_B; // =1 if button pressed, else =0 
  uint8_t button_X; // =1 if button pressed, else =0 
  uint8_t button_Y; // =1 if button pressed, else =0 
  uint8_t button_A; // =1 if button pressed, else =0 

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0 

} RemoteXY;
#pragma pack(pop)


int currentmillis1 = 0;
int currentmillis2 = 0;
int currentmillis3 = 0;
// Mode counter for biped/wheel mode
int ModeCounter = 0;

const uint8_t ServoLeftFootPin   = 5;     //D1
const uint8_t ServoLeftLegPin  = 4;     //D2
const uint8_t ServoRightFootPin  = 0;      //D3
const uint8_t ServoRightLegPin = 2;      //D4

Servo myservoLeftFoot;
Servo myservoLeftLeg;
Servo myservoRightFoot;
Servo myservoRightLeg;


//Speed Calibration

// Left foot forward walking rotation Speed
int LFFWRS= 8;    // 0 = Slowest   90 = Fastest  Default = 12
// Right foot forward walking rotation Speed
int RFFWRS= 8;   // 0 = Slowest   90 = Fastest  Default = 12
// Left foot Backward walking rotation Speed
int LFBWRS= 12;   // 0 = Slowest   90 = Fastest  Default = 12
// Right foot Backward walking rotation Speed
int RFBWRS= 12;   // 0 = Slowest   90 = Fastest  Default = 12


// Leg Position Calibration (Value form 0 to 180 Degree)

// Standing Position
int LA0= 65;   // Left_Leg    (Default = 60)
int RA0= 105;  // Right_Leg   (Default = 120)

// Rolling Position
int LA1= 170;  //  Left_Leg   (Default = 170)
int RA1= 6;    //  Right_Leg  (Default = 10)

// Left-tilt walking 
int LATL= 95;  //  Left_Leg   (Default = 85) 
int RATL= 115; //  Right_Leg  (Default = 175)

// Right-tilt walking 
int LATR= 55;  //  Left_Leg   (Default = 5) 
int RATR= 75;  //  Right_Leg  (Default = 95)


void setup() 
{
  
  myservoLeftFoot.attach(ServoLeftFootPin, 544, 2400);
  myservoRightFoot.attach(ServoRightFootPin, 544, 2400);  
  myservoLeftLeg.attach(ServoLeftLegPin, 544, 2400);
  myservoRightLeg.attach(ServoRightLegPin, 544, 2400);
  
  delay(300);
  myservoLeftFoot.write(90);
  myservoRightFoot.write(90);  
  myservoLeftLeg.write(60);
  myservoRightLeg.write(120);
  delay(300);

  delay(500);
  
  myservoLeftFoot.detach();
  myservoRightFoot.detach();  
  myservoLeftLeg.detach();
  myservoRightLeg.detach();

  Serial.begin(250000);
  
  RemoteXY_Init (); 

}

void loop() 
{ 
  RemoteXY_Handler ();
  
  if (RemoteXY.button_X == HIGH)
  {        
      NinjaSetRoll(); 
      ModeCounter = 1;   
  }
  if (RemoteXY.button_Y == HIGH)
  {
      NinjaSetWalk();
      ModeCounter = 0;
  }


  if (ModeCounter == 0)
  {   
          if ((RemoteXY.J_x >= -10)&&(RemoteXY.J_x <= 10)&&(RemoteXY.J_y >= -10)&&(RemoteXY.J_y <= 10))
          {
             NinjaWalkStop(); 
          }
   
          if (RemoteXY.J_y > 0)
          {
             int lt= map(RemoteXY.J_x, 100, -100, 200, 700); 
             int rt= map(RemoteXY.J_x, 100, -100, 700, 200); 
             int Interval1 = 250;
             int Interval2 = 250 + rt;
             int Interval3 = 250 + rt + 250;
             int Interval4 = 250 + rt + 250 + lt;
             int Interval5 = 250 + rt + 250 + lt + 50;
             
             if(millis() > currentmillis1 + Interval5)
             {
              currentmillis1 = millis();
             }
             
             
             if(millis() - currentmillis1 <= Interval1)
             {   
                 myservoLeftLeg.attach(ServoLeftLegPin, 544, 2400);
                 myservoRightLeg.attach(ServoRightLegPin, 544, 2400);
                 myservoRightFoot.attach(ServoRightFootPin, 544, 2400);  
                 myservoLeftFoot.attach(ServoLeftFootPin, 544, 2400); 
                 
                 myservoLeftLeg.write(LATR); 
                 myservoRightLeg.write(RATR);
             }
                 
             if((millis() - currentmillis1 >= Interval1)&&(millis() - currentmillis1 <= Interval2))
             {      
                 myservoRightFoot.write(90-RFFWRS);
                 
             }

             if((millis() - currentmillis1 >= Interval2)&&(millis() - currentmillis1 <= Interval3))
             {  
                 myservoRightFoot.detach();
                 myservoLeftLeg.write(LATL); 
                 myservoRightLeg.write(RATL);
             }

             if((millis() - currentmillis1 >= Interval3)&&(millis() - currentmillis1 <= Interval4))
             {       
                 myservoLeftFoot.write(90+LFFWRS);      
             }  

             if((millis() - currentmillis1 >= Interval4)&&(millis() - currentmillis1 <= Interval5))
             {
              myservoLeftFoot.detach();  
             }
          }      

          if (RemoteXY.J_y < 0)
          {

             int lt= map(RemoteXY.J_x, 100, -100, 200, 700); 
             int rt= map(RemoteXY.J_x, 100, -100, 700, 200); 
             int Interval1 = 250;
             int Interval2 = 250 + rt;
             int Interval3 = 250 + rt + 250;
             int Interval4 = 250 + rt + 250 + lt;
             int Interval5 = 250 + rt + 250 + lt + 50;
             
             if(millis() > currentmillis1 + Interval5)
             {
              currentmillis1 = millis();
             }
             
             
             if(millis() - currentmillis1 <= Interval1)
             {   
                 myservoLeftLeg.attach(ServoLeftLegPin, 544, 2400);
                 myservoRightLeg.attach(ServoRightLegPin, 544, 2400);
                 myservoRightFoot.attach(ServoRightFootPin, 544, 2400);  
                 myservoLeftFoot.attach(ServoLeftFootPin, 544, 2400); 
                 
                 myservoLeftLeg.write(LATR); 
                 myservoRightLeg.write(RATR);
             }
                 
             if((millis() - currentmillis1 >= Interval1)&&(millis() - currentmillis1 <= Interval2))
             {      
                 myservoRightFoot.write(90+RFBWRS);
                 
             }

             if((millis() - currentmillis1 >= Interval2)&&(millis() - currentmillis1 <= Interval3))
             {  
                 myservoRightFoot.detach();
                 myservoLeftLeg.write(LATL); 
                 myservoRightLeg.write(RATL);
             }

             if((millis() - currentmillis1 >= Interval3)&&(millis() - currentmillis1 <= Interval4))
             {       
                 myservoLeftFoot.write(90-LFBWRS);      
             }  

             if((millis() - currentmillis1 >= Interval4)&&(millis() - currentmillis1 <= Interval5))
             {
              myservoLeftFoot.detach();  
             }
          }      
      }

  if (ModeCounter == 1)
  {  
      if ((RemoteXY.J_x >= -10)&&(RemoteXY.J_x <= 10)&&(RemoteXY.J_y >= -10)&&(RemoteXY.J_y <= 10))
      {
        NinjaRollStop();
      }  

      else
      {
        myservoLeftFoot.attach(ServoLeftFootPin, 544, 2400);  
        myservoRightFoot.attach(ServoRightFootPin, 544, 2400);  
        
        int LWS= map(RemoteXY.J_y, 100, -100, 135,    45); 
        int RWS= map(RemoteXY.J_y, 100, -100,  45,   135); 
        int LWD= map(RemoteXY.J_x, 100, -100,  45,     0); 
        int RWD= map(RemoteXY.J_x, 100, -100,   0,   -45);
        
        myservoLeftFoot.write(LWS+LWD);
        myservoRightFoot.write(RWS+RWD); 
      }
  }

 Serial.print("  X: ");  
 Serial.print(RemoteXY.J_x);
 Serial.print("  Y: ");  
 Serial.print(RemoteXY.J_y);
 Serial.print("  MC: ");  
 Serial.println(ModeCounter);
}

void NinjaStop()
{
  myservoLeftFoot.detach();
  myservoRightFoot.detach();  
  myservoLeftLeg.detach();
  myservoRightLeg.detach();
}

void NinjaSetWalk()
{    
      delay(200);
      myservoLeftLeg.attach(ServoLeftLegPin, 544, 2400);
      myservoRightLeg.attach(ServoRightLegPin, 544, 2400);                                                                          
      myservoLeftLeg.write(LA0); 
      myservoRightLeg.write(RA0); 
      delay(300);
      myservoLeftLeg.detach();
      myservoRightLeg.detach();
      delay(300);
}   

void NinjaSetRoll()
{  
      delay(200);
      myservoLeftLeg.attach(ServoLeftLegPin, 544, 2400);
      myservoRightLeg.attach(ServoRightLegPin, 544, 2400);                                                                          
      myservoLeftLeg.write(LA1); 
      myservoRightLeg.write(RA1); 
      delay(300);
      myservoLeftLeg.detach();
      myservoRightLeg.detach();
      delay(300);  
}

void NinjaWalkStop()
{
    myservoLeftFoot.write(90);
    myservoRightFoot.write(90);  
    myservoLeftLeg.write(LA0); 
    myservoRightLeg.write(RA0);  
}

void NinjaRollStop()
{
  myservoLeftFoot.write(90);
  myservoRightFoot.write(90);  
  myservoLeftFoot.detach();
  myservoRightFoot.detach();  
}