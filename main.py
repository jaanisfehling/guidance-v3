import socket

HOST = "192.168.36.160"
PORT = 8111

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
    s.connect((HOST, PORT))
    while True:
        data = s.recv(1024)
        if not data:
            print("ERROR, received no data")
            exit(1)
        print(data.decode("ascii"))