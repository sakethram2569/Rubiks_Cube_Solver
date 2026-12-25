// Tests for parseMoves(). Build and run:  ./test_parse_moves
#include "search.h"
#include <iostream>
#include <string>

static int failures = 0;

static void check(bool condition, const std::string& name) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << name << "\n";
    if (!condition) ++failures;
}

int main() {
    std::string error;

    auto moves = parseMoves("R U' F2", error);
    check(moves && moves->size() == 3, "parses three moves");
    check(moves && (*moves)[0].face == Cube::R && (*moves)[0].turns == 1, "R is a clockwise quarter turn");
    check(moves && (*moves)[1].face == Cube::U && (*moves)[1].turns == 3, "U' is three clockwise turns");
    check(moves && (*moves)[2].face == Cube::F && (*moves)[2].turns == 2, "F2 is a half turn");

    auto spaced = parseMoves("  D   L'\tB2 ", error);
    check(spaced && spaced->size() == 3, "extra spaces and tabs are ignored");

    auto empty = parseMoves("", error);
    check(empty && empty->empty(), "empty text gives no moves");

    check(!parseMoves("R X", error), "unknown face is rejected");
    check(!parseMoves("R3", error), "unknown suffix is rejected");
    check(!parseMoves("r", error), "lowercase (wide-move notation) is rejected");

    // A scramble followed by its inverse must leave the cube solved.
    auto there = parseMoves("R U F2 L' D B", error);
    auto back = parseMoves("B' D' L F2 U' R'", error);
    Cube cube;
    for (const Move& m : *there) cube.move(m.face, m.turns);
    check(!cube.isSolved(), "scramble changes the cube");
    for (const Move& m : *back) cube.move(m.face, m.turns);
    check(cube.isSolved(), "scramble then inverse returns to solved");

    std::cout << (failures == 0 ? "All tests passed\n" : "Some tests FAILED\n");
    return failures == 0 ? 0 : 1;
}
