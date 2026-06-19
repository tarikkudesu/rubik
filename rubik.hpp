#ifndef MAIN_HPP
#define MAIN_HPP

#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <string>
#include <chrono>
#include <optional>
#include <memory>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <queue>
#include "./solver/Solver.hpp"

#define BLUE100    CLITERAL(Color){ 198, 212, 255, 255 }   // LightBlue
#define BLUE200    CLITERAL(Color){ 167, 192, 254, 255 }   // LightBlue
#define BLUE300    CLITERAL(Color){ 133, 171, 253, 255 }   // LightBlue
#define BLUE400    CLITERAL(Color){ 93, 152, 252, 255 }    // LightBlue
#define BLUE500    CLITERAL(Color){ 15, 133, 250, 255 }    // LightBlue
#define BLUE900    CLITERAL(Color){ 44, 71, 125, 255 }       // background
#define BACKGROUND CLITERAL(Color){ 8, 16, 32, 255 }       // background

std::vector<Move> parser(std::string input);
std::vector<Move>  scrambler();

const char* moveToString(Move m);

#endif
