#ifndef HW_02_HUFFMAN_HUFFMAN_TREE_H
#define HW_02_HUFFMAN_HUFFMAN_TREE_H

#include <queue>
#include <map>
#include "huffman_tree_node.h"

class huffman_tree {
private:
    std::priority_queue<huffman_tree_node::ptr, std::vector<huffman_tree_node::ptr>, huffman_tree_node::compare> queue_;

public:
    huffman_tree() = default;
    huffman_tree_node::ptr create_tree(const std::map<char, size_t>& char_to_frequency);
    void match_code(const huffman_tree_node::ptr& node, const std::string& code, std::vector<std::string>& codes);
    [[nodiscard]] std::shared_ptr<huffman_tree_node> get_root() const;
};

#endif //HW_02_HUFFMAN_HUFFMAN_TREE_H
