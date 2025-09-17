#include <iostream>
#include <string>
#include <cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>


#pragma comment(lib, "ws2_32.lib") 


int main() 
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) 
    {
        std::cerr << "Initialisation error Winsock" << std::endl;
        return 1;
    }

  
    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == INVALID_SOCKET) 
    {
        std::cerr << "Socket creation error" << std::endl;
        WSACleanup();
        return 1;
    }


    const char* server_ip = "127.0.0.1"; 
    int server_port = 8080;

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) 
    {
        std::cerr << "Incorrect IP address" << std::endl;
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }


    if (connect(client_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) 
    {
        std::cerr << "Error connecting to the server" << std::endl;
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }
    std::cout << "Connected to the server " << server_ip << ":" << server_port << std::endl;

    
    std::string message = "Hello, server!";
    send(client_socket, message.c_str(), message.size(), 0);
    std::cout << "Sent: " << message << std::endl;

    
    char buffer[1024] = { 0 };
    int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received > 0) 
    {
        buffer[bytes_received] = '\0';
        std::cout << "Response from the server: " << buffer << std::endl;
    }
    else 
    {
        std::cout << "The server has terminated the connection or an error has occurred." << std::endl;
    }

    closesocket(client_socket);
    WSACleanup();

    return EXIT_SUCCESS;
}
