# Client-Server Chat Application in C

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

Enter the server's IPv4 address when prompted:

```text
Enter Server IP Address: 192.168.0.105
```

**Step 4: Start Chatting!**

Once connected, both users can exchange messages.

Type `exit` to end the chat.

## Example Output

**Server Side**

```text
Server is running...
Waiting for connection...

Client connected successfully!

You: Hello Client!
Client: Hello Server!

You: How are you?
Client: I am fine!
```

**Client Side**

```text
Enter Server IP Address: 192.168.0.105

Connected to server successfully!
Start chatting (type exit to quit)

You: Hello Server!
Server: Hello Client!

You: I am fine!
Server: How are you?
```

## How It Works

1. The server creates a TCP socket.
2. The server binds the socket to port `8080`.
3. The server listens for incoming connections.
4. The client creates a socket and connects to the server using its IP address.
5. After establishing a connection, a separate receiving thread is created on both sides.
6. Both client and server can send and receive messages.
7. The connection terminates when either side exits or disconnects.

## Learning Objectives

This project helped us understand:

- Fundamentals of Computer Networking.
- Client-Server Architecture.
- TCP/IP Communication.
- Socket Programming in C.
- Winsock API.
- Multithreading using Windows API.
- Sending and receiving data over a network.

## Limitations

- Supports only one client at a time.
- Works only on Windows because it uses Winsock.
- Communication is currently text-based.
- No graphical user interface.
- Messages are not encrypted.

## Future Improvements

- Support multiple clients.
- Add username-based communication.
- Implement a graphical user interface.
- Add message timestamps.
- Implement file sharing.
- Add message encryption.

## Authors

**Group 2**

- Anik
- Sowrov
- Maruf

**Department of Software Engineering**  
Daffodil International University

