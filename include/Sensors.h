#ifndef H_SENSORS
#define H_SENSORS

#include <Arduino.h>
#include <VL53L0X.h>
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        DEFINES FOR TOFS
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/

/* New address values for each sensors used for the I2C communication */
#define TOFS_LEFT_ADDR    0x30
#define TOFS_CENTER_ADDR  0x31
#define TOFS_RIGHT_ADDR   0x32

/* Number of Time of Flight Sensors */
#define NUM_OF_TOFS_SENSORS 3

/* Number of values in the filtering buffer */
#define FILTERING_COEFF 1

#define TOFS_TIMEOUT_DEFAULT 500
#define TOFS_FILTER_ENABLE     1
#define TOFS_FILTER_DISABLE    0
#define TOFS_RAW_INIT_VAL      0
#define TOFS_FILTER_INIT_VAL   0

/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        Typedef FOR TOFS
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/

/* Defines for tresholds (EBA)*/
#define TRESHOLD_FRONT_1 600
#define TRESHOLD_FRONT_2 300

/* Defines for left, right tresholds*/
#define RIGHT_TRESHOLD 250
#define LEFT_TRESHOLD 250

#define INCLINE_TRESHOLD 100
/* Strucutre for TOFS */
typedef struct TOFS_DATA_TYPE_TAG
{
    /* data */
    VL53L0X SensorType;
    uint8_t pinNumber;
    int timeOut;
    uint8_t address;
    bool filterEnable;
    uint16_t rawValue;
    uint16_t filteredValue;  
}TOFS_DATA_TYPE;




/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        TOFS intefaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Init_TOFS();
void UpdateSensors();
void Emmergency_Brake();
void Release_Brake();
void Avoid_Left();
void GoBack_Left();
void Avoid_Right();
void GoBack_Right();
uint16_t front_distance();
uint16_t left_distance();
uint16_t right_distance();
void ACC_dec(uint8_t &speed);
void ACC_acc(uint8_t &speed);
bool Incline();

#endif