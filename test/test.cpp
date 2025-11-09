#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "decoder.h"
#include "encoder.h"
#include "huffman_tree.h"
#include "huffman_tree_node.h"
#include "my_exception.h"

TEST_CASE("Creating Huffman tree 1") {
    std::map<char, size_t> char_to_frequency = {{'a', 3}, {'b', 2}, {'c', 1}};
    huffman_tree tree;
    auto root = tree.create_tree(char_to_frequency);

    SUBCASE("Root node is not nullptr") {
        CHECK(root != nullptr);
    }

    SUBCASE("Root node contains the correct frequency") {
        CHECK(root->get_frequency() == 6);
    }

    SUBCASE("Root node contains the correct byte") {
        CHECK(root->get_byte() == ' ');
    }
}

TEST_CASE("Creating Huffman tree 2") {
    std::map<char, size_t> char_to_frequency = {{'a', 114}};
    huffman_tree tree;
    auto root = tree.create_tree(char_to_frequency);

    SUBCASE("Root node is not nullptr") {
        CHECK(root != nullptr);
    }

    SUBCASE("Root node contains the correct frequency") {
        CHECK(root->get_frequency() == 114);
    }
}

TEST_CASE("Matching codes 1") {
    std::map<char, size_t> char_to_frequency = {{'a', 3}, {'b', 2}, {'c', 1}};
    huffman_tree tree;
    auto root = tree.create_tree(char_to_frequency);

    std::vector<std::string> codes(256);

    tree.match_code(root, "", codes);

    SUBCASE("Character 'a' has the correct code") {
        CHECK(codes['a'] == "0");
    }

    SUBCASE("Character 'b' has the correct code") {
        CHECK(codes['b'] == "10");
    }

    SUBCASE("Character 'c' has the correct code") {
        CHECK(codes['c'] == "11");
    }
}

TEST_CASE("Matching codes 2") {
    std::map<char, size_t> char_to_frequency = {{'a', 114}};
    huffman_tree tree;
    auto root = tree.create_tree(char_to_frequency);

    std::vector<std::string> codes(256);

    tree.match_code(root, "", codes);

    SUBCASE("Character 'a' has the correct code") {
        CHECK(codes['a'] == "");
    }
}

TEST_CASE("Encoding/decoding file with size 1.2MB") {
    encoder enc = encoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file.txt", "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding");
    enc.encode();

    decoder dec = decoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding", "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded");
    dec.decode();

    std::ifstream initial("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file.txt", std::ifstream::binary);
    std::ifstream final("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded", std::ifstream::binary);

    CHECK(initial.is_open());
    CHECK(final.is_open());

    initial.seekg(0, std::ios::end);
    final.seekg(0, std::ios::end);
    CHECK(initial.tellg() == final.tellg());

    initial.seekg(0, std::ios::beg);
    final.seekg(0, std::ios::beg);

    char initial_byte, final_byte;
    bool files_are_identical = true;
    while (initial.get(initial_byte) && final.get(final_byte)) {
        if (initial_byte != final_byte) {
            files_are_identical = false;
            break;
        }
    }

    CHECK(files_are_identical);
}

TEST_CASE("Encoding/decoding file with 1 symbol") {
    encoder enc = encoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file1", "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding1");
    enc.encode();

    decoder dec = decoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding1", "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded1");
    dec.decode();

    std::ifstream initial("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file1", std::ifstream::binary);
    std::ifstream final("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded1", std::ifstream::binary);

    CHECK(initial.is_open());
    CHECK(final.is_open());

    initial.seekg(0, std::ios::end);
    final.seekg(0, std::ios::end);
    CHECK(initial.tellg() == final.tellg());

    initial.seekg(0, std::ios::beg);
    final.seekg(0, std::ios::beg);

    char initial_byte, final_byte;
    bool files_are_identical = true;
    while (initial.get(initial_byte) && final.get(final_byte)) {
        if (initial_byte != final_byte) {
            files_are_identical = false;
            break;
        }
    }

    CHECK(files_are_identical);
}

TEST_CASE("Encoding/decoding empty file") {
    try {
        encoder enc = encoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file2",
                              "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding2");
        enc.encode();

        decoder dec = decoder("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/after_encoding2",
                              "/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded2");
        dec.decode();

        std::ifstream initial("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/file2",
                              std::ifstream::binary);
        std::ifstream final("/Users/Artem/Desktop/C++_v2/labs-mokrousov/hw-02_huffman/samples/decoded2",
                            std::ifstream::binary);

        CHECK(initial.is_open());
        CHECK(final.is_open());

        initial.seekg(0, std::ios::end);
        final.seekg(0, std::ios::end);
        CHECK(initial.tellg() == final.tellg());

        initial.seekg(0, std::ios::beg);
        final.seekg(0, std::ios::beg);

        bool files_are_identical = false;
        CHECK(files_are_identical);
    }
    catch (file_is_empty_exc& ex) {
        bool files_are_identical = true;
        CHECK(files_are_identical);
    }
}
