import socket
import time

file_path = "mock_data/std_bin_mock.bin"

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(("localhost", 8111))
s.listen(1)

f = open(file_path, "rb")

try:
    while True:
        client_socket, client_address = s.accept()
        print(f"Connection from {client_address}")
            
        line = f.readline()
        s.send(line)
        time.sleep(1)

except Exception as e:
    print(e)
    client_socket.close()
    f.close()
    s.close()
