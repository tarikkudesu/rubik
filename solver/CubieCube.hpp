#pragma once

#include "Pieces.hpp"

int choose(int n, int k);

class CubieCube
{
    public:
        std::array<int, 8>      cp { };
        std::array<int, 8>      co { };
        std::array<int, 12>     ep { };
        std::array<int, 12>     eo { };

        CubieCube();
        CubieCube(const std::vector<Move> &scramblers);
        CubieCube(std::array<int, 8> cp, std::array<int, 8> co,
                std::array<int, 12> ep, std::array<int, 12> eo);

        void            move(int face);
        void            move(const Face &face);
        void            multiply(const CubieCube& b);
        void            edgeMultiply(const CubieCube& b);
        void            cornerMultiply(const CubieCube& b);

        int             verify() const;
        int             edgeParity() const;
        int             cornerParity() const;

        int             flip() const;
        int             edge() const;
        int             twist() const;
        int             edge4() const;
        int             edge8() const;
        int             corner() const;
        int             udSlice() const;
        void            setFlip(int value);
        void            setEdge(int value);
        void            setTwist(int value);
        void            setEdge4(int value);
        void            setEdge8(int value);
        void            setCorner(int value);
        void            setUdSlice(int value);
};

const std::array<CubieCube, 6>& moveCubes();