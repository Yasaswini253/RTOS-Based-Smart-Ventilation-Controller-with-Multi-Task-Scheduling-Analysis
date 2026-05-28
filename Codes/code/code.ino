import streamlit as st
import serial
import re
import time
import plotly.graph_objects as go
from collections import deque

st.set_page_config(layout="wide")
st.title("🏥 Smart Sensor Dashboard")

# SERIAL
@st.cache_resource
def get_serial():
    return serial.Serial('COM19', 115200, timeout=1)

ser = get_serial()
time.sleep(2)

# HISTORY
max_len = 300
if "gas_hist" not in st.session_state:
    st.session_state.gas_hist = deque(maxlen=max_len)
    st.session_state.motor_hist = deque(maxlen=max_len)

# DEFAULT VALUES
data = {
    "temp": 0,
    "hum": 0,
    "gas": 0,
    "spo2": 0,
    "hr": 0,
    "motor": 0,
    "alert": "Normal"
}

# 🔥 DEBUG VIEW (IMPORTANT)
debug_lines = []

# READ SERIAL
for _ in range(50):
    try:
        line = ser.readline().decode(errors='ignore').strip()
        if line:
            debug_lines.append(line)

        if "Temp" in line:
            data["temp"] = float(re.findall(r"\d+\.?\d*", line)[0])

        elif "Humidity" in line:
            data["hum"] = float(re.findall(r"\d+\.?\d*", line)[0])

        elif "Gas" in line:
            data["gas"] = int(re.findall(r"\d+", line)[0])

        elif "SpO2" in line:
            val = re.findall(r"\d+\.?\d*", line)
            if val:
                data["spo2"] = float(val[0])

        elif "HR" in line:
            val = re.findall(r"\d+\.?\d*", line)
            if val:
                data["hr"] = float(val[0])

        elif "Motor" in line:
            val = re.findall(r"\d+", line)
            if val:
                data["motor"] = int(val[0])

        elif "Alert" in line:
            data["alert"] = "ACTIVE" if "ACTIVE" in line else "Normal"

    except:
        pass

# STORE HISTORY
st.session_state.gas_hist.append(data["gas"])
st.session_state.motor_hist.append(data["motor"])

# ───────── GAUGE FUNCTION ─────────
def gauge(title, value, min_val, max_val):
    return go.Figure(go.Indicator(
        mode="gauge+number",
        value=value,
        title={'text': title},
        gauge={'axis': {'range': [min_val, max_val]}}
    ))

# ───────── UI ─────────
col1, col2, col3, col4 = st.columns(4)

col1.plotly_chart(gauge("Temp", data["temp"], 0, 50), width="stretch")
col2.plotly_chart(gauge("Humidity", data["hum"], 0, 100), width="stretch")
col3.plotly_chart(gauge("SpO2", data["spo2"], 0, 100), width="stretch")
col4.plotly_chart(gauge("HR", data["hr"], 0, 150), width="stretch")

# GAS GRAPH
st.subheader("Gas (Last 5 min)")
st.bar_chart(list(st.session_state.gas_hist))

# MOTOR GRAPH
st.subheader("Motor")
st.line_chart(list(st.session_state.motor_hist))

# ALERT
st.subheader("Alert")
st.write(data["alert"])

# 🔥 DEBUG OUTPUT (VERY IMPORTANT)
st.subheader("🔍 Serial Debug (Check this)")
for l in debug_lines[-10:]:
    st.text(l)

# REFRESH
time.sleep(1)
st.rerun()