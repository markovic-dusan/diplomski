#ifndef CAN_CLIENT_HPP
#define CAN_CLIENT_HPP

#include <string>

namespace canModule{
    class CanClient{
        private:
            std::string socketPath;
        public:
            explicit CanClient(const std::string& socketPath = "/tmp/can_server_socket");
            std::string sendRequest(const std::string& request) const;
    };
}
#endif
