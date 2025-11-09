#include <iostream>
#include <bitset>
#include "decoder.h"
#include "my_exception.h"

void decoder::decode() {
    get_information();
    decode_data();
    write_data();
    print_information();
}

void decoder::get_information() {
    std::ifstream in(input_filename_, std::ifstream::binary);

    if (!in.is_open()) {
        throw std::runtime_error("File not opened");
    }

    if (in.peek() == EOF) {
        std::ofstream out(output_filename_, std::ofstream::binary);
        out.close();
        throw file_is_empty_exc("File is empty");
    }

    size_t counter = 0;
    in.read(reinterpret_cast<char*>(&counter), sizeof(counter));
    extra_data_ += sizeof(counter);

    size_t i = 0;
    while (i < counter) {
        char symbol;
        in.read(reinterpret_cast<char*>(&symbol), sizeof(symbol));
        extra_data_ += sizeof(symbol);

        size_t f = 0;
        in.read(reinterpret_cast<char*>(&f), sizeof(f));
        extra_data_ += sizeof(f);
        char_to_frequency_[symbol] = f;
        i++;
    }

    size_t amount_of_bytes = 0;
    size_t remainder = 0;

    in.read(reinterpret_cast<char*>(&amount_of_bytes), sizeof(amount_of_bytes));
    in.read(reinterpret_cast<char*>(&remainder), sizeof(remainder));
    extra_data_ += sizeof(amount_of_bytes);
    extra_data_ += sizeof(remainder);

    for (size_t j = 0; j < amount_of_bytes; j++) {
        char byte;
        in.read(reinterpret_cast<char*>(&byte), sizeof(byte));

        std::bitset<8> b(byte);
        sequence_ += b.to_string();
    }

    if (remainder > 0) {
        char byte;
        in.read(reinterpret_cast<char*>(&byte), sizeof(byte));

        std::bitset<8> b(byte);
        sequence_ += b.to_string().substr(8 - remainder, 8);
    }

    in.close();
}

void decoder::decode_data() {
    tree_.create_tree(char_to_frequency_);
    huffman_tree_node::ptr current = tree_.get_root();

    for (size_t i = 0; i < sequence_.size(); i++) {
        char symbol = sequence_[i];
        if (symbol == '1') {
            if (current->left_node != nullptr) {
                current = current->left_node;
                if (current->left_node == nullptr && current->right_node == nullptr) {
                    decoded_ += current->get_byte();
                    current = tree_.get_root();
                }
            }
        }
        else if (symbol == '0') {
            if (current->right_node != nullptr) {
                current = current->right_node;
                if (current->left_node == nullptr && current->right_node == nullptr) {
                    decoded_ += current->get_byte();
                    current = tree_.get_root();
                }
            }
        }
    }

    if (sequence_.size() == 0) {
        for (size_t i = 0; i < (*current).frequency_; i++) {
            decoded_ += (*current).symbol_;
        }
    }
}

void decoder::write_data() {
    std::ofstream out(output_filename_);

    if (!out.is_open()) {
        throw std::runtime_error("File not opened");
    }

    for (size_t i = 0; i < decoded_.length(); i++) {
        out << decoded_[i];
    }

    out.close();
}

void decoder::print_information() {
    if (sequence_.size() % 8 == 0) {
        std::cout << sequence_.size() / 8 << std::endl;
    }
    else {
        std::cout << sequence_.size() / 8 + 1 << std::endl;
    }
    std::cout << decoded_.size() << std::endl;
    std::cout << extra_data_ << std::endl;
}
