import socket

file_path = "mock_data/std_bin_mock_3.bin"

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.connect(("192.168.36.160", 8114))

f = open(file_path, "wb")

try:
    while True:
        data = s.recv(1024)
        if not data:
            break
        f.write(data)
except Exception as e:
    print(e)
    f.close()
    s.close()
except KeyboardInterrupt as e:
    print(e)
    f.close()
    s.close()
