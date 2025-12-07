#ifndef H_CONFIG
#define H_CONFIG

#include <Arduino.h>
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        PIN DEFINES
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/

/*Bluetooth Rx/Tx pin*/
#define PIN_BLT_RX   2
#define PIN_BLT_TX   3

/*Buzzer Pin*/
#define PIN_BUZZER   5

/* Pin connected to XSHUT used ot Enable/Disable each sensor */
#define PIN_TOFS_LEFT    4
#define PIN_TOFS_CENTER  7
#define PIN_TOFS_RIGHT   8

/*CAN SPI Ship Select Pin*/
#define PIN_CAN_CS       10

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        PROJECT DEFINES
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/

#define DEBAULT_BAUD_RATE 9600


#define MAX_MOTOR_SPEED 100


#define CAN_FRONT_LIGHT 1<<4u
#define CAN_BACK_LIGHT  1<<3u



#define STEERING_LEFT         1
#define STEERING_CENTER       2
#define STEERING_RIGHT        3

//#define DIRECTION_FORWARD        1
//#define DIRECTION_BACKWARD       2

#define BRALE_APPLY            1
#define BRALE_RELL             0


#define SECOND 1000

/* Defines for mapping speed*/
#define SPEED_MIN 0
#define SPEED_MAX 240
#define MAPPED_MIN 0
#define MAPPED_MAX 15

extern uint8_t message1;
extern uint8_t message2;
#endif