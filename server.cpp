
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <bits/stdc++.h>
#include <unordered_map>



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


//Parse headers
std::unordered_map<std::string, std::string> parseHeaders(const std::string& line)
{
    std::unordered_map<std::string, std::string> headers;

    size_t pos = line.find(':');

    // Make sure this is actually a valid header
    if (pos == std::string::npos)
        return headers;

    std::string headerName = line.substr(0, pos);

    std::string headerValue = line.substr(pos + 1);

    // Remove leading space after colon
    if (!headerValue.empty() && headerValue[0] == ' ')
        headerValue.erase(0, 1);

    headers[headerName] = headerValue;

    return headers;
}


int main()
{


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
    //close(serverSocket);




/*
    //test parseRequestLine function 
    std::string requestLine = "GET /index.html HTTP/1.1";

    HttpRequest request = parseRequestLine(requestLine);

    std::cout << "Method: " << request.method << std::endl;
    std::cout << "Path: " << request.path << std::endl;
    std::cout << "Version: " << request.version << std::endl;
*/

/*
    //test parseHeaders function
    std::string testHeader = "Server: Apache";

    std::unordered_map<std::string, std::string> test = parseHeaders(testHeader);

    for (auto i : test)
    { 
        std::cout << i.first << ": " << i.second << std::endl;    
    }

    std::cout << "Server: " << test.at("Server") << "\n";
*/

    std::unordered_map<std::string, std::string> headers;

    std::string request(buffer);
    std::istringstream stream(request);

    std::string line;

    // 1. Read the first line separately
    if (std::getline(stream, line))
    {
        // Remove trailing '\r'
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        HttpRequest parsedRequest = parseRequestLine(line);

        std::cout << "Method: " << parsedRequest.method << std::endl;
        std::cout << "Path: " << parsedRequest.path << std::endl;
        std::cout << "Version: " << parsedRequest.version << std::endl;
        std::cout << std::endl;
    }

    // 2. Now every remaining line should be a header
    while (std::getline(stream, line))
    {
        // Remove '\r' left over from CRLF
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        // Empty line means headers are finished
        if (line.empty())
            break;

        // Parse this header
        auto header = parseHeaders(line);

        // Add the result to the main headers map
        for (auto& [name, value] : header)
        {
            headers[name] = value;
        }
    }

    // Print headers
    for (auto& [name, value] : headers)
    {
        std::cout << name << ": " << value << std::endl;
        std::cout << std::endl;
    }
    

    return 0; 
}