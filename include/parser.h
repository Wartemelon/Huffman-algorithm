#ifndef HW_02_HUFFMAN_PARSER_H
#define HW_02_HUFFMAN_PARSER_H

#include <stdexcept>
#include <string>

class parser {
private:
    std::string mode_{};
    std::string source_{};
    std::string destination_{};

public:
    parser(int argc, char* argv[]);
    std::string get_source();
    std::string get_destination();
    std::string get_mode();
};

#endif //HW_02_HUFFMAN_PARSER_H
