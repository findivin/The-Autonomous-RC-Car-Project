#ifndef H_COMS 
#define H_COMS

#include <mcp2515.h>
#include <SPI.h>
#include <Arduino.h>

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        DEFINES OF CAN IDs
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
/* Can movement bits*/
#define BRAKE_APPLY_BIT 1 // 0000 0001
#define BRAKE_RELEASE_BIT 0 // 0000 0000
#define STEERING_RIGHT_BIT  1 << 1 // 0000 0010
#define STEERING_LEFT_BIT 1 << 2 //0000 0100
#define DIRECTION_FORWARD_BIT 1 << 3 //000 1000
#define DIRECTION_BACKWARD_BIT  0 //0000 0000

/* Defines for masks id = 1*/
#define BRAKE_BIT_MASK 1
#define STEERING_RIGHT_MASK 1<<1
#define STEERING_LEFT_MASK 1<<2
#define DIRECTION_MASK 1<<3

/* Defines for masks id = 10*/
#define BRAKE_LIGHT_MASK 1
#define FRONT_LIGHT_MASK 1 << 1
#define RIGHT_LIGHT_MASK 1 << 2
#define LEFT_LIGHT_MASK 1 << 3
#define REVERSE_LIGHT_MASK 1 << 4



/* CAN Frame config defines */
#define CAN_DATA_BYTE            0
#define CAN_DEFAULT_LENGTH         1



/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        Typedef FOR CAN
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
        
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        CAN intefaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Message_Construct(uint8_t id, uint8_t lenght, uint8_t data);
void modifyMessage(uint8_t &message, uint8_t bitMask, bool setBit);
void setSpeed(uint8_t &message, uint8_t speed);
uint8_t mapSpeed(uint8_t speed);
void MessageSent();
void Init_Comms();

#endif