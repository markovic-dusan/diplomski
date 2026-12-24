#include <iostream>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <unistd.h>
#include <csignal>
#include "../interface/Dispatcher.hpp"

using namespace canModule;

void startDaemon(){
    //Unix domain socket
    //parameter 1 : AF_UNIX - InterProcessCommunication 
    //parameter 2 : SOCK_STREAM - TCP
    //parameter 3 : 0 - auto protocol - TCP
    int server_socket = socket(AF_UNIX, SOCK_STREAM, 0);

    if(server_socket < 0){
        std::cerr << "Failed to open CAN server socket\n";
        return;
    }
    
    sockaddr_un server_addr {};
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "/tmp/can_server_socket");

    //remove existing descriptor
    unlink(server_addr.sun_path);

    if(bind(server_socket, (sockaddr*)& server_addr, sizeof(server_addr)) < 0){
        std::cerr << "Failed to bind the CAN server socket\n";
        close(server_socket);
        return;
    }
    if(listen(server_socket, 5) < 0){
        std::cerr << "Failed to listen on CAN server socket\n";
        close(server_socket);
        return;
    }

    //initialize shared resources
    Dispatcher dispatcher1(CAN_MESSAGES);
    Dispatcher dispatcher2(CAN_SIGNALS);

    std::cout << "CAN socket is running and waiting for connections... \n";

    while(true){
        int client_socket = accept(server_socket, nullptr, nullptr);

        //read and process requests from user apps
        char buffer[256];
        ssize_t bytesRead = read(client_socket, buffer, sizeof(buffer) - 1);
        if(bytesRead <= 0){
            std::cerr << "Error reading request from client\n";
            close(client_socket);
            continue;
        }
        buffer[bytesRead] = '\0';
        std::string s1,s2;
        std::cout << buffer << std::endl;
        s1 = "responseeeee";
        s2 = "eroooorrrr";
        if(strcmp(buffer, "1") == 0){
            if(write(client_socket, s1.c_str(), s1.length()) < 0 ){
                std::cerr << "error sending response from server\n";
                close(client_socket);
                return;
            }
        }else{
            write(client_socket, s2.c_str(), s2.length());
        }

        close(client_socket);
    }
}

int main(){
    startDaemon();
    return 0;
}
