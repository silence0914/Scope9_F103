//
// Created by wangm on 2026/12/29.
//

#ifndef SCOPE9_F103_APP_CONFIG_H
#define SCOPE9_F103_APP_CONFIG_H

#define APP_NAME "Scope9"
#define APP_VERSION "V0.1"
#define APP_BOOT_BANNER "BOOT " APP_NAME " " APP_VERSION "\r\n"

/* 启动日志等待 UART 发送完成的最长时间（毫秒）。 */
#define APP_BOOT_UART_TIMEOUT_MS 100U

// led 心跳;
#define APP_LED_HEARTBEAT_PERIOD_MS 500U

// TaskUi刷新周期
#define APP_TASK_UI_REFRESH_PERIOD_MS 100U


#endif //SCOPE9_F103_APP_CONFIG_H
