/**
 ****************************************************************************************************
 * @file        app_lamp_control.c
 * @brief       Board LED based lamp-control demo.
 ****************************************************************************************************
 */

#include "app_lamp_control.h"
#include "main.h"

#define APP_LAMP_LED0_PORT      GPIOG
#define APP_LAMP_LED0_PIN       GPIO_PIN_10
#define APP_LAMP_LED1_PORT      GPIOE
#define APP_LAMP_LED1_PIN       GPIO_PIN_10
#define APP_LAMP_BRIGHT_STEP    20U

static app_lamp_status_t lamp_status;

static void app_lamp_control_write(uint8_t lamp, uint8_t on)
{
    GPIO_PinState pin_state = (on != 0) ? GPIO_PIN_RESET : GPIO_PIN_SET;

    if (lamp == 0U)
    {
        HAL_GPIO_WritePin(APP_LAMP_LED0_PORT, APP_LAMP_LED0_PIN, pin_state);
    }
    else if (lamp == 1U)
    {
        HAL_GPIO_WritePin(APP_LAMP_LED1_PORT, APP_LAMP_LED1_PIN, pin_state);
    }
}

static void app_lamp_control_refresh(void)
{
    uint8_t i;

    for (i = 0; i < APP_LAMP_COUNT; i++)
    {
        app_lamp_control_write(i, (uint8_t)((lamp_status.is_on[i] != 0U) && (lamp_status.brightness[i] > 0U)));
    }
}

void app_lamp_control_init(void)
{
    uint8_t i;

    lamp_status.active_lamp = 0U;
    for (i = 0; i < APP_LAMP_COUNT; i++)
    {
        lamp_status.is_on[i] = 0U;
        lamp_status.brightness[i] = 60U;
    }

    app_lamp_control_refresh();
}

void app_lamp_control_apply(app_control_cmd_t command)
{
    uint8_t lamp = lamp_status.active_lamp;

    switch (command)
    {
    case APP_CONTROL_SELECT:
        lamp_status.is_on[lamp] = (uint8_t)!lamp_status.is_on[lamp];
        break;

    case APP_CONTROL_PREVIOUS:
        lamp_status.active_lamp = (uint8_t)((lamp_status.active_lamp + APP_LAMP_COUNT - 1U) % APP_LAMP_COUNT);
        break;

    case APP_CONTROL_NEXT:
        lamp_status.active_lamp = (uint8_t)((lamp_status.active_lamp + 1U) % APP_LAMP_COUNT);
        break;

    case APP_CONTROL_VALUE_UP:
    case APP_CONTROL_SCROLL_UP:
        if (lamp_status.brightness[lamp] <= (100U - APP_LAMP_BRIGHT_STEP))
        {
            lamp_status.brightness[lamp] = (uint8_t)(lamp_status.brightness[lamp] + APP_LAMP_BRIGHT_STEP);
        }
        else
        {
            lamp_status.brightness[lamp] = 100U;
        }
        lamp_status.is_on[lamp] = 1U;
        break;

    case APP_CONTROL_VALUE_DOWN:
    case APP_CONTROL_SCROLL_DOWN:
        if (lamp_status.brightness[lamp] >= APP_LAMP_BRIGHT_STEP)
        {
            lamp_status.brightness[lamp] = (uint8_t)(lamp_status.brightness[lamp] - APP_LAMP_BRIGHT_STEP);
        }
        else
        {
            lamp_status.brightness[lamp] = 0U;
        }
        lamp_status.is_on[lamp] = (uint8_t)(lamp_status.brightness[lamp] > 0U);
        break;

    default:
        break;
    }

    app_lamp_control_refresh();
}

app_lamp_status_t app_lamp_control_get_status(void)
{
    return lamp_status;
}
