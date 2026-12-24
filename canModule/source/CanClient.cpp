#include "../interface/CanClient.hpp"
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <system_error>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace canModule{
namespace{
    class Socket{
        private:
            int descriptor;
        public:
            explicit Socket(int descriptor) : descriptor(descriptor) {}
            ~Socket(){
                if(descriptor >= 0){
                    close(descriptor);
                }
            }
            Socket(const Socket&) = delete;
            Socket& operator=(const Socket&) = delete;
            int get() const { return descriptor; }
    };
}

CanClient::CanClient(const std::string& socketPath) : socketPath(socketPath) {}

std::string CanClient::sendRequest(const std::string& request) const{
    if(request.empty() || request.size() > 255 || request.find('\0') != std::string::npos){
        throw std::invalid_argument("Request must contain between 1 and 255 non-null bytes");
    }

    sockaddr_un server_addr{};
    if(socketPath.empty() || socketPath.size() >= sizeof(server_addr.sun_path) ||
        socketPath.find('\0') != std::string::npos){
        throw std::invalid_argument("Invalid CAN socket path");
    }
    server_addr.sun_family = AF_UNIX;
    std::strcpy(server_addr.sun_path, socketPath.c_str());

    Socket client_socket(socket(AF_UNIX, SOCK_STREAM, 0));
    if(client_socket.get() < 0){
        throw std::system_error(errno, std::generic_category(), "Error creating client socket");
    }
    if(connect(client_socket.get(), reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0){
        throw std::system_error(errno, std::generic_category(), "Error connecting to CAN socket");
    }

    std::size_t sent = 0;
    while(sent < request.size()){
        ssize_t bytesSent = send(client_socket.get(), request.data() + sent, request.size() - sent, MSG_NOSIGNAL);
        if(bytesSent < 0){
            if(errno == EINTR){
                continue;
            }
            throw std::system_error(errno, std::generic_category(), "Error sending request");
        }
        if(bytesSent == 0){
            throw std::runtime_error("CAN socket closed while sending request");
        }
        sent += static_cast<std::size_t>(bytesSent);
    }

    std::string response;
    char buffer[256];
    while(true){
        ssize_t bytesRead = read(client_socket.get(), buffer, sizeof(buffer));
        if(bytesRead < 0){
            if(errno == EINTR){
                continue;
            }
            throw std::system_error(errno, std::generic_category(), "Error receiving response");
        }
        if(bytesRead == 0){
            break;
        }
        response.append(buffer, static_cast<std::size_t>(bytesRead));
    }
    if(response.empty()){
        throw std::runtime_error("CAN socket closed without a response");
    }
    return response;
}
}
