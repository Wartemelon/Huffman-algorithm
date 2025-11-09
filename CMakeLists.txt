cmake_minimum_required(VERSION 3.16)
project(hw-02_huffman)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -Wextra -Wall")

include_directories(include)

add_executable(hw-02_huffman
        src/huffman_tree_node.cpp
        src/main.cpp
        include/huffman_tree_node.h
        include/huffman_tree.h
        src/huffman_tree.cpp
        include/parser.h
        src/parser.cpp
        include/decoder.h
        include/encoder.h
        src/decoder.cpp
        src/encoder.cpp
        include/my_exception.h
)

add_executable(hw-02_huffman_test
        src/huffman_tree_node.cpp
        src/huffman_tree.cpp
        src/parser.cpp
        src/decoder.cpp
        src/encoder.cpp
        test/test.cpp
)
