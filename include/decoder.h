#ifndef HW_02_HUFFMAN_DECODER_H
#define HW_02_HUFFMAN_DECODER_H

#include <cstdio>
#include <string>
#include <queue>
#include <map>
#include <fstream>
#include "huffman_tree.h"

class decoder {
private:
    const std::string input_filename_;
    const std::string output_filename_;
    std::vector<std::string> codes_;
    std::map<char, size_t> char_to_frequency_{};
    huffman_tree tree_{};
    std::string sequence_;
    std::string decoded_;
    size_t extra_data_ = 0;

public:
    decoder(const std::string& input_filename, const std::string& output_filename) :
            input_filename_(input_filename), output_filename_(output_filename) {
        codes_.resize(256);
    };

    void decode();
    void get_information();
    void decode_data();
    void write_data();
    void print_information();
};

#endif //HW_02_HUFFMAN_DECODER_H
