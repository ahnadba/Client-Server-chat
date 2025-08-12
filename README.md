# C++ Client-Server (TCP, POSIX sockets) 
# C++ Client–Server (TCP, POSIX sockets)

A simple C++ client–server chat-style application implemented with POSIX sockets, demonstrated on Linux.  
The server listens for multiple client connections and routes messages based on usernames.  
The client connects to the server, sends messages, and can receive messages from other connected clients.

---

## Features
- **Multi-client support**: each client handled in its own thread.
- **Username-based routing**: messages are sent to specific connected clients.
- **Basic protocol**: `send <ReceiverName> <Your Message>` to deliver messages.
- **Duplicate name check**: clients with the same name are rejected.
- **Graceful exit**: type `exit` in client to disconnect.

---

## File Structure
src/
server.cpp
client.cpp
docs/
demo.mp4 # optional demonstration video 
README.md
.gitignore


## Build (Linux)
Use g++ with pthread support:
```bash
g++ -std=c++17 -O2 -pthread src/server.cpp -o server
g++ -std=c++17 -O2 -pthread src/client.cpp -o client
Run
Start the server
The server binds to 127.0.0.1 on port 4444:

./server
Start a client
From another terminal:

./client 127.0.0.1 <YourName>
Example:
./client 127.0.0.1 Alice

Protocol & Usage
Send a message:

send <ReceiverName> <Your Message>
Example:

send Bob Hello Bob, how are you?
Bob will see:


Incoming Message: Hello Bob, how are you?
Invalid format:
If you don’t follow send <ReceiverName> <Message> format, server replies:


Please follow the correct format: send <Client Name> <Your Message> , or exit to disconnect.
Receiver not connected:
If the target client is offline:


Client Bob is currently not connected to the server.
Duplicate username:
If you connect with a name already in use, the server disconnects you:
Client name is already in use, you have been disconnected, use a different name.


Disconnect:
Type: exit
to close the client connection.


