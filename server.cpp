
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <bits/stdc++.h>



struct HttpRequest 
{
    std::string method;
    std::string path;
    std::string version;
};


//parses the HTTP request line
HttpRequest parseRequestLine(const std::string& requestLine)
{
    HttpRequest request;

    std::stringstream ss(requestLine);

    ss >> request.method;
    ss >> request.path;
    ss >> request.version;

    return request;
}



int main()
{

/*
    //create socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);


    //define server structure
    sockaddr_in serverAddress; //struct 
    serverAddress.sin_family = AF_INET; //address family = IPv4
    serverAddress.sin_port = htons(8080); //listen on port 8080
    serverAddress.sin_addr.s_addr = INADDR_ANY; //listen on any address

    //bind server to port and address
    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    //listen for connections, backlog of 5
    listen(serverSocket, 5);

    //accept connections 
    int clientSocket = accept(serverSocket, nullptr, nullptr);

    char buffer[1024] = {0};
    recv(clientSocket, buffer, sizeof(buffer), 0);
    std::cout << "Message from client: " << buffer << std::endl;

    //send HTTP response to client
    const char* response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 12\r\n"
    "\r\n"
    "Hello World!";

    send(clientSocket, response, strlen(response), 0);




    //close socket once finished- unsafe to leave sockets running
    close(serverSocket);

*/

    std::string requestLine = "GET /index.html HTTP/1.1";

    HttpRequest request = parseRequestLine(requestLine);

    std::cout << "Method: " << request.method << std::endl;
    std::cout << "Path: " << request.path << std::endl;
    std::cout << "Version: " << request.version << std::endl;

    return 0; 
}