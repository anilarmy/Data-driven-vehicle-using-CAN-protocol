/* Header file for CAN Protocol implementation */
#ifndef CAN_H  /* Check if CAN_H is not defined */
#define CAN_H  /* Define CAN_H to prevent double inclusion */

/* Include standard integer types */
#include <stdint.h> /* Standard integer types mainly for uint32_t, uint8_t */

/* LPC2129 CAN Register Definitions (Simplified addresses for validity) */
/* In a real environment, you would include "lpc21xx.h" */
/* Defining registers as pointers to volatile memory addresses */

/* CAN Acceptance Filter Mode Register */
#define AFMR (*((volatile unsigned long *) 0xE0038000)) /* Controls the acceptance filter mode */

/* CAN Central Data Register */
#define CANDATA (*((volatile unsigned long *) 0xE0038004)) /* CAN Central Data Register */

/* CAN 1 Mode Register */
#define C1MOD (*((volatile unsigned long *) 0xE0044000)) /* Controls the operating mode of CAN Controller 1 */

/* CAN 1 Command Register */
#define C1CMR (*((volatile unsigned long *) 0xE0044004)) /* Command Register for CAN Controller 1 */

/* CAN 1 Global Status Register */
#define C1GSR (*((volatile unsigned long *) 0xE0044008)) /* Global Status Register for CAN Controller 1 */

/* CAN 1 Interact Status Register */
#define C1ICR (*((volatile unsigned long *) 0xE004400C)) /* Interrupt and Capture Register for CAN Controller 1 */

/* CAN 1 Interrupt Enable Register */
#define C1IER (*((volatile unsigned long *) 0xE0044010)) /* Interrupt Enable Register for CAN Controller 1 */

/* CAN 1 Bus Timing Register */
#define C1BTR (*((volatile unsigned long *) 0xE0044014)) /* Bus Timing Register for CAN Controller 1 */

/* CAN 1 Transmit Buffer 1 - Frame Info */
#define C1TFI1 (*((volatile unsigned long *) 0xE0044020)) /* Transmit Frame Info for Buffer 1 */
/* CAN 1 Transmit Buffer 1 - Identifier */
#define C1TID1 (*((volatile unsigned long *) 0xE0044024)) /* Transmit Identifier for Buffer 1 */
/* CAN 1 Transmit Buffer 1 - Data A (Bytes 0-3) */
#define C1TDA1 (*((volatile unsigned long *) 0xE0044028)) /* Transmit Data A for Buffer 1 */
/* CAN 1 Transmit Buffer 1 - Data B (Bytes 4-7) */
#define C1TDB1 (*((volatile unsigned long *) 0xE004402C)) /* Transmit Data B for Buffer 1 */

/* CAN 1 Receive Buffer - Frame Info */
#define C1RFS (*((volatile unsigned long *) 0xE0044020)) /* Receive Frame Status register */
/* CAN 1 Receive Buffer - Identifier */
#define C1RID (*((volatile unsigned long *) 0xE0044024)) /* Receive Identifier register */
/* CAN 1 Receive Buffer - Data A */
#define C1RDA (*((volatile unsigned long *) 0xE0044028)) /* Receive Data A register */
/* CAN 1 Receive Buffer - Data B */
#define C1RDB (*((volatile unsigned long *) 0xE004402C)) /* Receive Data B register */


/* Pin Connect Block Registers */
#define PINSEL1 (*((volatile unsigned long *) 0xE002C004)) /* Pin Selection Register 1, used for enabling CAN pins */

/* Structure definition for a CAN Message */
typedef struct { /* Define a structure for CAN message variables */
    unsigned int id;       /* Variable to hold the Message ID (11-bit or 29-bit) */
    unsigned int rtr;      /* Variable for Remote Transmission Request bit (0 or 1) */
    unsigned int dlc;      /* Variable for Data Length Code (0 to 8 bytes) */
    unsigned int dataA;    /* Variable for first 4 bytes of data */
    unsigned int dataB;    /* Variable for last 4 bytes of data */
} CAN_MSG; /* Type definition name is CAN_MSG */

/* Function Prototypes */
/* Initialize CAN Controller 1 */
void can1_init(void); /* Prototype for initialization function */
/* Transmit a CAN Message */
void can1_tx(CAN_MSG m1); /* Prototype for transmission function taking a CAN_MSG struct */
/* Receive a CAN Message */
CAN_MSG can1_rx(void); /* Prototype for reception function returning a CAN_MSG struct */

#endif /* End of header file condition */
