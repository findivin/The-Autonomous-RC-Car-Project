#include <Project_config.h>
#include <Bluetooth_Config.h>
#include <Communication.h>
#include <Sensors.h>

uint8_t speed = 0;
bool brake_applied = false;
bool avoided_left = false;
bool avoided_right = false;

void setup() {

  while (!Serial);
  Serial.begin(DEBAULT_BAUD_RATE);
  Init_Comms();
  Init_Bluetooth();
  Init_TOFS();
  modifyMessage(message1, DIRECTION_MASK, 1);
  setSpeed(message1, 150);
  Message_Construct(1, 1, message1);
  MessageSent();
  modifyMessage(message2, FRONT_LIGHT_MASK, 1);
  Message_Construct(10, 1, message2);
  MessageSent();
}

void loop() {
  
  //bluetoothHandler();
  UpdateSensors();
  uint8_t dist_front = front_distance();
  uint8_t dist_left = left_distance();
  uint8_t dist_right = right_distance();
  if((dist_front <= TRESHOLD_FRONT_2) || (dist_left <= LEFT_TRESHOLD && dist_right <= RIGHT_TRESHOLD))
  {
        Emmergency_Brake();
        brake_applied = 1;
  }
  else if((brake_applied && (dist_front> TRESHOLD_FRONT_1)) || (brake_applied && (dist_left > LEFT_TRESHOLD) && (dist_right > RIGHT_TRESHOLD)))
  {
        Release_Brake();
        brake_applied = 0;
  }
  else {
    if((dist_left <= TRESHOLD_FRONT_1) && (dist_left > TRESHOLD_FRONT_2))
      ACC_dec(speed);
    else if(dist_front> TRESHOLD_FRONT_1)
      ACC_acc(speed);
  }
  /*AVOID OBSTACLES*/
  if(dist_left <= LEFT_TRESHOLD)
  {
    Avoid_Left();
    avoided_left = 1;
  }
  else if(avoided_left && dist_left > LEFT_TRESHOLD)
  {
    GoBack_Left();
    avoided_left = 0;
  }
  if(dist_right <= RIGHT_TRESHOLD)
  {
    Avoid_Right();
    avoided_right = 1;
  }
  else if(avoided_right && dist_right > RIGHT_TRESHOLD)
  {
      GoBack_Right();
      avoided_right = 0;
  }
  /*HILL ASSIST*/
  if(Incline() && (speed == 0))
  {
    Emmergency_Brake();
    brake_applied = 1;
  }
  else if (brake_applied && speed > 0)
  {
    Release_Brake();
    brake_applied = 0;
  }
  
  delay(100);


}


