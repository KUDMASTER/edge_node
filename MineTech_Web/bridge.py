import serial
import time
from flask import Flask, render_template
from flask_socketio import SocketIO

app = Flask(__name__)
socketio = SocketIO(app, cors_allowed_origins="*")

# Make sure this matches your ESP32's COM port
SERIAL_PORT = 'COM10'
BAUD_RATE = 115200

def read_serial():
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        print(f"Connected to {SERIAL_PORT}")
    except Exception as e:
        print(f"Error connecting to serial: {e}")
        return

    while True:
        try:
            line = ser.readline().decode('utf-8').strip()
            # We only care about the 'rec' CSV lines
            if line.startswith("rec,"):
                parts = line.split(",")
                if len(parts) == 6:
                    data = {
                        'time': parts[1],
                        'rms': parts[2],
                        'co': parts[3],
                        'ch4': parts[4],
                        'hazard': int(parts[5])
                    }
                    # Push the data to the web page
                    socketio.emit('sensor_data', data)
        except Exception as e:
            pass # Ignore bad reads

@app.route('/')
def index():
    return render_template('index.html')

if __name__ == '__main__':
    # Start reading serial in the background
    socketio.start_background_task(read_serial)
    # Start the web server
    socketio.run(app, host='0.0.0.0', port=5000)