#include <Project_config.h>
#include <Communication.h>
#include <stdio.h>



MCP2515 mcp2515(PIN_CAN_CS);

struct can_frame canMessage;

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: Init_Comms
    Description: Used to initialize this unit.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Init_Comms(){

    mcp2515.reset();
    mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
    mcp2515.setNormalMode();
}
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: Message_Construct
    Description: Used to construct the CAN Frame. ID + Data
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Message_Construct(uint8_t id, uint8_t lenght, uint8_t data){
 
  canMessage.can_id  = id;     /* ID must be unique in a single CAN Bus network. */
  canMessage.can_dlc = lenght; /* Data Length Code */
  canMessage.data[CAN_DATA_BYTE] = data;
}

void modifyMessage(uint8_t &message, uint8_t bitMask, bool setBit)
{
    if(setBit)
    {
        message |= bitMask;
    }
    else
        message  &= (~bitMask);
    canMessage.data[CAN_DATA_BYTE] = message;
}

uint8_t mapSpeed(uint8_t speed)
{
    if (speed < SPEED_MIN)
         speed = SPEED_MIN;
    else 
        if (speed > SPEED_MAX)
            speed = SPEED_MAX;
    return ((speed - SPEED_MIN) * (MAPPED_MAX - MAPPED_MIN)) / (SPEED_MAX - SPEED_MIN) + MAPPED_MIN;
}

void setSpeed(uint8_t &message, uint8_t speed)
{
    speed = mapSpeed(speed);
    message &= ~(0xF << 4);
    modifyMessage(message, speed << 4, 1);
}

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: Init_TOFS
    Description: Used to send the CAN Frame.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void MessageSent(){
    mcp2515.sendMessage(&canMessage);
}

