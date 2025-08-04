#include "command_parser.hpp"
#include <sstream>

std::vector<std::string> command_parser::split(const std::string& input) {
    std::vector<std::string> result;
    std::istringstream iss(input);
    std::string token;

    while (iss >> token) {
        result.push_back(token);
    }

    return result;
}
