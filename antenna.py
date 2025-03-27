import socket
import serial
import base64
import time
import threading

# NTRIP Caster Details
NTRIP_HOST = "rtk2go.com"
NTRIP_PORT = 2101
MOUNTPOINT = "AUS_LOFT_GNSS"  # Nearest Base Station to Bastrop TX
USERNAME = "jaanis.fehling@tum-boring.com"
PASSWORD = ""

# Serial Port for GNSS Receiver
SERIAL_PORT = "/dev/tty.usbserial-AG0L0CXV"
BAUD_RATE = 115200

# Connect to NTRIP Caster
def connect_ntrip():
    # Create Basic Authentication Header
    auth_string = f"{USERNAME}:{PASSWORD}".encode("utf-8")
    auth_encoded = base64.b64encode(auth_string).decode("utf-8")

    # NTRIP Request
    request = f"GET /{MOUNTPOINT} HTTP/1.0\r\nAuthorization: Basic {auth_encoded}\r\n\r\n"

    while True:
        try:
            ntrip_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            ntrip_sock.settimeout(5)
            ntrip_sock.connect((NTRIP_HOST, NTRIP_PORT))
            ntrip_sock.send(request.encode())
            response = ntrip_sock.recv(1024).decode("utf-8", errors="ignore")
            if "200 OK" not in response:
                print("NTRIP connection failed! Check credentials or mountpoint.")
                ntrip_sock.close()
                time.sleep(5)
                continue
            print("Connected to NTRIP caster")
            return ntrip_sock
        except Exception as e:
            print(f"Failed to connect to NTRIP caster: {e}")
            time.sleep(5)

# Connect to GNSS Receiver
def connect_gnss():
    while True:
        try:
            antenna_ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
            print("Connected to GNSS receiver")
            return antenna_ser
        except Exception as e:
            print(f"Failed to open serial port: {e}")
            time.sleep(5)

# Connect to IMU
def connect_imu():
    while True:
        try:
            imu_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            imu_sock.connect(("192.168.119.41", 8114))
            print("Connected to IMU")
            return imu_sock
        except Exception as e:
            print(f"Failed to connect to IMU: {e}")
            imu_sock.close()
            return

# Thread for sending RTK corrections
def send_rtk_corrections(ntrip_sock, antenna_ser):
    while True:
        try:
            data = ntrip_sock.recv(1024)
            if data:
                antenna_ser.write(data)
            else:
                print("No RTCM data received. Reconnecting...")
                ntrip_sock.close()
                time.sleep(5)
                ntrip_sock = connect_ntrip()
        except Exception as e:
            print(f"Error in sending RTK corrections: {e}")
            break

# Thread for receiving GNSS data
def receive_gnss_data(antenna_ser, imu_sock):
    while True:
        try:
            raw = antenna_ser.readline()
            if raw:
                rtk_data = raw.decode("ascii", errors="ignore")
                if rtk_data.startswith("$GNGGA"):
                    fix_type = rtk_data.split(",")[6]
                    if fix_type == "4" or fix_type == "5":
                        print("RTK Corrections are being used.")
                    else:
                        print("RTK Corrections are not being used!")

                # Forward RTK output to IMU
                if rtk_data.startswith("$GNGGA") or rtk_data.startswith("$GNGST"):
                    imu_sock.send(raw)
                    print("Forwarding GNSS data to IMU", rtk_data.rstrip())
        except Exception as e:
            print(f"Error in receiving GNSS data: {e}")
            break

if __name__ == "__main__":
    ntrip_sock = connect_ntrip()
    antenna_ser = connect_gnss()
    imu_sock = connect_imu()
    if imu_sock is None:
        exit(1)

    # Create and start threads
    thread1 = threading.Thread(target=send_rtk_corrections, args=(ntrip_sock, antenna_ser))
    thread2 = threading.Thread(target=receive_gnss_data, args=(antenna_ser, imu_sock))

    thread1.start()
    thread2.start()

    thread1.join()
    thread2.join()

    # Cleanup on exit
    ntrip_sock.close()
    imu_sock.close()
    antenna_ser.close()

