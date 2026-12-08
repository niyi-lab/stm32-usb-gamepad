/**
  ******************************************************************************
  * @file    usbd_customhid.h
  * @author  MCD Application Team
  * @brief   Header file for the usbd_customhid.c file.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2015 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */


/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USB_CUSTOMHID_H
#define __USB_CUSTOMHID_H


#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/

#include "usbd_ioreq.h"


/** @addtogroup STM32_USB_DEVICE_LIBRARY
  * @{
  */


/** @defgroup USBD_CUSTOM_HID
  * @brief This file is the Header file for USBD_customhid.c
  * @{
  */


/** @defgroup USBD_CUSTOM_HID_Exported_Defines
  * @{
  */


/*
 * USB HID IN endpoint address.
 *
 * 0x81 means:
 * Endpoint 1
 * Direction = Device -> PC
 */
#ifndef CUSTOM_HID_EPIN_ADDR
#define CUSTOM_HID_EPIN_ADDR                         0x81U
#endif


/*
 * USB HID IN endpoint packet size.
 *
 * Our gamepad sends:
 *
 * Byte 0 = Left X
 * Byte 1 = Left Y
 * Byte 2 = Right X
 * Byte 3 = Right Y
 * Byte 4 = Buttons 1-8
 * Byte 5 = Buttons 9-16
 *
 * Total = 6 bytes
 */
#ifndef CUSTOM_HID_EPIN_SIZE
#define CUSTOM_HID_EPIN_SIZE                         0x06U
#endif


/*
 * USB HID OUT endpoint address.
 *
 * We are not currently using controller output
 * such as vibration or LEDs.
 */
#ifndef CUSTOM_HID_EPOUT_ADDR
#define CUSTOM_HID_EPOUT_ADDR                        0x01U
#endif


/*
 * OUT endpoint can remain at the CubeMX default
 * because our controller currently only sends input.
 */
#ifndef CUSTOM_HID_EPOUT_SIZE
#define CUSTOM_HID_EPOUT_SIZE                        0x02U
#endif


/*
 * USB Custom HID configuration descriptor size.
 *
 * Leave this value unchanged.
 */
#define USB_CUSTOM_HID_CONFIG_DESC_SIZ                41U


/*
 * Standard HID descriptor size.
 *
 * Leave unchanged.
 */
#define USB_CUSTOM_HID_DESC_SIZ                       9U


/*
 * High-speed polling interval.
 *
 * Not important for our Full-Speed controller,
 * but leave the generated setting.
 */
#ifndef CUSTOM_HID_HS_BINTERVAL
#define CUSTOM_HID_HS_BINTERVAL                      0x05U
#endif


/*
 * Full-Speed interrupt polling interval.
 *
 * 0x05 = 5 ms.
 */
#ifndef CUSTOM_HID_FS_BINTERVAL
#define CUSTOM_HID_FS_BINTERVAL                      0x05U
#endif


/*
 * OUT report buffer.
 *
 * We are not currently using HID output reports,
 * so this can stay at the default value.
 */
#ifndef USBD_CUSTOMHID_OUTREPORT_BUF_SIZE
#define USBD_CUSTOMHID_OUTREPORT_BUF_SIZE             0x02U
#endif


/*
 * IMPORTANT
 *
 * Length of our HID Gamepad Report Descriptor.
 *
 * The descriptor inside usbd_custom_hid_if.c
 * contains exactly 42 bytes.
 */
#ifndef USBD_CUSTOM_HID_REPORT_DESC_SIZE
#define USBD_CUSTOM_HID_REPORT_DESC_SIZE              42U
#endif


/*
 * HID descriptor types.
 */
#define CUSTOM_HID_DESCRIPTOR_TYPE                    0x21U
#define CUSTOM_HID_REPORT_DESC                        0x22U


/*
 * HID class requests.
 */
#define CUSTOM_HID_REQ_SET_PROTOCOL                   0x0BU
#define CUSTOM_HID_REQ_GET_PROTOCOL                   0x03U
#define CUSTOM_HID_REQ_SET_IDLE                       0x0AU
#define CUSTOM_HID_REQ_GET_IDLE                       0x02U
#define CUSTOM_HID_REQ_SET_REPORT                     0x09U
#define CUSTOM_HID_REQ_GET_REPORT                     0x01U


/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_TypesDefinitions
  * @{
  */


/*
 * Current state of the HID IN endpoint.
 */
typedef enum
{
    CUSTOM_HID_IDLE = 0U,
    CUSTOM_HID_BUSY

} CUSTOM_HID_StateTypeDef;


/*
 * Custom HID interface callbacks.
 */
typedef struct _USBD_CUSTOM_HID_Itf
{
    /*
     * Pointer to HID report descriptor.
     */
    uint8_t *pReport;


#ifdef USBD_CUSTOMHID_REPORT_DESC_SIZE_ENABLED

    /*
     * Runtime report descriptor length.
     */
    uint16_t wReportDescLen;

#endif


    /*
     * Initialize HID interface.
     */
    int8_t (*Init)(void);


    /*
     * Deinitialize HID interface.
     */
    int8_t (*DeInit)(void);


#ifdef USBD_CUSTOMHID_REPORT_BUFFER_EVENT_ENABLED

    /*
     * Receive entire output report.
     */
    int8_t (*OutEvent)(uint8_t *report_buffer);

#else

    /*
     * Standard CubeMX output event callback.
     */
    int8_t (*OutEvent)(
        uint8_t event_idx,
        uint8_t state
    );

#endif


#ifdef USBD_CUSTOMHID_CTRL_REQ_COMPLETE_CALLBACK_ENABLED

    int8_t (*CtrlReqComplete)(
        uint8_t request,
        uint16_t wLength
    );

#endif


#ifdef USBD_CUSTOMHID_CTRL_REQ_GET_REPORT_ENABLED

    uint8_t *(*GetReport)(
        uint16_t *ReportLength
    );

#endif


} USBD_CUSTOM_HID_ItfTypeDef;


/*
 * Internal Custom HID class state.
 */
typedef struct
{
    /*
     * Buffer for OUT reports from the PC.
     */
    uint8_t Report_buf[
        USBD_CUSTOMHID_OUTREPORT_BUF_SIZE
    ];


    /*
     * HID protocol.
     */
    uint32_t Protocol;


    /*
     * HID idle state.
     */
    uint32_t IdleState;


    /*
     * Alternate USB interface setting.
     */
    uint32_t AltSetting;


    /*
     * Indicates whether an OUT report is available.
     */
    uint32_t IsReportAvailable;


    /*
     * Current HID IN endpoint state.
     */
    CUSTOM_HID_StateTypeDef state;


} USBD_CUSTOM_HID_HandleTypeDef;


/*
 * HID Class specification version 1.1
 * Section 6.2.1 HID Descriptor.
 */
typedef struct
{
    uint8_t  bLength;

    uint8_t  bDescriptorTypeCHID;

    uint16_t bcdCUSTOM_HID;

    uint8_t  bCountryCode;

    uint8_t  bNumDescriptors;

    uint8_t  bDescriptorType;

    uint16_t wItemLength;

} __PACKED USBD_DescTypeDef;


/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_Macros
  * @{
  */


/**
  * @}
  */


/** @defgroup USBD_CORE_Exported_Variables
  * @{
  */


/*
 * USB Custom HID class structure.
 */
extern USBD_ClassTypeDef USBD_CUSTOM_HID;


/*
 * Alias used by USB Device initialization.
 */
#define USBD_CUSTOM_HID_CLASS &USBD_CUSTOM_HID


/**
  * @}
  */


/** @defgroup USB_CORE_Exported_Functions
  * @{
  */


/*
 * Send HID input report to PC.
 */
#ifdef USE_USBD_COMPOSITE

uint8_t USBD_CUSTOM_HID_SendReport(
    USBD_HandleTypeDef *pdev,
    uint8_t *report,
    uint16_t len,
    uint8_t ClassId
);

#else

uint8_t USBD_CUSTOM_HID_SendReport(
    USBD_HandleTypeDef *pdev,
    uint8_t *report,
    uint16_t len
);

#endif


/*
 * Prepare the HID OUT endpoint to receive
 * another report from the PC.
 */
uint8_t USBD_CUSTOM_HID_ReceivePacket(
    USBD_HandleTypeDef *pdev
);


/*
 * Register the Custom HID interface.
 */
uint8_t USBD_CUSTOM_HID_RegisterInterface(
    USBD_HandleTypeDef *pdev,
    USBD_CUSTOM_HID_ItfTypeDef *fops
);


/**
  * @}
  */


#ifdef __cplusplus
}
#endif


#endif /* __USB_CUSTOMHID_H */


/**
  * @}
  */


/**
  * @}
  */
