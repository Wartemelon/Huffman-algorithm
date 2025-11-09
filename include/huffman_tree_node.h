#ifndef HW_02_HUFFMAN_HUFFMAN_TREE_NODE_H
#define HW_02_HUFFMAN_HUFFMAN_TREE_NODE_H

#include <cstddef>
#include <memory>
#include <string>

class huffman_tree_node {
private:
    char symbol_{0};
    size_t frequency_{0};

    using ptr = std::shared_ptr<huffman_tree_node>;
    ptr left_node;
    ptr right_node;

public:
    huffman_tree_node() = default;
    huffman_tree_node(char symbol, size_t frequency) : symbol_(symbol), frequency_(frequency) {}

    [[nodiscard]] size_t get_frequency() const;
    [[nodiscard]] unsigned char get_byte() const;

    class compare {
    public:
        bool operator()(const huffman_tree_node::ptr& left, const huffman_tree_node::ptr& right) const {
            return left->get_frequency() >= right->get_frequency();
        }
    };

    friend class huffman_tree;
    friend class decoder;
};

#endif //HW_02_HUFFMAN_HUFFMAN_TREE_NODE_H
