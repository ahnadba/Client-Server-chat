#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>  
#include <sys/select.h>
#include <thread>
#include<string>
#include <cstring>


#define PORT 4444
char BUFFER [1024];

void receiveMessage(int clientS){
    char buffer [1024];
    // Continuously receive and display data from the server, handle disconnection or errors.
    while(true){
        memset(buffer, 0, sizeof(buffer));
        int received = recv(clientS, buffer, sizeof(buffer), 0);
        // Display received data from the server.
        if (received > 0) {
            // Check if the server is indicating the client name is already in use
            if (std::string(buffer).find("Client name is already in use") != std::string::npos) {
            std::cout << "Error: " << buffer << std::endl;
            close(clientS);
            break;
    }
            std::cout << buffer << std::endl;
    
        
        }


        // Handle server disconnection and print a message.
        else if(received==0){
            std :: cout << "Server disconnected." << std:: endl;
        }
        // Handle failure to receive data and display an error message.
        else {
        std::cerr << "Failed to receive data." << std::endl;
        }
    }
    close(clientS);
    exit(0);
}
int main(int argc, char* argv[]){
    // Check the correct number of arguments
    if (argc < 3) {
        std::cerr << "Usage: ./client <server-ip> <username>" << std::endl;
        return -1;
    }
    // Retrieve server IP and username from command-line arguments
    std::string serverIP = argv[1];
    std::string Name = argv[2];

    int nRet=0;
    // Creating the client socket
    int clientS = socket(AF_INET,SOCK_STREAM,0);
    if(clientS<0){
        std:: cout << std:: endl << "The socket not created";
    }
    // Defining server address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr(serverIP.c_str());
    // Conecting to the server
    nRet = connect(clientS, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
    if (nRet<0){
        std:: cerr<< std:: endl << "Failed connecting to the server";
        return -1;  
    }
    std::cout << "Connected to server as " << Name << "." << std::endl;
    //Send client name to the server
    send(clientS, Name.c_str(), Name.length(), 0);
    //Recive data from the server
    std :: thread receiverThread (receiveMessage,clientS);
    receiverThread.detach();
    //Sending messages
    while(true){
        std:: string inputMessage;
        std:: getline(std::cin, inputMessage);
        if(inputMessage=="exit"){
            std:: cout << "Disconnecting..."<<std:: endl;
            send(clientS, inputMessage.c_str(), inputMessage.length(), 0);
            break;
        }
        
            send(clientS, inputMessage.c_str(), inputMessage.length(), 0);
        
    }
    //Close the socket
    close(clientS);
    return 0;
}
