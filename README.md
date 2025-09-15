# 🌿 Automatic Plant Watering System using Arduino  

In modern agriculture and home gardening, efficient water management is crucial for sustainability and reducing water wastage. This project presents a **cost-effective and user-friendly solution** for automating plant irrigation using an **Arduino UNO** and soil moisture sensing.  

The system ensures plants are watered **only when necessary**, reducing manual intervention, conserving water, and promoting healthier plant growth. It is scalable and can be enhanced with IoT or renewable energy sources, making it an ideal starting point for **smart irrigation systems**.  

---

## 📂 Features  
- 🌱 **Automatic watering** when soil moisture is low.  
- 💧 **Bucket water level check** using ultrasonic sensor + LED indicator.  
- 🌡️ **Environmental monitoring** (temperature & humidity via BME280).  
- 📟 **OLED display** for real-time values (soil moisture, temp, humidity).  
- 🔔 **Piezo buzzer alert** when watering is complete.  
- 🔋 Powered by rechargeable battery (future upgrade: solar).  

---

## ⚙️ Components Used  
- Arduino UNO  
- Soil Moisture Sensor (Gravity Analog)  
- Water Pump + Relay Module (JQC-3FF-S-Z)  
- Ultrasonic Sensor (HC-SR04)  
- OLED Display (I2C)  
- BME280 / BMP280 Sensor (Temperature & Humidity)  
- Piezo Speaker  
- Resistor (330 ohm)  
- Blue LED  
- Breadboard + Wires  
- Rechargeable Battery  

---

## 🛠️ Working Principle  

### **Step 1 – Watering**  
- Soil moisture sensor reads values every 60 seconds.  
- If reading `< 300` → Soil is dry → Pump is activated.  
- Relay module controls pump → Waters plant.  
- Piezo buzzer notifies when watering completes.  

### **Step 2 – Bucket Water Check**  
- Ultrasonic sensor measures water level in bucket.  
- If water level `< 2 cm` → Blue LED turns **ON** (bucket empty).  
- Otherwise, LED remains **OFF**.  

### **Step 3 – Growing Conditions**  
- BME280 sensor measures **temperature** and **humidity**.  
- OLED display shows:  
  - Soil Moisture  
  - Temperature  
  - Humidity  

---

## 🔌 Circuit Diagram  
<img width="796" height="561" alt="image" src="https://github.com/user-attachments/assets/18dfeb99-6b7b-43e3-94a8-8fb0af16721c" />
 

---

## 🚀 Future Enhancements  
- ☀️ Integrate **solar power** for energy independence.  
- 📱 Add **IoT/Mobile App** for remote monitoring.  
- 🌾 Expand for **large-scale agriculture**.  
- 🔎 Implement **weather-based automation**.  

---

## 📖 References  
- [Arduino I2C Documentation](https://n.mtng.org/ele/arduino/i2c.html)  
- [LiquidCrystal Constructor Reference](https://www.arduino.cc/en/Reference/LiquidCrystalConstructor)  
- [Arduino ProjectHub Example](https://projecthub.arduino.cc/lc_lab/automatic-watering-system-for-my-plants-e4c4b9)  

---

## 📜 Conclusion  
The **Automatic Plant Watering System** demonstrates how microcontroller-based automation can improve sustainability and reduce water waste. It provides a reliable solution for plant care, especially useful for home gardeners, hobbyists, and small-scale farmers.  
