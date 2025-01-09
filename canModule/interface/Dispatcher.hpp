#ifndef DISPATCHER_HPP
#define DISPATCHER_HPP

#include <iostream>

namespace canModule{
    enum DispatcherType{
        CAN_MESSAGES,
        CAN_SIGNALS
    };

    class Dispatcher{
        private:
            DispatcherType type;
        public:
            Dispatcher(DispatcherType type) : type(type) {};
            void printx();
    };
}
#endif