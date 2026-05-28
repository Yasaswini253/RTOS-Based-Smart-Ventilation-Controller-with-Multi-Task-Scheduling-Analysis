import streamlit as st
import serial
import re
import time

st.set_page_config(layout="wide")
st.title("🏥 Smart Sensor Dashboard")

# ✅ OPEN SERIAL ONLY ONCE
@st.cache_resource
def get_serial():
    return serial.Serial('COM19', 115200, timeout=1)

ser = get_serial()

time.sleep(2)

data = {
    "temp": "--",
    "hum": "--",
    "pres": "--",
    "gas": "--",
    "spo2": "--",
    "hr": "--",
    "motor": "--",
    "alert": "--"
}

# READ DATA
for _ in range(50):
    try:
        line = ser.readline().decode(errors='ignore').strip()

        if "Temp" in line:
            data["temp"] = re.findall(r"\d+\.?\d*", line)[0]

        elif "Humidity" in line:
            data["hum"] = re.findall(r"\d+\.?\d*", line)[0]

        elif "Pressure" in line:
            data["pres"] = re.findall(r"\d+\.?\d*", line)[0]

        elif "Gas" in line:
            data["gas"] = re.findall(r"\d+", line)[0]

        elif "SpO2" in line and "%" in line:
            data["spo2"] = re.findall(r"\d+\.?\d*", line)[0]

        elif "HR" in line:
            data["hr"] = re.findall(r"\d+\.?\d*", line)[0]

        elif "Motor" in line:
            data["motor"] = re.findall(r"\d+", line)[0]

        elif "Alert" in line:
            data["alert"] = "ACTIVE" if "ACTIVE" in line else "Normal"

    except:
        pass

# UI
col1, col2, col3, col4 = st.columns(4)
col1.metric("🌡 Temp", data["temp"])
col2.metric("💧 Humidity", data["hum"])
col3.metric("⚡ Gas", data["gas"])
col4.metric("🫁 SpO2", data["spo2"])

col5, col6, col7 = st.columns(3)
col5.metric("❤️ HR", data["hr"])
col6.metric("⚙ Motor", data["motor"])
col7.metric("🚨 Alert", data["alert"])

time.sleep(1)
st.rerun()