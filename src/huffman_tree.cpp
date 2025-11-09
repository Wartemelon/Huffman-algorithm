#include "huffman_tree.h"

huffman_tree_node::ptr huffman_tree::create_tree(const std::map<char, size_t>& char_to_frequency) {
    for (const auto pair : char_to_frequency) {
        huffman_tree_node::ptr node = std::make_shared<huffman_tree_node>(pair.first, pair.second);
        queue_.push(node);
    }

    while (queue_.size() > 1) {
        huffman_tree_node::ptr left_node = queue_.top();
        queue_.pop();

        huffman_tree_node::ptr right_node = queue_.top();
        queue_.pop();

        huffman_tree_node::ptr new_node = std::make_shared<huffman_tree_node>(' ', left_node->get_frequency() + right_node->get_frequency());
        new_node->left_node = left_node;
        new_node->right_node = right_node;
        queue_.push(new_node);
    }

    return queue_.top();
}

void huffman_tree::match_code(const huffman_tree_node::ptr& node, const std::string& code, std::vector<std::string>& codes) {
    if (node->left_node != nullptr) {
        match_code(node->left_node, code + "1", codes);
    }

    if (node->right_node != nullptr) {
        match_code(node->right_node, code + "0", codes);
    }

    if (node->left_node == nullptr && node->right_node == nullptr) {
        codes[node->get_byte()] = code;
    }
}

std::shared_ptr<huffman_tree_node> huffman_tree::get_root() const {
    return queue_.top();
}
