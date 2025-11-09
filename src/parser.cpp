#include <cstring>
#include "parser.h"

parser::parser(int argc, char* argv[]) {
    if (argc != 6) {
        throw std::runtime_error("Not valid input format");
    }

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "-c") == 0) {
            mode_ = "-c";
        }
        else if (strcmp(argv[i], "-u") == 0) {
            mode_ = "-u";
        }
        else if (strcmp(argv[i], "-f") == 0) {
            source_ = argv[i + 1];
            i++;
        }
        else if (strcmp(argv[i], "-o") == 0) {
            destination_ = argv[i + 1];
            i++;
        }
    }
}

std::string parser::get_source() {
    return source_;
}

std::string parser::get_destination() {
    return destination_;
}

std::string parser::get_mode() {
    return mode_;
}
