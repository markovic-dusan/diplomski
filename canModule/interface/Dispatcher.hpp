#ifndef DISPATCHER_HPP
#define DISPATCHER_HPP

#include "CanTypes.hpp"
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>

namespace canModule{
    enum DispatcherType{
        CAN_MESSAGES,
        CAN_SIGNALS
    };

    //socket client identifier
    using ClientId = std::uint32_t;

    class Dispatcher{
        private:
            DispatcherType type;
        public:
            Dispatcher(DispatcherType type) : type(type) {};
            void printx();
    };
}
#endif