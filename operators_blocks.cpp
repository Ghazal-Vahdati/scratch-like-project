//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getOperatorsBlocks() {
    return {
            {PLUS, "operators", "() + ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {MINUS, "operators", "() - ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {MULTIPLY, "operators", "() * ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {DIVIDE, "operators", "() / ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {GREATER_THAN, "operators", "() > ()",
             {89, 192, 89, 255}, true, true, false, false, 0, 0, "", ""},
            {SMALLER_THAN, "operators", "() < ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {EQUALS, "operators", "() = ()", {89, 192, 89, 255},
             true, true, false, false, 0, 0, "", ""},
            {AND, "operators", "() and ()", {89, 192, 89, 255},
             false, false, false, false, 0, 0, "", ""},
            {OR, "operators", "() or ()", {89, 192, 89, 255},
             false, false, false, false, 0, 0, "", ""},
            {NOT, "operators", "not ()", {89, 192, 89, 255},
             false, false, false, false, 0, 0, "", ""},
            {JOIN, "operators", "Join hello world", {89, 192, 89, 255},
             false, false, true, true, 0, 0, "hello", "world"},
            {LETTER_N_OF, "operators", "Letter 1 of world", {89, 192, 89, 255},
             true, false, true, false, 1, 0, "world", ""},
            {LENGTH_OF, "operators", "Length of world", {89, 192, 89, 255},
             false, false, true, false, 0, 0, "world", ""}
    };
}