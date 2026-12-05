#Client-Server Chat Application in C

A simple TCP-based Client-Server Chat Application developed in **C using the Winsock API** for Windows. This project demonstrates basic network programming, socket communication, and multithreading in C.

The application allows two computers connected over the same network (LAN/Wi-Fi) to communicate with each other through a command-line interface.

## Features

- TCP communication using Winsock.
- One-to-one client-server messaging.
- Server listens on port `8080`.
- Client connects using the server's IP address.
- Real-time message receiving using multithreading.
- Separate sending and receiving operations.
- Supports graceful disconnection using `exit`.
- Console-based user interface.

## Technologies Used

| Technology | Description |
|---|---|
| Language | C |
| Networking | Winsock API |
| Protocol | TCP/IP |
| Multithreading | Windows Threads (CreateThread) |
| Platform | Windows |
| Compiler | GCC / MinGW |

## Project Structure

```text
TCP-Client-Server-Chat/
│
├── client.c       # Client-side application
├── server.c       # Server-side application
└── README.md      # Project documentation
```

## Requirements

Before running the project, make sure you have:

- Windows Operating System
- GCC Compiler (MinGW)
- Basic network connection (LAN/Wi-Fi)

## Installation & Setup

**1. Clone the Repository**

```bash
git clone YOUR_REPOSITORY_URL
```

**2. Navigate to the Project Folder**

```bash
cd TCP-Client-Server-Chat
```

**3. Compile the Server**

```bash
gcc server.c -o server.exe -lws2_32
```

**4. Compile the Client**

```bash
gcc client.c -o client.exe -lws2_32
```

## How to Run

**Step 1: Start the Server**

```bash
server.exe
```

The server will start listening for incoming client connections on port `8080`.

**Step 2: Find the Server IP Address**

Open Command Prompt on the server computer and type:

```bash
ipconfig
```

Find the IPv4 Address of your active network adapter.

Example:

```text
192.168.0.105
```

**Step 3: Start the Client**

```bash
client.exe
```

Enter the server's IPv
