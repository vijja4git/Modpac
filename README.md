# Project Open-Assist 🧠🎙️✋

Name Modpac

Project Open-Assist is an open-source, modular, low-cost smart-hub companion designed to provide hands-free digital utility for individuals with limited mobility, sterile environments, or smart-home monitoring. Powered by a budget-friendly STM32 Nucleo board, the project integrates real-time audio streaming, cloud LLM API connectivity, and edge-based visual gesture recognition into a highly optimized, deterministic firmware stack.

The core philosophy of this project is **strict architectural modularity** and **hardware agnosticism**. Every layer—from bare-metal peripheral drivers to the real-time application tasks—is decoupled, allowing developers to easily swap out sensors, displays, or wireless chips without breaking core business logic.

---

## 🚀 Key Technical Features
*   **Decoupled Driver Architecture:** Clean separation between MCU-specific low-level register abstractions (LL/Bare-Metal) and external component drivers (Displays, Cameras, Mics).
*   **Asynchronous Asymmetrical Pipelines:** Utilizes Direct Memory Access (DMA) with lock-free circular ring buffers and Ping-Pong buffering for continuous audio and visual streaming with zero CPU stalling.
*   **Multithreaded Real-Time Core:** Driven by FreeRTOS to manage concurrent high-priority signal ingest, mid-priority local processing, and low-priority graphical user interface rendering.
*   **Hybrid Edge-Cloud Gateway:** Implements a custom, lightweight binary packet protocol (Header/Payload/CRC) to securely stream audio payloads to a local gateway for cloud AI processing.

## 🛠️ Project Roadmap
*   **Phase 1:** Bare-Metal Core Bring-up & DMA Serial Ring Buffers *(Active/Complete)*
*   **Phase 2:** RTOS Architecture & DMA Audio Pipeline Integration
*   **Phase 3:** Local Gateway Link & Speech-to-Text / LLM API Integration
*   **Phase 4:** DCMI Camera Capture & Frame-Parsing Gesture Recognition
*   **Phase 5:** Fluid DMA Graphic Animations & UI Layer (LVGL)

## 🤝 Contributing
This project is built from the ground up to be highly approachable for contributors! Because of the modular component design, you can easily write and drop in drivers for whatever displays, sensors, or modules you have lying around. 

Check out our `HARDWARE.md` file for a budget-friendly bill of materials (<$30) to get started on physical hardware, or use our Python Hardware-in-the-Loop simulation scripts to test and contribute code variations completely virtually.