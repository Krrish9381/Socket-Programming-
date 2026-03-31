# 🌐 Socket Programming in C (TCP Client-Server)

This project demonstrates **TCP Socket Programming in C**, implementing communication between client and server using sockets. It includes examples like echo server/client and calculator server/client.

## 🚀 Features

- 📡 TCP-based client-server communication
- 🔁 Echo Server & Client (send and receive messages)
- ➕ Calculator Server & Client (perform basic operations remotely)
- ⚡ Real-time data exchange over network
- 🖥️ Works on local machine (localhost)

## 🛠️ Tech Stack

- C Programming Language
- Socket Programming (BSD Sockets API)
- GCC Compiler
- Operating System: Windows / Linux

## 📂 Project Structure

- `echo_server.c` → Server that echoes back messages
- `echo_client.c` → Client that sends messages
- `calc_server.c` → Server performing calculations
- `calc_client.c` → Client requesting calculations

## ⚙️ How to Run

### 🔹 Step 1: Compile

```bash
gcc echo_server.c -o server
gcc echo_client.c -o client
```

### 🔹 Step 2: Run Server

```bash
./server
```

### 🔹 Step 3: Run Client (in another terminal)

```bash
./client
```

---

### 🔹 For Calculator Program

```bash
gcc calc_server.c -o calc_server
gcc calc_client.c -o calc_client
```

Run similarly:

```bash
./calc_server
./calc_client
```

## 🎯 How It Works

- Server creates socket and listens on a port
- Client connects to server using IP and port
- Data is sent using `send()` and received using `recv()`
- Server processes request and sends response back

## ⚠️ Note

- Ensure server is running before client connects
- Use correct port number in both client and server
- Firewall should allow connections

## 📌 Future Improvements

- Add multi-client support (using threads)
- Add UDP-based communication
- Improve error handling
- Add GUI for client

## 👨‍💻 Author

Krrish
Aspiring Full Stack Developer
