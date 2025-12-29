/* Implementation file for CAN Protocol */
#include "can.h" /* Include the CAN header file for register usage */

/* Function to initialize CAN Controller 1 */
void can1_init(void) /* Definition of the initialization function */
{
    /* Configure Pin Functionality for CAN1 */
    /* P0.23 = RD1 (CAN1 Receive Data), controlled by PINSEL1 bits [15:14] */
    PINSEL1 &= ~(0x03 << 14); /* Clear bits 14 and 15 to reset P0.23 */
    PINSEL1 |= (1 << 14);     /* Set bit 14 to 1 (Value 01) -> P0.23 = RD1 */

    /* P0.24 = TD1 (CAN1 Transmit Data), controlled by PINSEL1 bits [17:16] */
    PINSEL1 &= ~(0x03 << 16); /* Clear bits 16 and 17 to reset P0.24 */
    PINSEL1 |= (1 << 16);     /* Set bit 16 to 1 (Value 01) -> P0.24 = TD1 */

    /* Configure Acceptance Filter */
    AFMR = 0x02; /* Set Acceptance Filter Mode Register to 2 (Bypass Mode/Accept all messages) */

    /* Put CAN Controller into Reset Mode to Configure Baud Rate */
    C1MOD = 0x01; /* Write 1 to Reset bit in Mode Register to modify configuration */

    /* Configure Baud Rate to 250kbps (Assuming 60MHz PCLK) */
    /* The value depends on VPB divider and Crystal frequency, generic placeholder values */
    C1BTR = 0x001C001D; /* Set Bus Timing Register with calculated values for timing segments */

    /* Return CAN Controller to Normal Operation Mode */
    C1MOD = 0x00; /* Write 0 to Reset bit in Mode Register to enable CAN operation */
}

/* Function to transmit a CAN message */
void can1_tx(CAN_MSG m1) /* Definition of transmit function accepting a CAN_MSG structure */
{
    /* Wait if Transmit Buffer 1 is not released */
    /* Check Transmit Buffer Status bit (bit 2 of GSR) */
    while (!(C1GSR & (1 << 3))); /* Loop infinitely until Bit 3 (TCS1) becomes 1, meaning buffer is free */

    /* Set Transmission Frame Information */
    /* Bit 31: FF (Format Frame), 0 = 11-bit ID, 1 = 29-bit ID */
    /* We mask everything and set DLC (Data Length Code) */
    C1TFI1 = (m1.dlc << 16); /* Write the data length code shifted to bits 16-19 */
    
    /* If RTR (Remote Transmission Request) is set, set the RTR bit */
    if(m1.rtr) /* Check if the message is a remote request */
    {
        C1TFI1 |= (1 << 30); /* Set bit 30 for RTR */
    }

    /* Write the Identifier */
    C1TID1 = m1.id; /* Write the Message ID to the Transmit Identifier register */

    /* Write the Data Payload */
    C1TDA1 = m1.dataA; /* Write the first 4 bytes of data to Data A register */
    C1TDB1 = m1.dataB; /* Write the last 4 bytes of data to Data B register */

    /* Request Transmission */
    C1CMR = 0x21; /* Write 0x21 (STB1 | TR) to Command Register to Select Buffer 1 and Transmit */
}

/* Function to receive a CAN message */
CAN_MSG can1_rx(void) /* Definition of receive function returning a CAN_MSG structure */
{
    CAN_MSG m2; /* Create a local CAN_MSG variable to store received data */
    
    /* Wait until a message is received */
    /* Check Receive Buffer Status (RBS) bit (bit 0 of GSR) */
    while (!(C1GSR & 0x01)); /* Loop infinitely until Bit 0 (RBS) becomes 1, meaning data arrived */

    /* Read the Identifier */
    m2.id = C1RID; /* Read ID from Receive Identifier register and store in structure */

    /* Read the Data Length Code */
    /* Mask bits 16-19 to get DLC and shift right by 16 */
    m2.dlc = (C1RFS >> 16) & 0x0F; /* Extract DLC from Receive Frame Status */

    /* Check for RTR */
    /* Bit 30 of RFS is RTR */
    if (C1RFS & (1 << 30)) /* Check if bit 30 is set */
    {
        m2.rtr = 1; /* Set rtr flag in structure to 1 */
    }
    else /* If bit 30 is not set */
    {
        m2.rtr = 0; /* Set rtr flag in structure to 0 */
    }

    /* Read the Data */
    m2.dataA = C1RDA; /* Read first 4 bytes from Receive Data A register */
    m2.dataB = C1RDB; /* Read last 4 bytes from Receive Data B register */

    /* Release the Receive Buffer */
    C1CMR = 0x04; /* Write 0x04 (RRB) to Command Register to Release Receive Buffer */

    return m2; /* Return the populated CAN_MSG structure */
}
