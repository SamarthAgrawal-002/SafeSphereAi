# Safe Sphere - AI for Social Good

## Overview

**Safe Sphere** is an innovative safety device designed to address the global issue of personal safety, focusing particularly on women and children. Developed by **Team Safe India** — *Samarth Agrawal, Divesh Raj, and Arindam Roy* — the project combines hardware components with AI-powered software to deliver **real-time tracking, threat detection, and emergency response capabilities**.

By integrating **ESP32, GPS, GSM, sensors, and AI algorithms**, Safe Sphere empowers individuals to proactively protect themselves and enables quicker intervention during emergencies.

---

## Problem Statement

Despite advances in technology, incidents of **violence, harassment, and abduction** remain widespread. Current safety measures are often **reactive** rather than **proactive**, with delayed responses from law enforcement or families. Safe Sphere addresses this gap by providing:

* Continuous real-time monitoring
* Early detection of potential threats
* Immediate communication with trusted contacts and authorities

---

## Proposed Solution

Safe Sphere merges **hardware** and **AI software** to create a proactive safety device:

* **ESP32 Microcontroller** – processes sensor data and controls device logic
* **GPS Module** – tracks real-time location
* **GSM Module** – enables SMS alerts and emergency calls
* **Microphone + AI Models** – detects distress sounds or suspicious audio patterns
* **LED Sensors** – provide visual feedback/status alerts

### Key Features

* 📍 **Real-Time Location Tracking**
* 🛰️ **Geofencing Alerts** (custom safe/unsafe zones)
* 🎤 **Voice & Distress Signal Detection**
* 📡 **Instant Alerts via SMS & Call**
* 📊 **Location History & Average Movement Tracking**
* 📱 **Companion Mobile App** (Android/Thunkable) for settings and notifications

---

## Implementation

1. **Hardware Integration**

   * GPS + GSM modules wired to ESP32
   * Sensors and microphone linked for audio input

2. **Software & AI**

   * TensorFlow models for voice and threat detection
   * Microcontroller firmware for real-time response
   * Data encryption for secure communication

3. **Mobile Application**

   * Geofencing configuration
   * Location history visualization
   * Emergency alerts & notifications

---

## Ethical Considerations

Safe Sphere is built with **responsibility and fairness** in mind:

* 🔒 **Privacy First** – Encryption & consent-based data collection
* ⚖️ **Bias-Free AI** – Regular audits to ensure fairness in threat detection
* ✅ **Transparency** – Clear explanations of AI decision-making
* 🛡️ **User Protection** – Safeguards against misuse and data breaches



How It Works

1. Device continuously monitors GPS + audio environment
2. AI detects anomalies like distress voices, raised tones, or unsafe movements
3. If a threat is identified:

   * Immediate **SMS/Call alerts** to trusted contacts
   * Location shared with **law enforcement** if configured
   * User receives **LED + app notifications**

Future Enhancements

* 🌐 Cloud integration for secure data backup
* 🔔 AI-based predictive alerts for high-risk areas
* 🕵️ Panic mode with hidden activation (gesture/voice trigger)
* 🌍 Multilingual audio recognition for wider accessibility



Team
* Samarth Agrawal
* Divesh Raj

License

This project is licensed under the **MIT License** – free to use, modify, and distribute with proper attribution.
