#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "constants.hpp"


// Convert square index to bitboard
constexpr Bitboard square_to_bitboard(Square square)
{
    return 1ULL << square;
}

// Combine an array of bitboards
constexpr Bitboard combine_bitboards(const std::vector<Bitboard>& bitboards)
{
    Bitboard result = EMPTY_BITBOARD;

    for (Bitboard bitboard : bitboards) {
        result |= bitboard;
    }

    return result;
}

// Pretty prints out a bitboard position in the terminal
void print_bitboard(Bitboard bitboard)
{
    std::cout << "\n     a   b   c   d   e   f   g   h |  ";
    std::cout << "\n--+--------------------------------+--";

    // For every coordinate
    for (int rank = 8; rank > 0; --rank) {

        // Print rank number on side
        std::cout << rank << " |";

        for (int file = 0; file < 8; ++file) {
            // Calculate the square index
            Square square = (rank - 1) * 8 + file;

            // If bitboard hits, print ##
            if (bitboard & (1ULL << square)) {
                std::cout << " ## ";
            }
            // If empty at spot, print ..
            else {
                std::cout << " .. ";
            }
        }
        // Print rank number on other side
        std::cout << "|  " << rank << '\n';
    }
    std::cout << "\n--+--------------------------------+--";
    std::cout << "\n     a   b   c   d   e   f   g   h |  \n\n";
}

// Pretty prints out the piece positions in the terminal
void print_board(const Bitboard pieces[2][6])
{
    constexpr char* labels[2][6] = {
        {"lp", "lN", "lB", "lR", "lQ", "lK"},
        {"dp", "dN", "dB", "dR", "dQ", "dK"}
    };

    std::cout << "\n     a   b   c   d   e   f   g   h |  ";
    std::cout << "\n--+--------------------------------+--";

    // For every coordinate
    for (int rank = 8; rank > 0; --rank) {

        // Print rank number on side
        std::cout << rank << " |";

        for (int file = 0; file < 8; ++file) {
            // Calculate the square index
            Square square = (rank - 1) * 8 + file;
            Bitboard mask = 1ULL << square;

            // Default empty label
            std::string label = "..";

            // Iterate through the pieces array
            for (int side = 0; side < 2; ++side) {
                for (int type = 0; type < 6; ++type) {
                    // If this piece is on this spot
                    if (pieces[side][type] & mask) {
                        // Update label
                        label = labels[side][type];
                    }
                }
            }

            std::cout << " " << label << " ";
        }
        // Print rank number on other side
        std::cout << "|  " << rank << '\n';
    }
    std::cout << "\n--+--------------------------------+--";
    std::cout << "\n     a   b   c   d   e   f   g   h |  \n\n";
}