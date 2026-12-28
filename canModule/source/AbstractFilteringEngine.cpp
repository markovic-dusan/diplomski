#include "../interface/AbstractFilteringEngine.hpp"

namespace canModule{

    AbstractFilteringEngine::~AbstractFilteringEngine() {}

    std::map<SocketPort, std::vector<CanMessage>> AbstractFilteringEngine::filtering(const std::vector<CanMessage> messages, const std::list<SocketPort> connections){
        std::map<SocketPort, std::vector<CanMessage>> filtered;
        
        for(auto& message : messages){
            for(auto& connection : connections){
                if(passesFilter(message.getId(), connection)){
                    filtered[connection].push_back(message);
                }
            }
        }
        return filtered;
    }
}