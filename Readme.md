# 🦅 Aquila

**Aquila** is a **real-time C++ streaming and network observability system** designed to analyze **latency, packet loss, and frame rate** over TCP and UDP.

Inspired by an eagle’s long-range vision, Aquila provides deep visibility into **transport-layer behavior** for real-time multimedia pipelines.

---

## ✨ Key Features

- 🔁 **Real-time streaming using C++**
- 🌐 **Supports both TCP and UDP**
- 📦 **RTP-style packet design** with:
  - Sequence numbers
  - High-resolution timestamps
- ⏱️ **End-to-end latency measurement**
- 📉 **Packet loss detection**
- 🎥 **FPS (frames per second) analysis**
- 🧵 **Multi-threaded server with graceful shutdown**
- 🐧 **Built and tested on Linux (Ubuntu / WSL)**

---

## 🧠 System Overview

Aquila consists of two main components:

### 1️⃣ Streaming Server
- Sends fixed-rate frames (~30 FPS)
- Supports TCP (reliable) and UDP (real-time)
- Uses POSIX sockets and threads
- Encodes frames into binary packets

### 2️⃣ Streaming Client
- Connects to server via TCP or UDP
- Parses binary packets
- Computes:
  - Latency (ms)
  - Packet loss
  - FPS
- Prints real-time statistics

---

## 📦 Packet Structure

Aquila uses an **RTP-inspired packet format**:

```cpp
struct Packet {
    uint32_t sequence_number;   // Frame sequence
    uint64_t timestamp_us;      // Send timestamp (microseconds)
    char payload[64];           // Frame payload
};
```
This design enables precise transport-level analysis without codec complexity.
## 🗂️ Project Structure
```
Aquila/
├── include/
│   ├── StreamingServer.hpp
│   └── Packet.hpp
│
├── src/
│   ├── StreamingServer.cpp
│   ├── main.cpp          # Server entry point
│   └── client.cpp        # Client with metrics
│
├── build/
│   ├── streamer_server
│   └── client
│
└── README.md
```
## ⚙️ Build Instructions

All commands are run from the build/ directory.

🔹 Build Server
```
g++ -std=c++17 -Wall -Wextra -pthread \
    ../src/main.cpp ../src/StreamingServer.cpp \
    -I../include \
    -o streamer_server
```

🔹 Build Client
```
g++ -std=c++17 -Wall -Wextra \
    ../src/client.cpp \
    -I../include \
    -o client
```
## ▶️ Running the Project
### 🟢 TCP Mode (Reliable Streaming)

Terminal 1 – Server
```
./streamer_server tcp
```

Terminal 2 – Client
```
./client tcp 127.0.0.1
```
Sample Output
```
SEQ=270  LATENCY=0.14 ms  LOST=0  FPS=31.2  PAYLOAD=TCP_FRAME_270
```
### 🔵 UDP Mode (Real-Time Streaming)

Terminal 1 – Server
```
./streamer_server udp
```

Terminal 2 – Client
```
./client udp 127.0.0.1
```

In UDP mode, you may observe:

- Packet loss

- Higher latency variance

- FPS fluctuations

This reflects real-world real-time network behavior.


## 📊 Metrics Explained

| Metric    | Meaning |
|----------|---------|
| `SEQ`    | Packet sequence number |
| `LATENCY` | End-to-end latency (ms) |
| `LOST`   | Total packets lost |
| `FPS`    | Frames per second |
| `PAYLOAD` | Frame identifier |

## 🧪 Testing Notes

- Tested on Ubuntu (WSL)

- Kernel-level traffic shaping (tc netem) is skipped due to WSL limitations

- Latency and loss are measured at the application layer

- Design supports native Linux testing without code changes

## 🎯 Design Decisions

- Binary packets instead of text for realism

- RTP-style sequencing for loss detection

- Client-side metrics for observability

- Fixed frame pacing to simulate multimedia streams

- Graceful shutdown using signal handling



## 🚀 Future Enhancements

- Adaptive bitrate simulation

- Jitter buffer implementation

- Real video/audio payloads

- epoll-based scalability

- Native Linux benchmarking with tc netem

## 🏁 Conclusion

- Aquila demonstrates strong foundations in:

- C++ systems programming

- Linux networking

- Real-time design

- Transport-layer analysis