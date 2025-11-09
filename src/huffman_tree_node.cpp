#include "huffman_tree_node.h"

size_t huffman_tree_node::get_frequency() const {
    return frequency_;
}

unsigned char huffman_tree_node::get_byte() const {
    return symbol_;
}
