#include <Sensors.h>
#include <Wire.h>
#include <MPU6050_tockn.h>
#include <Project_config.h>
#include <Communication.h>
#include <Bluetooth_Config.h>


MPU6050 mpu6050(Wire);
VL53L0X TOFS_LEFT, TOFS_CENTER, TOFS_RIGHT;

TOFS_DATA_TYPE TOFS[NUM_OF_TOFS_SENSORS] = 
{
    /*Config for TOF Sensor #1*/
    {
    TOFS_LEFT,
    PIN_TOFS_LEFT,
    TOFS_TIMEOUT_DEFAULT,
    TOFS_LEFT_ADDR,
    TOFS_FILTER_DISABLE,
    TOFS_RAW_INIT_VAL,
    TOFS_FILTER_INIT_VAL},
    /*Config for TOF Sensor #2*/
    {
    TOFS_CENTER,
    PIN_TOFS_CENTER,
    TOFS_TIMEOUT_DEFAULT,
    TOFS_CENTER_ADDR,
    TOFS_FILTER_DISABLE,
    TOFS_RAW_INIT_VAL,
    TOFS_FILTER_INIT_VAL},
    /*Config for TOF Sensor #3*/
    {
    TOFS_RIGHT,
    PIN_TOFS_RIGHT,
    TOFS_TIMEOUT_DEFAULT,
    TOFS_RIGHT_ADDR,
    TOFS_FILTER_DISABLE,
    TOFS_RAW_INIT_VAL,
    TOFS_FILTER_INIT_VAL}

};
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: Init_TOFS
    Description: Used to initialize this unit.
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void Init_TOFS()
{
    /* Begin the I2C communication */
    Wire.begin();

    for (int index = 0; index < NUM_OF_TOFS_SENSORS; index++)
    {   /* Set each XSHUT to OUTPUT*/
        pinMode(TOFS[index].pinNumber, OUTPUT);
        /* Set each XSHUT to LOW so all sensors are Disabled */
        digitalWrite(TOFS[index].pinNumber, LOW);
    }

    for (int index = 0; index < NUM_OF_TOFS_SENSORS; index++)
    {
        if(index!=1)
        {
        /* Enable each sensor one by one for the init phase */
        digitalWrite(TOFS[index].pinNumber, HIGH);
        /* Set MAX TIMEOUT value */
        TOFS[index].SensorType.setTimeout(TOFS[index].timeOut);
        /* Check if sensor was detected */
        if (!TOFS[index].SensorType.init())
        {
            Serial.print("Failed to detect and initialize TOFS index: ");
            Serial.println( index);
            while (1)
            {
            }
        }
        /* Change I2C address fo each sensor */
        TOFS[index].SensorType.setAddress(TOFS[index].address);
        /* Set Continuous Mode, conversion time 32 ms */
        TOFS[index].SensorType.startContinuous();
        /* Enable value filtering*/
        TOFS[index].filterEnable = TOFS_FILTER_ENABLE;
        /* Wait some time between each senor init */
        delay(SECOND/2);
        }
    }

    delay(SECOND);
    /* Begin MPU6050 communication */
    mpu6050.begin();
    /* Calibrate MPU6050 */
    mpu6050.calcGyroOffsets(true);
}
/*
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    Function Name: UpdateSensors
    Description: Update interface used to read data from sensors cyclically (every set number of ms).Main function of the this unit 
    all sensor readings and filtering if needed should be done using this interface
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*/
void UpdateSensors()
{
    mpu6050.update();

    for (int index = 0; index < NUM_OF_TOFS_SENSORS; index++){
        TOFS[index].rawValue = TOFS[index].SensorType.readRangeContinuousMillimeters();
        Serial.print(" index: ");
        Serial.print(index);
        Serial.print("---");
        Serial.print(TOFS[index].rawValue);
        if(TOFS[index].filterEnable)
        {
            // filtering
            TOFS[index].filteredValue = (TOFS[index].filteredValue * FILTERING_COEFF + TOFS[index].rawValue) / (FILTERING_COEFF + 1);
            Serial.print("---");
            Serial.print(TOFS[index].filteredValue);
        }
        Serial.println("");
    }
}

void Emmergency_Brake()
{
    modifyMessage(message1, BRAKE_BIT_MASK, 1);
    setSpeed(message1, 0);
    Serial.println(message1);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, BRAKE_LIGHT_MASK, 1);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("Am pus frana");   
}

void Release_Brake()
{
    delay(1000);
    modifyMessage(message1, BRAKE_BIT_MASK, 0);
    setSpeed(message1, 100);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, BRAKE_LIGHT_MASK, 0);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("Am dat release la frana");
}

void Avoid_Left()
{
    modifyMessage(message1, STEERING_RIGHT_MASK, 1);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, RIGHT_LIGHT_MASK, 1);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("Am ocolit stanga");
}
void GoBack_Left()
{
    modifyMessage(message1, STEERING_LEFT_MASK, 1);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message1, STEERING_LEFT_MASK, 0);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message1, STEERING_RIGHT_MASK, 0);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, RIGHT_LIGHT_MASK, 0);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("m-am centrat de la ocolirea la stanga");
}

void Avoid_Right()
{
    modifyMessage(message1, STEERING_LEFT_MASK, 1);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, LEFT_LIGHT_MASK, 1);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("am ocolit dreapta");
}

void GoBack_Right()
{
    modifyMessage(message1, STEERING_RIGHT_MASK, 1);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message1, STEERING_RIGHT_MASK, 0);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message1, STEERING_LEFT_MASK, 0);
    Message_Construct(1, 1, message1);
    MessageSent();
    modifyMessage(message2, LEFT_LIGHT_MASK, 0);
    Message_Construct(10, 1, message2);
    MessageSent();
    Serial.println("m-am centrat de la ocolirea prin dreapta");
}

void ACC_acc(uint8_t &speed) //accelerate
{
    modifyMessage(message1, DIRECTION_MASK, 1);
    if(speed < 220)
    {
        speed += 15;
        setSpeed(message1, speed);
        Message_Construct(1, 1, message1);
        MessageSent();
        Serial.print("am crescut viteza la "); 
        Serial.println(mapSpeed(speed));
        Serial.println(message1);
    }
}

void ACC_dec(uint8_t &speed) //decelerate
{
    modifyMessage(message1, DIRECTION_MASK, 1);
    if(speed > 0)
    {
        speed -= 15;
        setSpeed(message1, speed);
        Message_Construct(1, 1, message1);
        MessageSent();
        Serial.print("am scazut viteza la "); 
        Serial.println(mapSpeed(speed));
        Serial.println(message1);
    }
}

uint16_t front_distance()
{
    return TOFS[1].filteredValue;
}

uint16_t left_distance()
{
    return TOFS[0].filteredValue;
}

uint16_t right_distance()
{
    return TOFS[2].filteredValue;
}

bool Incline()
{
    mpu6050.update();
    float ax;
    ax = mpu6050.getAngleX();
    return fabs(ax) >= INCLINE_TRESHOLD;
}

