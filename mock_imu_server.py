import socket
import time

file_path = "mock_data/std_bin_mock.bin"

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.bind(("localhost", 8111))
s.listen(1)


client_socket, client_address = s.accept()
print(f"Connection from {client_address}")

with open(file_path, "rb") as f:
    s.send(f.read())

client_socket.close()
s.close()
