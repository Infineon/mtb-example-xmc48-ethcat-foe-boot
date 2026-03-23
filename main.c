/*
 * Copyright (C) 2025 Infineon Technologies AG. All rights reserved.
 *
 * Infineon Technologies AG (Infineon) is supplying this software for use with
 * Infineon's microcontrollers.
 * This file can be freely distributed within development tools that are
 * supporting such microcontrollers.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS". NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * INFINEON SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 * ATTENTION:
 * This example demonstrates the ethercat peripheral of XMC 4800. For this purpose an
 * ethercat slave node implemented inside a library is included into this project.
 * This library is for demonstration purpose within this example only and is
 * not certified, not safe and not meant to be used in any other context than here.
 *
 */


/**
 *
 * @brief XMC4800 Relax Kit EtherCat firmware update demo example
 *
 * This example initializes an ethercat slave node and makes only sense to be evaluated with a ethercat host.
 * The example demonstrates how to perform an software update via FoE.
 *
 */

/****************************************************************
* HEADER FILES
***************************************************************/

#include "flashprog.h"
#include "firmwareupdate_SSC.h"
#include "cybsp.h"
#include "cy_utils.h"
#include "mtb_xmc_ecat.h"
#include "XMC_ESCObjects.h"
#include "ecatappl.h"
#include "applInterface.h"

void process_app(TOBJ7000 *OUT_GENERIC, TOBJ6000 *IN_GENERIC);
void SYNC0IRQHandler(void);
void SYNC1IRQHandler(void);

#define MAP2LEVEL(x) ((x==0)?XMC_GPIO_OUTPUT_LEVEL_HIGH:XMC_GPIO_OUTPUT_LEVEL_LOW)

/**
 * @brief process_app
 *
 * Callback called from SSC stack to process I/Os.
 *
 * @input :  OUT_GENERIC: pointer to output structure (host->slave)
 *
 * @output : IN_GENERIC : pointer to input structure (slave->host)
 *
 * @return : none
 *
 */
void process_app(TOBJ7000 *OUT_GENERIC, TOBJ6000 *IN_GENERIC)
{
  /* Check if INIT state is entered, after firmware update was started
   * If yes, trigger system on reset to start bootloader
   */
  if (FWUPDATE_GetDownloadFinished()==1)
  {
    /* Restart in normal bootmode */
    /* Clear the reset cause field for proper reset detection of the ssw */
    XMC_SCU_RESET_ClearDeviceResetReason();
    /* Set normal boot mode */
    XMC_SCU_SetBootMode(XMC_SCU_BOOTMODE_NORMAL);
    /* Trigger power on reset */
    PPB->AIRCR = 1 << PPB_AIRCR_SYSRESETREQ_Pos |0x5FA<<PPB_AIRCR_VECTKEY_Pos | 0x1 << PPB_AIRCR_PRIGROUP_Pos;
  }

  /* OUTPUT PROCESSING */
  /* Check bitfield set by master OUT_GEN_Bit1..8 and set LEDs accordingly */
  XMC_GPIO_SetOutputLevel(CYBSP_LED1_PORT, CYBSP_LED1_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit1));
  XMC_GPIO_SetOutputLevel(CYBSP_LED2_PORT, CYBSP_LED2_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit2));
  XMC_GPIO_SetOutputLevel(CYBSP_LED3_PORT, CYBSP_LED3_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit3));
  XMC_GPIO_SetOutputLevel(CYBSP_LED4_PORT, CYBSP_LED4_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit4));
  XMC_GPIO_SetOutputLevel(CYBSP_LED5_PORT, CYBSP_LED5_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit5));
  XMC_GPIO_SetOutputLevel(CYBSP_LED6_PORT, CYBSP_LED6_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit6));
  XMC_GPIO_SetOutputLevel(CYBSP_LED7_PORT, CYBSP_LED7_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit7));
  XMC_GPIO_SetOutputLevel(CYBSP_LED8_PORT, CYBSP_LED8_PIN, MAP2LEVEL(OUT_GENERIC->OUT_GEN_Bit8));

  /* INPUT PROCESSING */
  /*Check Button 1 and set IN_GEN_Bit1 which is sent to master accordingly*/
  if (XMC_GPIO_GetInput(CYBSP_USER_BTN1_PORT, CYBSP_USER_BTN1_PIN))
      IN_GENERIC->IN_GEN_Bit1 = 1;
  else
      IN_GENERIC->IN_GEN_Bit1 = 0;

  /*Check Button 2 and set IN_GEN_Bit2 which is sent to master accordingly*/
  if (XMC_GPIO_GetInput(CYBSP_USER_BTN2_PORT, CYBSP_USER_BTN2_PIN))
      IN_GENERIC->IN_GEN_Bit2 = 1;
  else
      IN_GENERIC->IN_GEN_Bit2 = 0;

}

void ERU1_2_IRQHandler(void)
{
    SYNC0IRQHandler();  // Call the Sync0 handler
}

void SYNC0IRQHandler(void)
{
    Sync0_Isr();
}

void ERU1_0_IRQHandler(void)
{
    SYNC1IRQHandler();  // Call the Sync1 handler
}

void SYNC1IRQHandler(void)
{
    Sync1_Isr();
}

void mtb_xmc_enable_user_int()
{
    NVIC_EnableIRQ(ECAT_ERU_SYNC0_IRQN);
    NVIC_EnableIRQ(ECAT_ERU_SYNC1_IRQN);
}

/**

 * @brief mtb_xmc_disable_user_int() - Disabling of user specific EtherCAT Interrupt Routines
 *
 * <b>Details of function</b><br>
 * This routine is called from ECAT_APP on request of SSC stack once interrupts (sync1/sync0) need to be disabled
 */
void mtb_xmc_disable_user_int()
{
    NVIC_DisableIRQ(ECAT_ERU_SYNC0_IRQN);
    NVIC_DisableIRQ(ECAT_ERU_SYNC1_IRQN);
}

/**
 * @brief main
 *
 * Initialize all the peripherals, Create and process SSC stack
 *
 * */
int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    mtb_xmc_ecat_init();

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  for( ;; )
  {
    MainLoop();
  }
}

/* [] END OF FILE */
