
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>


int main()
{

    //create socket 
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    //define server address structure
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;


    //connecting to server
    connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    //send data to server
    const char* message = "Hello, server!";
    send(clientSocket, message, strlen(message), 0);


    //receive response 
    char buffer[1024] = {0};
    recv(clientSocket, buffer, sizeof(buffer), 0);
    std::cout << "HTTP Response: " << buffer << std::endl;

    //close socket
    close(clientSocket);

    return 0; 
}