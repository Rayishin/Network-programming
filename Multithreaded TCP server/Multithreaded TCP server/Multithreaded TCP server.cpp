#include <iostream>
#include <thread>
#include <string>
#include<cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>


#pragma comment(lib, "ws2_32.lib") 


void handle_client(SOCKET client_socket, sockaddr_in client_addr) 
{
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
    int client_port = ntohs(client_addr.sin_port);

    std::cout << "The client has connected: " << client_ip << ":" << client_port << std::endl;

    char buffer[1024];
    int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received > 0) 
    {
        buffer[bytes_received] = '\0';
        std::cout << "Received: " << buffer << std::endl;

        std::string response = "The server received: " + std::string(buffer);
        send(client_socket, response.c_str(), response.size(), 0);
    }

    closesocket(client_socket);
    std::cout << "The client has disconnected: " << client_ip << ":" << client_port << std::endl;
}


int main() 
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Initialization error Winsock" << std::endl;
        return 1;
    }

    int port = 8080;

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == INVALID_SOCKET) 
    {
        std::cerr << "Socket creation error" << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) 
    {
        std::cerr << "Error bind()" << std::endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, SOMAXCONN) == SOCKET_ERROR) 
    {
        std::cerr << "Error listen()" << std::endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    std::cout << "The server is running on the port " << port << std::endl;

    while (true) 
    {
        sockaddr_in client_addr{};
        int client_size = sizeof(client_addr);

        SOCKET client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_size);
        if (client_socket == INVALID_SOCKET) 
        {
            std::cerr << "Error accept()" << std::endl;
            continue;
        }

        std::thread(handle_client, client_socket, client_addr).detach();
    }
    
    closesocket(server_socket);
    WSACleanup();

    return EXIT_SUCCESS;
}
