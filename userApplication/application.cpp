#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>

void sendRequest(const std::string& request){
    int client_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    if(client_socket < 0){
        std::cerr << "Error creating client socket\n"; 
        return;
    }

    sockaddr_un server_addr{};
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "/tmp/can_server_socket");

    //connect to the CAN socket
    if(connect(client_socket, (sockaddr*)& server_addr, sizeof(server_addr)) < 0){
        std::cerr << "Error connecting to CAN socket\n";
        close(client_socket);
        return;
    }

    //send request to the CAN socket
    if(write(client_socket, request.c_str(), request.length()) < 0){
        std::cerr << "Error sending request to the CAN socket\n";
        close(client_socket);
        return;
    }

    //response from the CAN socket
    char buffer[256];
    ssize_t  bytesRead = read(client_socket, buffer, sizeof(buffer) - 1);
    if(bytesRead > 0){
        buffer[bytesRead] = '\0';
        std::cout << "CAN socket response: " << buffer << std::endl;
    }else{
        std::cerr << "Error receiving response from the CAN socket\n";
    }

    //close the socket
    close(client_socket);
}

int main(){
    std::string request;
    std::cout << "Enter command: ";
    std::getline(std::cin, request);

    sendRequest(request);

    return 0;
}