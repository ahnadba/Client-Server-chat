#include <cstring>
#include <sstream>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>  
#include <sys/select.h>
#include <thread>
#include<map>
#include<string>
#include <mutex>
using namespace std;

struct sockaddr_in serverAddress;
#define PORT 4444
std::map<std::string, int> clients;
std::mutex clientM;

void clientMessage(int clientS,string clientName) {
    char buffer[1024];
    // Continuously receive messages from the client, handle disconnection, process commands, and forward messages.
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int reader = recv(clientS, buffer, sizeof(buffer), 0);
        
        // Receive message from client and handle disconnection if no data is received.
        if (reader <= 0) {
            std::lock_guard<std::mutex> lock(clientM);
            clients.erase(clientName);
            close(clientS);
            break;
        }
        // Receive message from client and handle disconnection if no data is received.
        if (reader <= 0) {
            std::lock_guard<std::mutex> lock(clientM);
            clients.erase(clientName);
            close(clientS);
            break;
        }
        std::string message(buffer, reader);
        // Client requested to disconnect.
        if (message == "exit") {
            std::lock_guard<std::mutex> lock(clientM);
            clients.erase(clientName);
            std::cout << clientName + " has disconnected." << std::endl;
            close(clientS);
            break;
        }
        // Parse the incoming message into command, receiver, and content.
        std::istringstream stream(message);
        std::string command, recevier, content;
        stream >> command >> recevier;
        getline(stream, content);
        
        
        if(command!="send"||recevier.empty()||content.empty()){
            string error = "Please follow the correct format: send <Client Name> <Your Message> , or exit to disconnect.";
            send(clientS,error.c_str(),error.length(),0);
            continue;
        }
        content = content.substr(1);
        std::string finalMessage = "Incoming Message: " + content;
        // Send message to the specified receiver if they are connected.
        if (command == "send" && clients.find(recevier)!=clients.end()) {
            std::lock_guard<std::mutex> lock(clientM);
            int recevierSocket = clients[recevier];
            send(recevierSocket, finalMessage.c_str(), finalMessage.length(), 0);
        }
        // Send error message if Client is not connected.
        else {
            string error = "Client " + recevier + " is currently not connected to the server.";
            send(clientS, error.c_str(), error.length(), 0);
            continue;
        }

    }
}
int main() {
    string clientName;
    int nRet = 0;
    //Creating the server socket
    int serverS = socket(AF_INET, SOCK_STREAM, 0);
    if (serverS < 0) {
        std::cout <<  "Error opening the socket." << std::endl;
        
    }
    else {
        std::cout << "The socket was opened successfully" << std::endl;
    }
    //Defining server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    memset(&(serverAddress.sin_zero), 0, 8);
    //Binding the server socket
    nRet = bind(serverS, (struct sockaddr*)&serverAddress, sizeof(sockaddr));
    if (nRet < 0) {
        std::cerr << "Failed to bind to local port" << std::endl;
        
    }
    // Listening for connections
    nRet = listen(serverS, 10);
    if (nRet < 0) {
        std::cerr <<  "Failed to listen for new connections" << std::endl;
    }
    // Accept and handle new client connections, ensuring unique client names
    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientSize = sizeof(clientAddr);
            // Accepting a Client connection.
            int clientS = accept(serverS, (struct sockaddr*)&clientAddr, &clientSize);
            if (clientS < 0) {
                std::cerr << "The connection has failed due to an error." << std::endl;
                close(clientS);
                continue;
            }
            // Receive the client name.
            char buffer[1024];
            memset(buffer, 0, sizeof(buffer));
            int data = recv(clientS, buffer, sizeof(buffer), 0);
            if ( data <= 0) {
                cerr<< "Failed to receive client name or client disconnected.";
                close(clientS);
                continue;
;            }
            string clientName(buffer,data);
            // Check for duplicate client names before accepting the connection
            std::lock_guard<std::mutex> lock(clientM);
            if (clients.find(clientName) != clients.end()) {
                
                string error = "Client name is already in use, you have been disconnected, use a different name.";
                send(clientS,error.c_str(),error.length(),0);
                close(clientS);
                continue;
            }

            
                clients[clientName] = clientS;
                std::cout << "Client " << clientName << " has connected." << std::endl;
            
        // Multiple threads to handle each client.
        std::thread  clientThread(clientMessage, clientS, clientName);
        clientThread.detach();
       
    }
    //Closing the server socket
    close(serverS);  
}
