/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : usbd_custom_hid_if.c
  * @version        : v1.0_Cube
  * @brief          : USB Device Custom HID interface file.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usbd_custom_hid_if.h"

/* USER CODE BEGIN INCLUDE */

/* USER CODE END INCLUDE */

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */


/** @addtogroup STM32_USB_OTG_DEVICE_LIBRARY
  * @{
  */

/** @addtogroup USBD_CUSTOM_HID
  * @{
  */

/** @defgroup USBD_CUSTOM_HID_Private_TypesDefinitions
  * @{
  */

/* USER CODE BEGIN PRIVATE_TYPES */

/* USER CODE END PRIVATE_TYPES */

/**
  * @}
  */


/** @defgroup USBD_CUSTOM_HID_Private_Defines
  * @{
  */

/* USER CODE BEGIN PRIVATE_DEFINES */

/* USER CODE END PRIVATE_DEFINES */

/**
  * @}
  */


/** @defgroup USBD_CUSTOM_HID_Private_Macros
  * @{
  */

/* USER CODE BEGIN PRIVATE_MACRO */

/* USER CODE END PRIVATE_MACRO */

/**
  * @}
  */


/** @defgroup USBD_CUSTOM_HID_Private_Variables
  * @{
  */


/*
 * HID GAMEPAD REPORT FORMAT
 *
 * Byte 0 = Left joystick X
 * Byte 1 = Left joystick Y
 * Byte 2 = Right joystick X
 * Byte 3 = Right joystick Y
 * Byte 4 = Buttons 1-8
 * Byte 5 = Buttons 9-16
 *
 * Total input report size = 6 bytes
 *
 * HID report descriptor size = 42 bytes
 */


/** USB HID report descriptor. */
__ALIGN_BEGIN static uint8_t
CUSTOM_HID_ReportDesc_FS[USBD_CUSTOM_HID_REPORT_DESC_SIZE]
__ALIGN_END =
{
    /* Usage Page (Generic Desktop) */
    0x05, 0x01,

    /* Usage (Game Pad) */
    0x09, 0x05,

    /* Collection (Application) */
    0xA1, 0x01,

    /*
     * ----------------------------------------------------
     * FOUR 8-BIT ANALOG AXES
     * ----------------------------------------------------
     */

    /* Logical Minimum (0) */
    0x15, 0x00,

    /* Logical Maximum (255) */
    0x26, 0xFF, 0x00,

    /* Report Size (8 bits) */
    0x75, 0x08,

    /* Report Count (4 axes) */
    0x95, 0x04,

    /* Usage (X) - Left joystick X */
    0x09, 0x30,

    /* Usage (Y) - Left joystick Y */
    0x09, 0x31,

    /* Usage (Rx) - Right joystick X */
    0x09, 0x33,

    /* Usage (Ry) - Right joystick Y */
    0x09, 0x34,

    /* Input (Data, Variable, Absolute) */
    0x81, 0x02,


    /*
     * ----------------------------------------------------
     * SIXTEEN DIGITAL BUTTONS
     * ----------------------------------------------------
     */

    /* Usage Page (Button) */
    0x05, 0x09,

    /* Usage Minimum (Button 1) */
    0x19, 0x01,

    /* Usage Maximum (Button 16) */
    0x29, 0x10,

    /* Logical Minimum (0) */
    0x15, 0x00,

    /* Logical Maximum (1) */
    0x25, 0x01,

    /* Report Size (1 bit) */
    0x75, 0x01,

    /* Report Count (16 buttons) */
    0x95, 0x10,

    /* Input (Data, Variable, Absolute) */
    0x81, 0x02,

    /* End Collection */
    0xC0
};


/* USER CODE BEGIN PRIVATE_VARIABLES */

/* USER CODE END PRIVATE_VARIABLES */

/**
  * @}
  */


/** @defgroup USBD_CUSTOM_HID_Exported_Variables
  * @{
  */

extern USBD_HandleTypeDef hUsbDeviceFS;

/* USER CODE BEGIN EXPORTED_VARIABLES */

/* USER CODE END EXPORTED_VARIABLES */

/**
  * @}
  */


/** @defgroup USBD_CUSTOM_HID_Private_FunctionPrototypes
  * @{
  */

static int8_t CUSTOM_HID_Init_FS(void);

static int8_t CUSTOM_HID_DeInit_FS(void);

static int8_t CUSTOM_HID_OutEvent_FS(
    uint8_t event_idx,
    uint8_t state
);

/**
  * @}
  */


/*
 * USB Custom HID interface callbacks.
 */
USBD_CUSTOM_HID_ItfTypeDef USBD_CustomHID_fops_FS =
{
    CUSTOM_HID_ReportDesc_FS,
    CUSTOM_HID_Init_FS,
    CUSTOM_HID_DeInit_FS,
    CUSTOM_HID_OutEvent_FS
};


/** @defgroup USBD_CUSTOM_HID_Private_Functions
  * @{
  */


/**
  * @brief  Initializes Custom HID interface.
  * @retval USBD_OK
  */
static int8_t CUSTOM_HID_Init_FS(void)
{
    /* USER CODE BEGIN 4 */

    return USBD_OK;

    /* USER CODE END 4 */
}


/**
  * @brief  Deinitializes Custom HID interface.
  * @retval USBD_OK
  */
static int8_t CUSTOM_HID_DeInit_FS(void)
{
    /* USER CODE BEGIN 5 */

    return USBD_OK;

    /* USER CODE END 5 */
}


/**
  * @brief  Handles Custom HID OUT events.
  * @param  event_idx Event index
  * @param  state Event state
  * @retval USBD_OK or USBD_FAIL
  */
static int8_t CUSTOM_HID_OutEvent_FS(
    uint8_t event_idx,
    uint8_t state)
{
    /* USER CODE BEGIN 6 */

    /*
     * Our gamepad currently only needs to SEND data
     * to the PC.
     *
     * These parameters are therefore unused.
     */
    UNUSED(event_idx);
    UNUSED(state);


    /*
     * Prepare the OUT endpoint again in case the host
     * sends an HID output report.
     */
    if (USBD_CUSTOM_HID_ReceivePacket(&hUsbDeviceFS)
        != (uint8_t)USBD_OK)
    {
        return -1;
    }


    return USBD_OK;

    /* USER CODE END 6 */
}


/* USER CODE BEGIN 7 */

/*
 * Optional helper function.
 *
 * main.c can either call this function or call
 * USBD_CUSTOM_HID_SendReport() directly.
 */
int8_t CUSTOM_HID_SendGamepadReport_FS(
    uint8_t *report,
    uint16_t len)
{
    return (int8_t)USBD_CUSTOM_HID_SendReport(
        &hUsbDeviceFS,
        report,
        len
    );
}

/* USER CODE END 7 */


/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */

/* USER CODE END PRIVATE_FUNCTIONS_IMPLEMENTATION */


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
