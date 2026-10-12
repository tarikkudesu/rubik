#pragma once

#include <numeric>
#include <vector>
#include <algorithm>
#include <array>
#include <stdexcept>
#include <iostream>
#include <cstdint>
#include <string>
#include <chrono>
#include <cstddef>
#include <functional>

enum Face : int
{
    U = 0,
    R = 1,
    F = 2,
    D = 3,
    L = 4,
    B = 5
};
enum Corner : int
{
    URF = 0,
    UFL = 1,
    ULB = 2, 
    UBR = 3,
    DFR = 4,
    DLF = 5,
    DBL = 6,
    DRB = 7
};
enum Edge : int
{
    UR = 0,
    UF = 1,
    UL = 2,
    UB = 3,
    DR = 4,
    DF = 5,
    DL = 6,
    DB = 7,
    FR = 8,
    FL = 9,
    BL = 10,
    BR = 11
};
enum Move : int {
    R1 = 0,
    R2,
    R3,
    F1,
    F2,
    F3,
    L1,
    L2,
    L3,
    B1,
    B2,
    B3,
    U1,
    U2,
    U3,
    D1,
    D2,
    D3,
    NO_MOVE
};

struct SearchPath
{
    std::vector<int> axis;
    std::vector<int> power;
};

struct PhaseOne
{
    std::vector<int> flip;
    std::vector<int> twist;
    std::vector<int> udSlice;
    std::vector<int> minDist;
};

struct PhaseTwo
{
    std::vector<int> edge4;
    std::vector<int> edge8;
    std::vector<int> corner;
    std::vector<int> minDist;
};

enum class SearchStatus
{
    Found,
    NotFound,
    TimedOut,
};

struct SearchResult
{
    SearchStatus status = SearchStatus::NotFound;
    int length = 0;
};

inline int index(Face value)    { return static_cast<int>(value); }
inline int index(Edge value)    { return static_cast<int>(value); }
inline int index(Corner value)  { return static_cast<int>(value); }

inline Move FaceToMove(int color, int power)
{
    switch (color)
    {
        case 0: switch (power)
            { case 1: return U1; case 2: return U2; case 3: return U3; default: break; } break;
        case 1: switch (power)
            { case 1: return R1; case 2: return R2; case 3: return R3; default: break; } break;
        case 2: switch (power)
            { case 1: return F1; case 2: return F2; case 3: return F3; default: break; } break;
        case 3: switch (power)
            { case 1: return D1; case 2: return D2; case 3: return D3; default: break; } break;
        case 4: switch (power)
            { case 1: return L1; case 2: return L2; case 3: return L3; default: break; } break;
        case 5: switch (power)
            { case 1: return B1; case 2: return B2; case 3: return B3; default: break; } break;
        default: break;
    }
    return NO_MOVE;
}

inline int colorFromChar(char c)
{
    switch (c) {
        case 'U': case 'u': return 0;
        case 'R': case 'r': return 1;
        case 'F': case 'f': return 2;
        case 'D': case 'd': return 3;
        case 'L': case 'l': return 4;
        case 'B': case 'b': return 5;
        default: throw std::invalid_argument("invalid color");
    }
}
