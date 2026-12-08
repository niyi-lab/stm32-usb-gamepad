#include "main.h"
#include "usb_device.h"
#include "usbd_customhid.h"

/* ADC ----------------------------------------------------------------------*/

ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;

/* USB handle created by CubeMX */
extern USBD_HandleTypeDef hUsbDeviceFS;


/* ADC DMA buffer ------------------------------------------------------------*/

/*
 * adcValues[0] = PA0 = Left X
 * adcValues[1] = PA1 = Left Y
 * adcValues[2] = PA2 = Right X
 * adcValues[3] = PA3 = Right Y
 */
volatile uint16_t adcValues[4] = {0, 0, 0, 0};


/* Controller values ---------------------------------------------------------*/

volatile uint8_t leftX  = 128;
volatile uint8_t leftY  = 128;

volatile uint8_t rightX = 128;
volatile uint8_t rightY = 128;

volatile uint16_t buttons = 0;


/* Function prototypes -------------------------------------------------------*/

void SystemClock_Config(void);

static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_ADC1_Init(void);

static uint16_t Read_Buttons(void);


/* --------------------------------------------------------------------------*/
/* Read all controller buttons                                               */
/* --------------------------------------------------------------------------*/

static uint16_t Read_Buttons(void)
{
    uint16_t value = 0;

    /*
     * All buttons use internal pull-ups.
     *
     * Released = HIGH
     * Pressed  = LOW
     */


    /* A */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET)
    {
        value |= (1U << 0);
    }


    /* B */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET)
    {
        value |= (1U << 1);
    }


    /* X */
    /* X */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5) == GPIO_PIN_RESET)
    {
        value |= (1U << 2);
    }


    /* Y */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10) == GPIO_PIN_RESET)
    {
        value |= (1U << 3);
    }


    /* D-Pad Up */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET)
    {
        value |= (1U << 4);
    }


    /* D-Pad Down */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_RESET)
    {
        value |= (1U << 5);
    }


    /* D-Pad Left */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET)
    {
        value |= (1U << 6);
    }


    /* D-Pad Right */
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_RESET)
    {
        value |= (1U << 7);
    }


    /* L1 */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
    {
        value |= (1U << 8);
    }


    /* L2 */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET)
    {
        value |= (1U << 9);
    }


    /* R1 */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) == GPIO_PIN_RESET)
    {
        value |= (1U << 10);
    }


    /* R2 */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET)
    {
        value |= (1U << 11);
    }


    /* L3 - Left joystick push */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8) == GPIO_PIN_RESET)
    {
        value |= (1U << 12);
    }


    /* R3 - Right joystick push */
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9) == GPIO_PIN_RESET)
    {
        value |= (1U << 13);
    }


    return value;
}


/* --------------------------------------------------------------------------*/
/* Main                                                                      */
/* --------------------------------------------------------------------------*/

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_DMA_Init();
    MX_ADC1_Init();

    MX_USB_DEVICE_Init();


    /*
     * Start continuous ADC + DMA.
     *
     * DMA continuously updates:
     *
     * adcValues[0]
     * adcValues[1]
     * adcValues[2]
     * adcValues[3]
     */
    if (HAL_ADC_Start_DMA(
            &hadc1,
            (uint32_t *)adcValues,
            4) != HAL_OK)
    {
        Error_Handler();
    }


    while (1)
    {
        /*
         * ADC gives:
         *
         * 0 to 4095
         *
         * Shift right 4:
         *
         * 0 to 255
         */


        /* -------------------------------------------------- */
        /* LEFT JOYSTICK                                      */
        /* -------------------------------------------------- */

        /*
         * PA0 / A0
         * Physical X axis
         */
        leftX = (uint8_t)(adcValues[0] >> 4);


        /*
         * PA1 / A1
         * Physical Y axis
         *
         * Y is inverted because of joystick orientation.
         */
        leftY = 255U - (uint8_t)(adcValues[1] >> 4);



        /* -------------------------------------------------- */
        /* RIGHT JOYSTICK                                     */
        /* -------------------------------------------------- */

        /*
         * PA2 / A2
         * Physical X axis
         */
        rightX = (uint8_t)(adcValues[2] >> 4);


        /*
         * PA3 / A3
         * Physical Y axis
         *
         * Also inverted.
         */
        rightY = 255U - (uint8_t)(adcValues[3] >> 4);



        /* -------------------------------------------------- */
        /* BUTTONS                                            */
        /* -------------------------------------------------- */

        buttons = Read_Buttons();



        /* -------------------------------------------------- */
        /* USB HID REPORT                                     */
        /* -------------------------------------------------- */

        /*
         * Our HID descriptor expects exactly 6 bytes:
         *
         * Byte 0 = Left X
         * Byte 1 = Left Y
         * Byte 2 = Right X
         * Byte 3 = Right Y
         * Byte 4 = Buttons 1-8
         * Byte 5 = Buttons 9-16
         */

        uint8_t report[6];


        report[0] = leftX;

        report[1] = leftY;

        report[2] = rightX;

        report[3] = rightY;


        report[4] =
            (uint8_t)(buttons & 0xFFU);


        report[5] =
            (uint8_t)((buttons >> 8) & 0xFFU);



        /*
         * Send report to Windows.
         */
        USBD_CUSTOM_HID_SendReport(
            &hUsbDeviceFS,
            report,
            sizeof(report)
        );


        /*
         * Approximately 200 reports per second.
         */
        HAL_Delay(5);
    }
}


/* --------------------------------------------------------------------------*/
/* Clock                                                                     */
/* --------------------------------------------------------------------------*/

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};

    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};


    __HAL_RCC_PWR_CLK_ENABLE();


    __HAL_PWR_VOLTAGESCALING_CONFIG(
        PWR_REGULATOR_VOLTAGE_SCALE1
    );


    /*
     * Black Pill external crystal = 25 MHz.
     */
    RCC_OscInitStruct.OscillatorType =
        RCC_OSCILLATORTYPE_HSE;


    RCC_OscInitStruct.HSEState =
        RCC_HSE_ON;


    RCC_OscInitStruct.PLL.PLLState =
        RCC_PLL_ON;


    RCC_OscInitStruct.PLL.PLLSource =
        RCC_PLLSOURCE_HSE;


    /*
     * 25 MHz / 25 = 1 MHz
     *
     * 1 MHz x 192 = 192 MHz
     *
     * /2 = 96 MHz CPU
     *
     * /4 = 48 MHz USB
     */
    RCC_OscInitStruct.PLL.PLLM = 25;

    RCC_OscInitStruct.PLL.PLLN = 192;

    RCC_OscInitStruct.PLL.PLLP =
        RCC_PLLP_DIV2;

    RCC_OscInitStruct.PLL.PLLQ = 4;


    if (HAL_RCC_OscConfig(
            &RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }


    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;


    RCC_ClkInitStruct.SYSCLKSource =
        RCC_SYSCLKSOURCE_PLLCLK;


    RCC_ClkInitStruct.AHBCLKDivider =
        RCC_SYSCLK_DIV1;


    RCC_ClkInitStruct.APB1CLKDivider =
        RCC_HCLK_DIV2;


    RCC_ClkInitStruct.APB2CLKDivider =
        RCC_HCLK_DIV1;


    if (HAL_RCC_ClockConfig(
            &RCC_ClkInitStruct,
            FLASH_LATENCY_3) != HAL_OK)
    {
        Error_Handler();
    }
}


/* --------------------------------------------------------------------------*/
/* ADC                                                                       */
/* --------------------------------------------------------------------------*/

static void MX_ADC1_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};


    hadc1.Instance = ADC1;


    hadc1.Init.ClockPrescaler =
        ADC_CLOCK_SYNC_PCLK_DIV4;


    hadc1.Init.Resolution =
        ADC_RESOLUTION_12B;


    hadc1.Init.ScanConvMode =
        ENABLE;


    hadc1.Init.ContinuousConvMode =
        ENABLE;


    hadc1.Init.DiscontinuousConvMode =
        DISABLE;


    hadc1.Init.NbrOfDiscConversion =
        0;


    hadc1.Init.ExternalTrigConvEdge =
        ADC_EXTERNALTRIGCONVEDGE_NONE;


    hadc1.Init.ExternalTrigConv =
        ADC_SOFTWARE_START;


    hadc1.Init.DataAlign =
        ADC_DATAALIGN_RIGHT;


    hadc1.Init.NbrOfConversion =
        4;


    hadc1.Init.DMAContinuousRequests =
        ENABLE;


    hadc1.Init.EOCSelection =
        ADC_EOC_SEQ_CONV;


    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }


    /* -------------------------------------------------- */
    /* Rank 1 - PA0 - Left X                              */
    /* -------------------------------------------------- */

    sConfig.Channel =
        ADC_CHANNEL_0;


    sConfig.Rank =
        1;


    sConfig.SamplingTime =
        ADC_SAMPLETIME_84CYCLES;


    if (HAL_ADC_ConfigChannel(
            &hadc1,
            &sConfig) != HAL_OK)
    {
        Error_Handler();
    }


    /* -------------------------------------------------- */
    /* Rank 2 - PA1 - Left Y                              */
    /* -------------------------------------------------- */

    sConfig.Channel =
        ADC_CHANNEL_1;


    sConfig.Rank =
        2;


    if (HAL_ADC_ConfigChannel(
            &hadc1,
            &sConfig) != HAL_OK)
    {
        Error_Handler();
    }


    /* -------------------------------------------------- */
    /* Rank 3 - PA2 - Right X                             */
    /* -------------------------------------------------- */

    sConfig.Channel =
        ADC_CHANNEL_2;


    sConfig.Rank =
        3;


    if (HAL_ADC_ConfigChannel(
            &hadc1,
            &sConfig) != HAL_OK)
    {
        Error_Handler();
    }


    /* -------------------------------------------------- */
    /* Rank 4 - PA3 - Right Y                             */
    /* -------------------------------------------------- */

    sConfig.Channel =
        ADC_CHANNEL_3;


    sConfig.Rank =
        4;


    if (HAL_ADC_ConfigChannel(
            &hadc1,
            &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}


/* --------------------------------------------------------------------------*/
/* DMA                                                                       */
/* --------------------------------------------------------------------------*/

static void MX_DMA_Init(void)
{
    __HAL_RCC_DMA2_CLK_ENABLE();


    HAL_NVIC_SetPriority(
        DMA2_Stream0_IRQn,
        0,
        0
    );


    HAL_NVIC_EnableIRQ(
        DMA2_Stream0_IRQn
    );
}


/* --------------------------------------------------------------------------*/
/* GPIO                                                                      */
/* --------------------------------------------------------------------------*/

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};


    __HAL_RCC_GPIOA_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();

    __HAL_RCC_GPIOH_CLK_ENABLE();


    /*
     * PA4 = L1
     * PA5 = L2
     * PA6 = R1
     * PA7 = R2
     * PA8 = L3
     * PA9 = R3
     */
    GPIO_InitStruct.Pin =
        GPIO_PIN_4 |
        GPIO_PIN_5 |
        GPIO_PIN_6 |
        GPIO_PIN_7 |
        GPIO_PIN_8 |
        GPIO_PIN_9;


    GPIO_InitStruct.Mode =
        GPIO_MODE_INPUT;


    GPIO_InitStruct.Pull =
        GPIO_PULLUP;


    HAL_GPIO_Init(
        GPIOA,
        &GPIO_InitStruct
    );


    /*
     * PB0  = A
     * PB1  = B
     * PB2  = X
     * PB10 = Y
     */
    GPIO_InitStruct.Pin =
        GPIO_PIN_0 |
        GPIO_PIN_1 |
        GPIO_PIN_5 |
        GPIO_PIN_10;

    GPIO_InitStruct.Mode =
        GPIO_MODE_INPUT;


    GPIO_InitStruct.Pull =
        GPIO_PULLUP;


    HAL_GPIO_Init(
        GPIOB,
        &GPIO_InitStruct
    );


    /*
     * PB12 = D-pad Up
     * PB13 = D-pad Down
     * PB14 = D-pad Left
     * PB15 = D-pad Right
     */
    GPIO_InitStruct.Pin =
        GPIO_PIN_12 |
        GPIO_PIN_13 |
        GPIO_PIN_14 |
        GPIO_PIN_15;


    GPIO_InitStruct.Mode =
        GPIO_MODE_INPUT;


    GPIO_InitStruct.Pull =
        GPIO_PULLUP;


    HAL_GPIO_Init(
        GPIOB,
        &GPIO_InitStruct
    );
}


/* --------------------------------------------------------------------------*/
/* Error Handler                                                             */
/* --------------------------------------------------------------------------*/

void Error_Handler(void)
{
    __disable_irq();


    while (1)
    {
    }
}


#ifdef USE_FULL_ASSERT

void assert_failed(
    uint8_t *file,
    uint32_t line)
{
}

#endif
