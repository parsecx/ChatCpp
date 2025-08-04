#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <string>
#include <vector>

class command_parser {
public:
    static std::vector<std::string> split(const std::string& input);
};

#endif // COMMAND_PARSER_HPP
