#include <iostream>
#include <exception>
#include "../canModule/interface/CanClient.hpp"

int main(){
    std::string request;
    std::cout << "Enter command: ";
    std::getline(std::cin, request);

    try{
        canModule::CanClient client;
        std::string response = client.sendRequest(request);
        std::cout << "CAN socket response: " << response << std::endl;
        return 0;
    }catch(const std::exception& error){
        std::cerr << error.what() << std::endl;
        return 1;
    }
}