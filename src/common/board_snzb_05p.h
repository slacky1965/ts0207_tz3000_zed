#ifndef SRC_COMMON_BOARD_SNZB_05P_H_
#define SRC_COMMON_BOARD_SNZB_05P_H_

#if (BOARD == BOARD_SNZB_05P)

/* Verified hardware configuration: leak is active-high, battery is measured
 * through the internal VBAT ADC channel and re-read on every button press. */
#ifndef LEAK_ACTIVE_HIGH
#define LEAK_ACTIVE_HIGH          1
#endif
#ifndef VBAT_INTERNAL
#define VBAT_INTERNAL             1
#endif
#ifndef BATTERY_ON_BUTTON
#define BATTERY_ON_BUTTON         1
#endif

/* Zbeacon / SONOFF SNZB-05P on EWN-B2568FAT1BA (TLSR8258, 1M flash).
 * Verified on hardware: button PC1 (active low), LED PC4 (active low),
 * leak PB6 active-high with pull-down, battery ADC PB4 (module pin 5).
 * PC5 is not available on this module; PC3 is not ADC-capable in this SDK.
 */

#define ZCL_BASIC_MFG_NAME     {10,'S','l','a','c','k','y','-','D','I','Y'}
#define ZCL_BASIC_MODEL_ID     {14,'S','N','Z','B','-','0','5','P','-','z','-','S','l','D'}

/**************************** Configure UART ***************************************/
#if UART_PRINTF_MODE
#define DEBUG_INFO_TX_PIN       GPIO_PB1
#define DEBUG_BAUDRATE          115200
#endif /* UART_PRINTF_MODE */

/**************************** Configure Battery GPIO ******************************/
/* EWN-8258FAT1BA exposes PB4 (module pin 5) and PB5 (module pin 6) as SAR ADC.
 * PC5 is NOT available on this module; PC3 is not ADC-capable in this SDK.
 * Select with -DBAT_ADC_PB5 (default: PB4).
 */
#if defined(VBAT_PIN_PB1)
#define VOLTAGE_DETECT_PIN      GPIO_PB1
#elif defined(VBAT_PIN_PB7)
#define VOLTAGE_DETECT_PIN      GPIO_PB7
#elif defined(BAT_ADC_PB5)
#define VOLTAGE_DETECT_PIN      GPIO_PB5
#else
#define VOLTAGE_DETECT_PIN      GPIO_PB4
#endif

/* Battery ADC calibration, in percent (100 = as-is).
 * Increase if the reported voltage is lower than the real battery voltage.
 */
#ifndef VBAT_CALIBRATION_PCT
#if defined(VBAT_INTERNAL)
/* Internal VBAT channel is divided internally (~2.64x on this chip). */
#define VBAT_CALIBRATION_PCT     275
#else
#define VBAT_CALIBRATION_PCT     100
#endif
#endif

/********************************* Configure LED ***********************************/
#define LED_ON                  0
#define LED_OFF                 1
#define LED_STATUS              GPIO_PC4
#define PC4_FUNC                AS_GPIO
#define PC4_OUTPUT_ENABLE       ON
#define PC4_INPUT_ENABLE        OFF
#define PC4_DATA_OUT            ON

#define LED1                    LED_STATUS

/*************************** Configure LEAK GPIO ***********************************/
#define WLEAK_GPIO              GPIO_PB6
#define PB6_INPUT_ENABLE        ON
#define PB6_DATA_OUT            OFF
#define PB6_OUTPUT_ENABLE       OFF
#define PB6_FUNC                AS_GPIO
#ifdef LEAK_ACTIVE_HIGH
#define PULL_WAKEUP_SRC_PB6     PM_PIN_PULLDOWN_100K
#else
#define PULL_WAKEUP_SRC_PB6     PM_PIN_PULLUP_10K
#endif

/*************************** Configure KEY GPIO ************************************/
#define MAX_BUTTON_NUM  1

#define BUTTON1                 GPIO_PC1
#define PC1_FUNC                AS_GPIO
#define PC1_OUTPUT_ENABLE       OFF
#define PC1_INPUT_ENABLE        ON
#define PULL_WAKEUP_SRC_PC1     PM_PIN_PULLUP_1M

#define PM_WAKEUP_LEVEL         PM_WAKEUP_LEVEL_LOW // only for KEY

enum {
    VK_SW1 = 0x01,
};

#define KB_MAP_NORMAL   {\
        {VK_SW1,}}

#define KB_MAP_NUM      KB_MAP_NORMAL
#define KB_MAP_FN       KB_MAP_NORMAL

#define KB_DRIVE_PINS  {NULL }
#define KB_SCAN_PINS   {BUTTON1}

#endif /* (BOARD == BOARD_SNZB_05P) */

#endif /* SRC_COMMON_BOARD_SNZB_05P_H_ */
