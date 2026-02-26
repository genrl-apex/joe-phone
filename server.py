import socket as s
from random import randint

HOST = "0.0.0.0"
PORT = 5000

server = s.socket(s.AF_INET, s.SOCK_STREAM)
server.bind((HOST, PORT))
server.listen(1)

print("listening and waiting for client...")
conn, addr = server.accept()
print(f"Connected from {addr}")

while True:
    msg = randint(0, 100000000)
    conn.sendall(f"{msg}\n").encode()