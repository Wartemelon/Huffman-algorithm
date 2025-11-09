#include <iostream>
#include <bitset>
#include "encoder.h"
#include "my_exception.h"

void encoder::encode() {
    get_information();
    encode_data();
    write_data();
    print_information();
}

void encoder::get_information() {
    std::ifstream in;
    in.open(input_filename_, std::ios_base::binary);

    if (!in.is_open()) {
        throw std::runtime_error("File not opened");
    }

    if (in.peek() == EOF) {
        std::ofstream out(output_filename_, std::ofstream::binary);
        out.close();
        throw file_is_empty_exc("File is empty");
    }

    in.seekg(0, std::ios::end);
    size_of_input_file_ = in.tellg();
    in.seekg(0, std::ios::beg);

    char c;
    while (in.get(reinterpret_cast<char&>(c))) {
        input_string_ += c;
        char_to_frequency_[c]++;
    }

    in.close();
}

void encoder::encode_data() {
    auto root = tree_.create_tree(char_to_frequency_);
    tree_.match_code(root, "", codes_);
}

void encoder::write_data() {
    std::ofstream out(output_filename_, std::ofstream::binary);

    if (!out.is_open()) {
        throw std::runtime_error("File not opened");
    }

    size_t counter = char_to_frequency_.size();

    out.write(reinterpret_cast<char*>(&counter), sizeof(counter));
    extra_data_ += sizeof(counter);

    for (auto i : char_to_frequency_) {
        if (i.second != 0) {
            out.write(reinterpret_cast<char*>(const_cast<char*>(&i.first)), sizeof(i.first));
            out.write(reinterpret_cast<char*>(&i.second), sizeof(i.second));
            extra_data_ += sizeof(i.first);
            extra_data_ += sizeof(i.second);
        }
    }

    for (const auto& i : input_string_) {
        auto code = codes_[static_cast<unsigned char>(i)];
        encoded_ += code;
    }

    size_t amount_of_bytes = encoded_.size() / 8;
    size_t remainder = encoded_.size() % 8;

    out.write(reinterpret_cast<char*>(&amount_of_bytes), sizeof(amount_of_bytes));
    out.write(reinterpret_cast<char*>(&remainder), sizeof(remainder));
    extra_data_ += sizeof(amount_of_bytes);
    extra_data_ += sizeof(remainder);

    size_t i = 0;
    for (; i < amount_of_bytes; i++) {
        std::bitset<8> b(encoded_.substr(i * 8, 8));
        auto value = static_cast<char>(b.to_ulong());
        out.write(reinterpret_cast<char*>(&value), sizeof(value));
    }

    if (remainder > 0) {
        std::bitset<8> b (encoded_.substr(i * 8, remainder));
        auto value = static_cast<char>(b.to_ulong());
        out.write(reinterpret_cast<char*>(&value), sizeof(value));
    }

    out.close();
}

void encoder::print_information() {
    std::cout << size_of_input_file_ << std::endl;
    if (encoded_.size() % 8 == 0) {
        std::cout << encoded_.size() / 8 << std::endl;
    }
    else {
        std::cout << encoded_.size() / 8 + 1 << std::endl;
    }
    std::cout << extra_data_ << std::endl;
}
