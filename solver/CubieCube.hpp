#pragma once

#include "Pieces.hpp"

int choose(int n, int k);

class CubieCube
{
    public:
        std::array<int, 8> cp { };
        std::array<int, 8> co { };
        std::array<int, 12> ep { };
        std::array<int, 12> eo { };

        CubieCube();
        CubieCube(const std::vector<Move> &scramblers);
        CubieCube(std::array<int, 8> cp, std::array<int, 8> co,
                std::array<int, 12> ep, std::array<int, 12> eo);

        void move(int face);
        void move(const Face &face);
        void multiply(const CubieCube& b);
        void edgeMultiply(const CubieCube& b);
        void cornerMultiply(const CubieCube& b);

        int verify() const;
        int edgeParity() const;
        int cornerParity() const;

        int twist() const;
        void setTwist(int value);
        int flip() const;
        void setFlip(int value);
        int udSlice() const;
        void setUdSlice(int value);
        int edge4() const;
        void setEdge4(int value);
        int edge8() const;
        void setEdge8(int value);
        int corner() const;
        void setCorner(int value);
        int edge() const;
        void setEdge(int value);
};

const std::array<CubieCube, 6>& moveCubes();