#ifndef HW_02_HUFFMAN_MY_EXCEPTION_H
#define HW_02_HUFFMAN_MY_EXCEPTION_H

#include <stdexcept>

class file_is_empty_exc : public std::runtime_error {
public:
    file_is_empty_exc(const std::string& message) : std::runtime_error{message} {}
};

#endif //HW_02_HUFFMAN_MY_EXCEPTION_H
