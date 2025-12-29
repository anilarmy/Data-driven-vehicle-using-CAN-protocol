/* Main Application for Data Driven Vehicle using CAN */
#include "can.h" /* Include local CAN driver header definition */

/* Define a simple delay function */
void delay(unsigned int time) /* Function definition for software time delay */
{
    unsigned int i, j; /* Declare iteration variables i and j */
    for(i = 0; i < time; i++) /* Outer loop running 'time' number of times */
    {
        for(j = 0; j < 1275; j++); /* Inner loop for consuming CPU cycles to create delay */
    }
}

/* Main execution entry point */
int main() /* Standard main function definition */
{
    /* Initialize simulated vehicle sensors */
    unsigned int rpm = 0; /* Initialize RPM variable to 0 */
    unsigned int speed = 0; /* Initialize Speed variable to 0 */
    unsigned int engine_load = 0; /* Initialize Engine Load variable to 0 */
    
    CAN_MSG vehicle_data_msg; /* Declare a CAN message structure instance for holding vehicle data */

    /* Initialize the CAN Controller */
    can1_init(); /* Call the CAN initialization function from driver */

    /* Infinite loop for embedded application */
    while (1) /* Always true condition to run forever */
    {
        /* Simulate Sensor Data Changes */
        rpm += 100; /* Increment RPM by 100 for simulation */
        if (rpm > 8000) /* Check if RPM exceeds max limit of 8000 */
        {
            rpm = 800; /* Reset RPM to idle speed if limit reached */
        }

        speed = rpm / 100 * 2; /* Calculate Speed roughly based on RPM */
        
        engine_load++; /* Increment engine load counter */
        if (engine_load > 100) /* Check if load exceeds 100% */
        {
            engine_load = 0; /* Reset load to 0 */
        }

        /* Prepare CAN Message for Transmission */
        /* Message ID 0x100 for Vehicle Status */
        vehicle_data_msg.id = 0x100; /* Set the message Identifier to 0x100 */
        
        /* standard data frame */
        vehicle_data_msg.rtr = 0; /* Set Remote Transmission Request to 0 (Data Frame) */
        
        /* Data Length Code is 8 bytes */
        vehicle_data_msg.dlc = 8; /* Set Data Length Code to 8 bytes */

        /* Pack data into the 8-byte payload */
        /* 
           Byte 0-1: RPM
           Byte 2: Speed
           Byte 3: Engine Load
           Byte 4-7: Reserved/Zero
        */
        
        /* Packing DataA (Bytes 0-3) */
        /* RPM is 16-bit, occupies lowest 2 bytes. Speed is next byte. Load is 4th byte. */
        /* Structure: [Load][Speed][RPM_High][RPM_Low] in little endian representation of register */
        /* Actually lets keep it simple: */
        /* dataA = (Byte3 << 24) | (Byte2 << 16) | (Byte1 << 8) | Byte0 */
        vehicle_data_msg.dataA = (engine_load << 24) | (speed << 16) | (rpm & 0xFFFF); /* Combine Engine Load, Speed and RPM into first 4 bytes */
        
        /* Packing DataB (Bytes 4-7) */
        vehicle_data_msg.dataB = 0x00000000; /* Set remaining 4 bytes to 0 as padding */

        /* Transmit the CAN Message */
        can1_tx(vehicle_data_msg); /* Call transmit function with the prepared message */

        /* Simple delay to control transmission rate */
        delay(100); /* Delay for approx 100ms before next update */
    }

    return 0; /* Standard return for main, though never reached */
}
