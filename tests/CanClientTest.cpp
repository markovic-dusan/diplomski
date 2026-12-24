#include "../canModule/interface/CanClient.hpp"

#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
#include <system_error>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>

void check(bool condition){
    if(!condition){
        std::abort();
    }
}

int main(){
    char directory[] = "/tmp/can-client-test-XXXXXX";
    check(mkdtemp(directory) != nullptr);
    std::string socketPath = std::string(directory) + "/socket";

    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    check(server >= 0);
    sockaddr_un address{};
    address.sun_family = AF_UNIX;
    std::strcpy(address.sun_path, socketPath.c_str());
    check(bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0);
    check(listen(server, 1) == 0);

    pid_t child = fork();
    check(child >= 0);
    if(child == 0){
        int connection = accept(server, nullptr, nullptr);
        char buffer[16];
        ssize_t size = connection < 0 ? -1 : read(connection, buffer, sizeof(buffer));
        if(size != 1 || buffer[0] != '1' ||
           write(connection, "response", 8) != 8 ||
           write(connection, "eeee", 4) != 4){
            _exit(1);
        }
        close(connection);
        close(server);
        _exit(0);
    }

    canModule::CanClient client(socketPath);
    check(client.sendRequest("1") == "responseeeee");
    int status = 0;
    check(waitpid(child, &status, 0) == child);
    check(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    close(server);
    check(unlink(socketPath.c_str()) == 0);
    check(rmdir(directory) == 0);

    bool invalidRequest = false;
    try{
        client.sendRequest("");
    }catch(const std::invalid_argument&){
        invalidRequest = true;
    }
    check(invalidRequest);

    bool connectionFailed = false;
    try{
        client.sendRequest("1");
    }catch(const std::system_error&){
        connectionFailed = true;
    }
    check(connectionFailed);
}
