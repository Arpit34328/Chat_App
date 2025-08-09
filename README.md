# NetBridge Solutions - TCP Implementation

A multi-client TCP chat server and client implementation in C, supporting real-time messaging, file transfer, and client management.

## 📋 Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage](#usage)
  - [Server](#server)
  - [Client](#client)
- [Commands](#commands)
- [Architecture](#architecture)
- [Technical Details](#technical-details)
- [Author](#author)

## ✨ Features

### Server Features
- **Multi-client Support**: Handles up to 5 concurrent clients
- **Real-time Messaging**: Instant message delivery between clients
- **File Transfer**: Send files between connected clients
- **Client Management**: Track and list connected clients
- **Broadcasting**: Send messages to all connected clients
- **Graceful Disconnection**: Proper cleanup when clients disconnect

### Client Features
- **Interactive Chat Interface**: Real-time message sending and receiving
- **File Transfer**: Send and receive files from other clients
- **Client Discovery**: List all connected clients
- **Multi-threaded**: Separate threads for sending and receiving
- **Unique File Handling**: Automatic file renaming to prevent overwrites

## 📁 Project Structure

```
tcp_implementation/
├── server/
│   ├── Makefile
│   ├── sample.txt
│   └── src/
│       ├── include/
│       │   └── server.h          # Server header definitions
│       ├── main.c                # Server entry point
│       ├── server.c              # Core server functionality
│       ├── client_handler.c      # Client connection management
│       └── msg_handler.c         # Message processing logic
└── client/
    ├── Makefile
    ├── sample.txt
    ├── sample(1).txt
    └── src/
        ├── include/
        │   └── client.h          # Client header definitions
        ├── main.c                # Client entry point
        ├── client.c              # Core client functionality
        ├── sender_receiver.c     # Send/receive thread handlers
        └── handle_file.c         # File transfer utilities
```

## 🔧 Requirements

- **Operating System**: Linux/Unix-based system
- **Compiler**: GCC (GNU Compiler Collection)
- **Libraries**: 
  - Standard C libraries
  - POSIX threads (pthread)
  - Socket libraries
- **Make**: GNU Make utility

## 🚀 Installation

### 1. Clone or Download the Project
```bash
cd ~/NetBridge_Solutions/tcp_implementation
```

### 2. Build the Server
```bash
cd server
make all
```

### 3. Build the Client
```bash
cd ../client
make all
```

## 💻 Usage

### Server

1. **Start the Server**:
   ```bash
   cd server
   make run
   # or
   ./bin/main
   ```

2. **Server Output**:
   ```
   Server listening on port 8080...
   Maximum clients allowed: 5
   ```

### Client

1. **Start a Client**:
   ```bash
   cd client
   make run
   # or
   ./bin/main
   ```

2. **Connection Process**:
   ```
   Enter the IP address Where you want to connect: 127.0.0.1
   Connected to server at 127.0.0.1:8080
   Enter Your Name [GID_FirstName] (Don't use space, use '_'): 166967_Arpit
   ```

3. **Chat Interface**:
   ```
   Server: Welcome 166967_Arpit, to my server.
   
   Enter message (type '/quit'): Hello everyone!
   ```

## 🎯 Commands

### Client Commands

| Command | Syntax | Description | Example |
|---------|--------|-------------|---------|
| **Broadcast** | `<message>` | Send message to all clients | `Hello everyone!` |
| **Private Message** | `/msg <username> <message>` | Send private message to specific user | `/msg 166967_Arpit How are you?` |
| **File Transfer** | `/file <username> <filename>` | Send file to specific user | `/file 166967_Arpit document.txt` |
| **List Clients** | `/list` | Show all connected clients | `/list` |
| **Quit** | `/quit` | Disconnect from server | `/quit` |

### Example Session

```bash
# Client 1 (166967_Arpit)
Enter message (type '/quit'): Hello everyone!
Server: Your message sent to all clients successfully.

Enter message (type '/quit'): /msg 166_Pujan Private message for you
Server: Your message sent to client successfully.

Enter message (type '/quit'): /file 166806_Aarnav sample.txt
Server: Your file sent to client successfully.

Enter message (type '/quit'): /list
Server: List of All Clients:
166_Pujan
166806_Aarnav

Enter message (type '/quit'): /quit
Server: Good Bye, 166967_Arpit.
```

## 🏗️ Architecture

### Server Architecture

```
┌─────────────────┐
│   Main Server   │
│     (Port       │
│      8080)      │
└─────────────────┘
         │
    ┌────▼────┐
    │  Poll   │
    │ Handler │
    └────┬────┘
         │
    ┌────▼────────────────────────┐
    │     Client Manager          │
    │  ┌─────┐ ┌─────┐ ┌─────┐   │
    │  │ C1  │ │ C2  │ │ C3  │   │
    │  └─────┘ └─────┘ └─────┘   │
    └─────────────────────────────┘
         │
    ┌────▼────┐
    │ Message │
    │ Handler │
    └─────────┘
```

### Client Architecture

```
┌─────────────────┐
│   Main Thread   │
└─────────────────┘
         │
    ┌────▼─────┐
    │          │
┌───▼───┐ ┌────▼────┐
│ Send  │ │ Receive │
│Thread │ │ Thread  │
└───────┘ └─────────┘
         │
    ┌────▼────┐
    │  File   │
    │ Handler │ 
    └─────────┘
```

## 🔧 Technical Details

### Server Implementation

- **Concurrency Model**: Event-driven using `poll()` system call
- **Maximum Clients**: 5 concurrent connections
- **Protocol**: TCP over IPv4
- **Port**: 8080 (configurable in server.h)
- **Buffer Size**: 1024 bytes per message

### Client Implementation

- **Threading Model**: Multi-threaded (sender/receiver threads)
- **Thread Synchronization**: Mutex locks for output formatting
- **File Handling**: Automatic duplicate file renaming
- **Connection**: Persistent TCP connection

### Key Data Structures

```c
// Server-side client information
typedef struct {
    int fd;                          // File descriptor
    uint32_t ip;                     // Client IP address
    uint16_t port;                   // Client port
    char username[USERNAME_SIZE];    // Client username
    MsgInfo *msg_info;              // Message information
} ClientInfo;

// Message structure
typedef struct {
    int command_type;                // Command type (BROADCAST, MSG, etc.)
    char user_name[USERNAME_SIZE];   // Target username
    char file_name[FILENAME_SIZE];   // File name for transfers
    char data[DATA_SIZE];            // Message data
} MsgInfo;
```

### Security Features

- **Input Validation**: Command parsing and buffer overflow prevention
- **Resource Management**: Proper memory allocation and cleanup
- **Connection Limits**: Maximum client connections enforced
- **Error Handling**: Comprehensive error checking and reporting

## 🛠️ Building from Source

### Manual Build Commands

**Server**:
```bash
cd server
mkdir -p build bin lib
gcc -Wall -g -Isrc/include -c src/main.c -o build/main.o
gcc -Wall -g -Isrc/include -c src/server.c -o build/server.o
gcc -Wall -g -Isrc/include -c src/client_handler.c -o build/client_handler.o
gcc -Wall -g -Isrc/include -c src/msg_handler.c -o build/msg_handler.o
ar rcs lib/libserver.a build/server.o build/client_handler.o build/msg_handler.o
gcc -Wall -g -Isrc/include -o bin/main build/main.o -Llib -lserver
```

**Client**:
```bash
cd client
mkdir -p build bin
gcc -Wall -g -Isrc/include -c src/*.c
gcc -Wall -g -Isrc/include -o bin/main build/*.o -lpthread
```

### Clean Build

```bash
# Server
cd server && make clean && make all

# Client  
cd client && make clean && make all
```

## 🐛 Troubleshooting

### Common Issues

1. **"Address already in use"**
   ```bash
   # Wait a few seconds or use a different port
   # Check if server is already running
   ps aux | grep main
   ```

2. **"Connection refused"**
   - Ensure server is running before starting client
   - Check if firewall is blocking port 8080
   - Verify IP address is correct

3. **"Permission denied" on file transfer**
   - Check file permissions
   - Ensure file exists in server directory

4. **Client limit reached**
   - Maximum 5 clients can connect simultaneously
   - Wait for other clients to disconnect

### Debug Mode

Build with additional debugging:
```bash
make CFLAGS="-Wall -g -DDEBUG -Isrc/include"
```

## 📝 Author

**Arpit Patel**
- Created: June 2025
- Email: [Contact through NetBridge Solutions]

## 📄 License

This project is part of NetBridge Solutions. Please refer to the organization's licensing terms.

---

## 🔄 Development Status

- ✅ Basic TCP client-server communication
- ✅ Multi-client support with polling
- ✅ Real-time messaging and broadcasting  
- ✅ File transfer functionality
- ✅ Client management and listing
- ✅ Graceful connection handling
- ✅ Thread-safe client implementation

For questions, issues, or contributions, please contact the development team at NetBridge Solutions.# NetBridge_Solutions
