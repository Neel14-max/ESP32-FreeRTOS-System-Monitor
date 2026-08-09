# 🚀 ESP32 Advanced FreeRTOS Multi-Core System Monitor

## 📌 Overview
This project demonstrates a **real-time multi-tasking embedded system** built on the ESP32 using **FreeRTOS**. It highlights advanced RTOS concepts such as multi-core execution, inter-task communication, synchronization, and deterministic scheduling.

The system uses a modular and scalable design where multiple tasks run concurrently across both CPU cores. Communication is handled using queues and event groups, while a centralized logger ensures safe and structured serial output.

---

## 📁 Project Structure

```
ESP32-FreeRTOS-System-Monitor/
│
├── src/
│   └── main.cpp
│
├── include/
│   └── config.h
│
├── README.md
└── license
```

---

## ⚡ Features
- 🧵 Multi-core task execution (ESP32 dual-core)
- ⏱ Deterministic timing using `vTaskDelayUntil()`
- 🔄 Queue-based logging system
- 🧠 Event groups for system state tracking
- 🔒 Mutex for safe shared resource access
- 📊 Real-time monitoring (heap, uptime, CPU core)
- 🔥 CPU load simulation task

---

## 🧩 System Architecture

Tasks communicate through a queue:

Tasks → Queue → Logger Task → Serial Monitor

---

## 🧵 Tasks Description

| Task     | Description |
|----------|--------------|
| LED Task | Toggles LED every 500ms with precise timing |
| Heartbeat Task | Indicates system is alive |
| Monitor Task | Displays system status |
| Load Task | Simulates CPU load |
| Logger Task | Handles all serial output |

---

## 🛠 Technologies Used
- ESP32
- FreeRTOS
- Arduino Framework

---

## ▶️ How to Run

### Arduino IDE
1. Select ESP32 board
2. Upload the code
3. Open Serial Monitor (115200 baud)

---

## 📊 Sample Output

[5000 ms][INFO] [LED] Toggled  
[6000 ms][INFO] [Heartbeat] System Alive  

===== SYSTEM STATUS =====  
Uptime : 3 sec  
LED    : ON  
System : RUNNING  
Heap   : 240000 bytes  
Core   : 1  
=========================  

---

## 🧠 Key Concepts
- Difference between `vTaskDelay()` and `vTaskDelayUntil()`
- RTOS scheduling and synchronization
- Queue-based communication
- Multi-core task management

---

## 📈 Future Improvements
- Web dashboard
- Firebase / MQTT integration
- Power BI visualization
- SD card logging
- ESP-IDF version

---

## 👨‍💻 Author
Neel Raval  
