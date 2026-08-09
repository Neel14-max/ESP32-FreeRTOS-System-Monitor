#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"

// ----------------------------
// Pin Definitions
// ----------------------------
#define LED_PIN 2

// ----------------------------
// Event Group Bits
// ----------------------------
#define SYSTEM_RUNNING   (1 << 0)
#define LED_STATUS       (1 << 1)

// ----------------------------
// Global Handles
// ----------------------------
SemaphoreHandle_t serialMutex;
QueueHandle_t logQueue;
EventGroupHandle_t systemEvents;

// ----------------------------
// Log Structure (Reduced Size)
// ----------------------------
typedef struct {
    char message[80];   // reduced for heap safety
} LogMessage;

// ----------------------------
// Send Log Function
// ----------------------------
void sendLog(const char *msg, const char *level = "INFO")
{
    LogMessage log;

    snprintf(log.message, sizeof(log.message),
             "[%lu ms][%s] %s",
             millis(), level, msg);

    xQueueSend(logQueue, &log, 0);  // non-blocking (safe)
}

// ----------------------------
// Logger Task (Rate Controlled)
// ----------------------------
void LoggerTask(void *parameter)
{
    LogMessage log;

    while (1)
    {
        if (xQueueReceive(logQueue, &log, portMAX_DELAY))
        {
            if (xSemaphoreTake(serialMutex, portMAX_DELAY))
            {
                Serial.println(log.message);
                xSemaphoreGive(serialMutex);
            }

            // Control printing speed
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }
}

// ----------------------------
// LED Task (FIXED TIMING)
// ----------------------------
void LEDTask(void *parameter)
{
    pinMode(LED_PIN, OUTPUT);

    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(500);  // exact 500ms

    while (1)
    {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN));

        if (digitalRead(LED_PIN))
            xEventGroupSetBits(systemEvents, LED_STATUS);
        else
            xEventGroupClearBits(systemEvents, LED_STATUS);

        sendLog("[LED] Toggled");

        // 🔥 PERFECT PERIODIC EXECUTION
        vTaskDelayUntil(&lastWakeTime, period);
    }
}

// ----------------------------
// Heartbeat Task (STABLE)
// ----------------------------
void HeartbeatTask(void *parameter)
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(1000);

    while (1)
    {
        sendLog("[Heartbeat] System Alive");
        xEventGroupSetBits(systemEvents, SYSTEM_RUNNING);

        vTaskDelayUntil(&lastWakeTime, period);
    }
}

// ----------------------------
// CPU Load Task
// ----------------------------
void LoadTask(void *parameter)
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(1000);

    while (1)
    {
        for (volatile int i = 0; i < 500000; i++); // reduced load

        sendLog("[Load] CPU Task Executed");

        vTaskDelayUntil(&lastWakeTime, period);
    }
}

// ----------------------------
// Monitor Task
// ----------------------------
void MonitorTask(void *parameter)
{
    uint32_t uptime = 0;

    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(3000);

    while (1)
    {
        uptime++;

        EventBits_t bits = xEventGroupGetBits(systemEvents);

        char buffer[150];

        snprintf(buffer, sizeof(buffer),
                 "\n===== SYSTEM STATUS =====\n"
                 "Uptime : %lu sec\n"
                 "LED    : %s\n"
                 "System : %s\n"
                 "Heap   : %d bytes\n"
                 "Core   : %d\n"
                 "=========================",
                 uptime,
                 (bits & LED_STATUS) ? "ON" : "OFF",
                 (bits & SYSTEM_RUNNING) ? "RUNNING" : "STOPPED",
                 ESP.getFreeHeap(),
                 xPortGetCoreID());

        sendLog(buffer);

        vTaskDelayUntil(&lastWakeTime, period);
    }
}

// ----------------------------
// Setup
// ----------------------------
void setup()
{
    Serial.begin(115200);

    serialMutex = xSemaphoreCreateMutex();
    logQueue = xQueueCreate(10, sizeof(LogMessage));  // reduced size
    systemEvents = xEventGroupCreate();

    // ----------------------------
    // Task Creation
    // ----------------------------

    xTaskCreatePinnedToCore(LoggerTask, "Logger", 4096, NULL, 3, NULL, 1);

    xTaskCreatePinnedToCore(LEDTask, "LED", 2048, NULL, 2, NULL, 0);

    xTaskCreatePinnedToCore(HeartbeatTask, "Heartbeat", 2048, NULL, 1, NULL, 1);

    xTaskCreatePinnedToCore(MonitorTask, "Monitor", 4096, NULL, 3, NULL, 1);

    xTaskCreatePinnedToCore(LoadTask, "Load", 2048, NULL, 1, NULL, 0);
}

// ----------------------------
// Loop
// ----------------------------
void loop()
{
}