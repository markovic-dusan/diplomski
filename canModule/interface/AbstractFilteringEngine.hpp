#ifndef ABSTRACTFILTERINGENGINE_HPP
#define ABSTRACTFILTERINGENGINE_HPP

#include "CanTypes.hpp"
#include <list>
#include <map>
#include <memory>
#include <vector>

namespace canModule{
    using namespace CanTypes;

    class AbstractFilteringEngine;
    typedef std::shared_ptr<AbstractFilteringEngine> AbstractFilteringEnginePtr;

    class AbstractFilteringEngine{
        public:
        AbstractFilteringEngine() {};
        virtual ~AbstractFilteringEngine() = 0;

        virtual void updateFilters(SocketPort socket, std::vector<CanFilterConfigPtr> filters) = 0;
        virtual void clearFilters(SocketPort socket) = 0;
        std::map<SocketPort, std::vector<CanMessage>> filtering(const std::vector<CanMessage> messages, const std::list<SocketPort> connections);

        protected:
        virtual bool passesFilter(CanId messageId, SocketPort socket) = 0;
        virtual void updateExpectedCounter(CanId messageId) = 0;
    };

}
#endif