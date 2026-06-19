#include "rubik.hpp"
#include <ctime>

static Move baseMoveFromFace(char face, size_t pos)
{
    switch (face) {
        case 'R': return R1;
        case 'F': return F1;
        case 'L': return L1;
        case 'B': return B1;
        case 'U': return U1;
        case 'D': return D1;
        default:
            throw std::invalid_argument(
                std::string("Invalid face '") + face +
                "' at position " + std::to_string(pos)
            );
    }
}

std::vector<Move> parser(std::string input)
{
    std::vector<Move> scramblers;
    const size_t len = input.size();
    for (size_t i = 0; i < len; i++)
    {
        if (std::isspace((unsigned char)input[i]))
            continue;

        char face = input[i];
        if (!std::isupper((unsigned char)face))
            throw std::invalid_argument(std::string("Expected uppercase face letter at position ") + std::to_string(i) + ", got '" + face + "'");

        Move base = baseMoveFromFace(face, i);
        Move move = base;
        i++;

        if (i < len && !std::isspace((unsigned char)input[i]))
        {
            char mod = input[i];

            if (mod == '2')
                move = static_cast<Move>(base + 1);
            else if (mod == '\'')
                move = static_cast<Move>(base + 2);
            else
                throw std::invalid_argument(std::string("Unexpected character '") + input[i] + "' after move token ending at position " + std::to_string(i) + ". Moves must be separated by whitespace.");
        }
        scramblers.push_back(move);
    }

    if (scramblers.empty())
        throw std::invalid_argument("Input string contains no valid moves.");
    
    return scramblers;
}

std::vector<Move> scrambler()
{
    std::vector<Move> scramblers;
    std::srand(time(NULL));
    int lastFace = -1;

    while (scramblers.size() < 22)
    {
        Move move = static_cast<Move>(std::rand() % 18);
        int currentFace = static_cast<int>(move) / 3;

        if (currentFace != lastFace)
        {
            scramblers.push_back(move);
            lastFace = currentFace;
        }
    }
    return scramblers;
}
