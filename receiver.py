import socket
import time

def start_receiver():
    # Define server address and port
    server_address = ('localhost', 8080)
    
    # 1. Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    try:
        print(f"Connecting to {server_address[0]} port {server_address[1]}...")
        sock.connect(server_address)
        
        frame_count = 0
        while True:
            # [cite_start]2. Receive 1024 bytes (the frame size defined in your C++ code) [cite: 1]
            data = sock.recv(1024)
            if not data:
                print("Server closed the connection.")
                break
            
            # 3. Decode and print the frame header
            message = data.decode('utf-8', errors='ignore').strip('-')
            print(f"[{time.strftime('%H:%M:%S')}] Received: {message}")
            frame_count += 1

    except Exception as e:
        print(f"Error: {e}")
    finally:
        print(f"Stream ended. Total frames received: {frame_count}")
        sock.close()

if __name__ == "__main__":
    start_receiver()