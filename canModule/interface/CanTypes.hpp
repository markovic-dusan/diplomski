#ifndef CANTYPES_HPP
#define CANTYPES_HPP

#include <chrono>
#include <cstdint>
#include <iterator>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

//constants, types, helpers and classes used for CAN filter configurations
namespace CanTypes {

    //types used for filtering
    typedef std::uint32_t SocketPort;
    typedef std::uint32_t CanId;
    typedef std::uint32_t CanMask;
    class CanFilterConfig;
    typedef std::shared_ptr<CanFilterConfig> CanFilterConfigPtr;
    class MessageFilterConfig;
    typedef std::shared_ptr<MessageFilterConfig> MessageFilterConfigPtr;
    class SignalFilterConfig;
    typedef std::shared_ptr<SignalFilterConfig> SignalFilterConfigPtr;
    class CanMessage;
    typedef std::shared_ptr<CanMessage> CanMessagePtr;

    //constants used for filtering
    static const std::uint8_t CAN_DISABLED = 0x00;
    static const std::uint8_t CAN_ENABLED = 0x01;
    static constexpr std::vector<std::uint8_t>::iterator::difference_type MESSAGE_FILTER_CONFIG_SIZE = sizeof(std::uint32_t) + sizeof(std::uint32_t) + sizeof(std::uint8_t) + sizeof(std::uint32_t);
    static constexpr std::vector<std::uint8_t>::iterator::difference_type SIGNAL_FILTER_CONFIG_SIZE = sizeof(std::uint32_t) + sizeof(std::uint8_t) + sizeof(std::uint32_t);

    using std::chrono::milliseconds;

    //used by both MessageFilterConfig and SignalFilterConfig
    namespace helper{
        inline std::uint32_t deserializeU32(std::vector<std::uint8_t>::const_iterator& bufferIt){
            std::uint32_t value = 0;
            for(int i = 0; i < 4; ++i){
                value = (value << 8) | *bufferIt++;
            }
            return value;
        }
        inline void serializeU32(std::uint32_t value, std::vector<std::uint8_t>& buffer){
            for(int shift = 24; shift >= 0; shift -= 8){
                buffer.push_back(static_cast<std::uint8_t>((value >> shift) & 0xFF));
            }
        }
    }

    class CanFilterConfig {
        public:
        milliseconds cycleTime{0};
        CanId id = 0;
        bool isEnabled = false;

        CanFilterConfig() = default;
        CanFilterConfig(milliseconds cycleTime, CanId id, bool isEnabled)
            : cycleTime(cycleTime), id(id), isEnabled(isEnabled) {}
        virtual ~CanFilterConfig() = default;

        virtual void serialize(std::vector<std::uint8_t> &buffer) const = 0;
    };

    //class used for CAN filter configurations for messages
    //contains cycle time, id, mask and enable flag
    class MessageFilterConfig : public CanFilterConfig {
        public:
        CanMask mask = 0xFFFFFFFF;

        MessageFilterConfig(){}

        MessageFilterConfig(milliseconds cycleTime, CanId id, CanMask mask, bool isEnabled)
            : CanFilterConfig(cycleTime, id, isEnabled), mask(mask) {}


        //deserialization constructor
        MessageFilterConfig(std::vector<std::uint8_t>::const_iterator &bufferIt, const std::vector<std::uint8_t>::const_iterator &bufferItEnd){
            if(std::distance(bufferIt, bufferItEnd) >= MESSAGE_FILTER_CONFIG_SIZE){
                id = helper::deserializeU32(bufferIt);
                mask = helper::deserializeU32(bufferIt);
                isEnabled = *bufferIt;
                ++bufferIt;
                cycleTime = static_cast<milliseconds>(helper::deserializeU32(bufferIt));
            }else{
                std::stringstream ss;
                ss  << "Bad format! " << std::distance(bufferIt, bufferItEnd);
                throw std::out_of_range(ss.str());
            }
        }

        //filter configuration format is: id(4) mask(4) isEnabled(1) cycleTime(4)
        void serialize(std::vector<std::uint8_t> &buffer) const override {
            buffer.clear();
            helper::serializeU32(id, buffer);
            helper::serializeU32(mask, buffer);
            buffer.push_back (isEnabled ? CAN_ENABLED : CAN_DISABLED);
            helper::serializeU32(static_cast<std::uint32_t>(cycleTime.count()), buffer);
        }

        //configurations are same if all relevant fields match
        bool operator==(const MessageFilterConfig& otherConfig) const {
            return id == otherConfig.id && mask == otherConfig.mask && cycleTime == otherConfig.cycleTime && isEnabled == otherConfig.isEnabled ;
        }
    };

    class SignalFilterConfig : public CanFilterConfig {
        public:
        SignalFilterConfig() = default;

        SignalFilterConfig(milliseconds cycleTime, std::uint32_t id, bool isEnabled)
            : CanFilterConfig(cycleTime, id, isEnabled) {}

        //deserialization constructor
        SignalFilterConfig(std::vector<std::uint8_t>::const_iterator &bufferIt, const std::vector<std::uint8_t>::const_iterator &bufferItEnd){
            if(std::distance(bufferIt, bufferItEnd) >= SIGNAL_FILTER_CONFIG_SIZE){
                id = helper::deserializeU32(bufferIt);
                isEnabled = *bufferIt;
                ++bufferIt;
                cycleTime = static_cast<milliseconds>(helper::deserializeU32(bufferIt));
            }else{
                std::stringstream ss;
                ss  << "Bad format! " << std::distance(bufferIt, bufferItEnd);
                throw std::out_of_range(ss.str());
            }
        }

        //filter configuration format is: id(4) isEnabled(1) cycleTime(4)
        void serialize(std::vector<std::uint8_t> &buffer) const override {
            buffer.clear();
            helper::serializeU32(id, buffer);
            buffer.push_back (isEnabled ? CAN_ENABLED : CAN_DISABLED);
            helper::serializeU32(static_cast<std::uint32_t>(cycleTime.count()), buffer);
        }

        bool operator==(const SignalFilterConfig& otherConfig) const {
            return id == otherConfig.id && cycleTime == otherConfig.cycleTime && isEnabled == otherConfig.isEnabled;
        }
    };

    class CanMessage{
        private:
        std::uint32_t timestamp = 0xFFFFFFFF;
        CanId id;
        std::vector<std::uint8_t> data;

        public:
        CanMessage() {};
        CanMessage(std::uint32_t timestamp, CanId id, const std::vector<std::uint8_t>& data)
            : timestamp(timestamp), id(id), data(data) {}
        
        std::uint32_t getTimestamp() const {return timestamp;}
        CanId getId() const {return id;}
        const std::vector<std::uint8_t>& getData() const {return data;}
    };
}

#endif