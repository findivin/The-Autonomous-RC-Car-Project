#include <Bluetooth_Config.h>
#include <Communication.h>
#include <Project_config.h>


uint8_t message1;
uint8_t message2;
SoftwareSerial BTSerial(PIN_BLT_RX,PIN_BLT_TX); //RX | TX

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: Init_Comms
    Description: Used to initialize this unit.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Init_Bluetooth(){
  /* Start the Bluetooth communication */
  BTSerial.begin(DEBAULT_BAUD_RATE);
}


/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: bluetoothHandler
    Description: Use this interface to read any bluetooth data if available.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void bluetoothHandler(){

    if(BTSerial.available()){
        char command = BTSerial.read();
        executeCommand(command);
    }

}



/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: executeCommand
    Description: Contains use case for each configured button in the Phone app.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void executeCommand(char command){
  switch (command){
    case FORWARD:
      Serial.println("FORWARD");
      modifyMessage(message1, DIRECTION_MASK, 1);
      setSpeed(message1, 50);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case BACKWARD:
      Serial.println("BACKWARD");
      modifyMessage(message1, DIRECTION_MASK, 0);
      setSpeed(message1, 35);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, REVERSE_LIGHT_MASK, 1); 
      modifyMessage(message2, FRONT_LIGHT_MASK, 1);     
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case LEFT:
      Serial.println("LEFT");
      modifyMessage(message1, STEERING_LEFT_MASK, 1);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, LEFT_LIGHT_MASK, 1);
      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case RIGHT:
      Serial.println("RIGHT");
      modifyMessage(message1, STEERING_RIGHT_MASK, 1);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, RIGHT_LIGHT_MASK, 1);
      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case CENTER:
      Serial.println("CENTER");
      modifyMessage(message1, STEERING_RIGHT_MASK, 0);
      modifyMessage(message1, STEERING_LEFT_MASK, 0);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case STOP:
      Serial.println("STOP");
      setSpeed(message1, 0);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, FRONT_LIGHT_MASK, 0);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case BRAKE:
      Serial.println("BRAKE");
      modifyMessage(message1, BRAKE_BIT_MASK, 1);
      setSpeed(message1, 25);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, BRAKE_LIGHT_MASK, 1);
      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case RELEASE:
      Serial.println("RELEASE");
      modifyMessage(message1, BRAKE_BIT_MASK, 0);
      Message_Construct(1, 1, message1);
      MessageSent();

      modifyMessage(message2, BRAKE_LIGHT_MASK, 0);
      modifyMessage(message2, FRONT_LIGHT_MASK, 1);
      Message_Construct(10, 1, message2);
      MessageSent();
      break;
    case DEFAULT:
        Serial.print("DEFAULT");
        modifyMessage(message1, BRAKE_BIT_MASK, 1);
        modifyMessage(message1, STEERING_LEFT_MASK, 0);
        modifyMessage(message1, STEERING_RIGHT_MASK, 0);
        modifyMessage(message1, DIRECTION_MASK, 1);
        Message_Construct(1, 1, message1);
        MessageSent();
        
        modifyMessage(message2, BRAKE_LIGHT_MASK, 1);
        modifyMessage(message2, FRONT_LIGHT_MASK, 0);
        modifyMessage(message2, RIGHT_LIGHT_MASK, 0);
        modifyMessage(message2, LEFT_LIGHT_MASK, 0);
        modifyMessage(message2, REVERSE_LIGHT_MASK, 0);
        Message_Construct(10, 1, message2);
        MessageSent();
        break;
  }
}