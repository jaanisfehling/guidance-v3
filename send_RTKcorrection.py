import socket
import serial
import base64
import time

# NTRIP Caster Details
NTRIP_HOST = "rtk2go.com"
NTRIP_PORT = 2101
MOUNTPOINT = "AUS_LOFT_GNSS" # Nearest Base Station to Bastrop TX
USERNAME = "jaanis.fehling@tum-boring.com"
PASSWORD = ""

# Serial Port for GNSS Receiver
SERIAL_PORT = "/dev/tty_Ardusimple"  
BAUD_RATE = 115200

# Create Basic Authentication Header
auth_string = f"{USERNAME}:{PASSWORD}".encode("utf-8")
auth_encoded = base64.b64encode(auth_string).decode("utf-8")

# NTRIP Request
request = f"GET /{MOUNTPOINT} HTTP/1.0\r\nAuthorization: Basic {auth_encoded}\r\n\r\n"

# Connect to NTRIP Caster
ntrip_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
ntrip_sock.settimeout(10)  # Set timeout to avoid hanging
try:
    ntrip_sock.connect((NTRIP_HOST, NTRIP_PORT))
    ntrip_sock.send(request.encode())
except Exception as e:
    print(f"Failed to connect to NTRIP caster: {e}")
    exit(1)

# Connect to IMU
imu_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
try:
    imu_sock.connect(("192.168.0.160", 8113))
except Exception as e:
    print(f"Failed to connect to IMU: {e}")
    exit(1)

# Connect to GNSS Receiver
try:
    antenna_ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
except Exception as e:
    print(f"Failed to open serial port: {e}")
    exit(1)

print("Connected to NTRIP caster, sending corrections to RTK receiver...")

# Read response from NTRIP Caster
response = ntrip_sock.recv(1024).decode("utf-8", errors="ignore")
if "200 OK" not in response:
    print("NTRIP connection failed! Check credentials or mountpoint.")
    ntrip_sock.close()
    exit(1)
print("Connection Successful")

while True:
    try:
        data = ntrip_sock.recv(1024)
        if data:
            antenna_ser.write(data)
            # time.sleep(1)

            # Read RTK output and forward to IMU
            rtk_data = antenna_ser.readline().decode("ascii").strip()
            if rtk_data.startswith("$GNGGA") or rtk_data.startswith("$GNGST"):
                imu_sock.send(rtk_data.encode("ascii"))

            # Debugging: Check if RTK corrections are being used
            while True:
                rtk_data = antenna_ser.readline().decode("ascii").strip()
                if rtk_data:
                    # search for $GNGGA read the 6th field, if it equals 4 or 5 Then RTK corrections are being used!
                    print(rtk_data)
                else:
                    break

        else:
            print("No RTCM data received. Reconnecting...")
            ntrip_sock.close()
            time.sleep(5)
            ntrip_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            ntrip_sock.connect((NTRIP_HOST, NTRIP_PORT))
            ntrip_sock.send(request.encode())

    except Exception as e:
        print(f"Error: {e}")
        break

# Close connections on exit
ntrip_sock.close()
imu_sock.close()
antenna_ser.close()
