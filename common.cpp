#include "rubik.hpp"

const char* moveToString(Move m)
{
    switch (m)
    {
        case R1:    return "R"; 
        case R2:    return "R2";
        case R3:    return "R'";
        case F1:    return "F"; 
        case F2:    return "F2";
        case F3:    return "F'";
        case L1:    return "L"; 
        case L2:    return "L2";
        case L3:    return "L'";
        case B1:    return "B"; 
        case B2:    return "B2";
        case B3:    return "B'";
        case U1:    return "U"; 
        case U2:    return "U2";
        case U3:    return "U'";
        case D1:    return "D"; 
        case D2:    return "D2";
        case D3:    return "D'";
        default:    return "??";
    }
}
