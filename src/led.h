#ifndef LED_H
#define LED_H

#define LED_ON cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, true);
#define LED_OFF cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, false);

#endif //LED_H
