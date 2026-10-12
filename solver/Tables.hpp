#pragma once

#include "CubieCube.hpp"

class Tables
{
    public:
        static constexpr int TWIST      =   2187;
        static constexpr int FLIP       =   2048;
        static constexpr int UDSLICE    =   495;
        static constexpr int EDGE4      =   24;
        static constexpr int EDGE8      =   40320;
        static constexpr int CORNER     =   40320;
        static constexpr int MOVES      =   18;

        using MoveRow                   =   std::array<int, MOVES>;

        std::vector<MoveRow>            flipMove;
        std::vector<MoveRow>            twistMove;
        std::vector<MoveRow>            edge4Move;
        std::vector<MoveRow>            edge8Move;
        std::vector<MoveRow>            cornerMove;
        std::vector<MoveRow>            udSliceMove;

        std::vector<int8_t>             edge4Edge8Prune;
        std::vector<int8_t>             udSliceFlipPrune;
        std::vector<int8_t>             edge4CornerPrune;
        std::vector<int8_t>             udSliceTwistPrune;

        static const Tables&            instance();
        static Tables                   generate();

        int                             phase1FlipCost(int udSlice, int flip) const;
        int                             phase2Edge8Cost(int edge4, int edge8) const;
        int                             phase1TwistCost(int udSlice, int twist) const;
        int                             phase2CornerCost(int edge4, int corner) const;

    private:
        static std::vector<MoveRow>     makeFlipTable();
        static std::vector<MoveRow>     makeTwistTable();
        static std::vector<MoveRow>     makeEdge4Table();
        static std::vector<MoveRow>     makeEdge8Table();
        static std::vector<MoveRow>     makeCornerTable();
        static std::vector<MoveRow>     makeUdSliceTable();

        std::vector<int8_t>             makeEdge4Edge8Prune() const;
        std::vector<int8_t>             makeUdSliceFlipPrune() const;
        std::vector<int8_t>             makeEdge4CornerPrune() const;
        std::vector<int8_t>             makeUdSliceTwistPrune() const;
};
