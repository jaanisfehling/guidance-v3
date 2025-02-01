import socket
import serial
import base64


# NTRIP Caster Details (Replace with your values)
NTRIP_HOST = "rtk2go.com"
NTRIP_PORT = 2101
MOUNTPOINT = "rtcm3"
USERNAME = ""
PASSWORD = ""

# Serial Port for GNSS Receiver (Adjust as needed)
SERIAL_PORT = "/dev/tty_Ardusimple"  
BAUD_RATE = 115200

# Create Basic Authentication Header
auth_string = f"{USERNAME}:{PASSWORD}".encode("utf-8")
auth_encoded = base64.b64encode(auth_string).decode("utf-8")

# NTRIP Request
request = f"GET /{MOUNTPOINT} HTTP/1.0\r\nAuthorization: Basic {auth_encoded}\r\n\r\n"

# Connect to NTRIP Caster
sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((NTRIP_HOST, NTRIP_PORT))
sock.send(request.encode())

# Open Serial Connection to GNSS Receiver
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

print("Connected to NTRIP caster, sending corrections to RTK receiver...")
print ("correction data", )

# Read response from NTRIP Caster
response = sock.recv(1024).decode("utf-8", errors="ignore")
if "200 OK" not in response:
    print("NTRIP connection failed! Check credentials or mountpoint.")
    print("Server Response:", response)
    sock.close()
    exit(1)
print("Connecttion Successful")
print("Server Response:", response)
# Receive RTCM Data and Send to GNSS Receiver
while True:
    data = sock.recv(1024)  # Read 1024 bytes from NTRIP server
    if data:
        ser.write(data)  # Forward RTCM data to GNSS receiver
        print("Sent RTCM correction data to u-blox.")
    else:
        print("No RTCM data received. Reconnecting...")
        break 
        
