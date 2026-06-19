#pragma once

#include "Tables.hpp"

class Solver
{
    private:
        struct SearchPath
        {
            std::vector<int> axis;
            std::vector<int> power;
        };

        struct PhaseOne
        {
            std::vector<int> twist;
            std::vector<int> flip;
            std::vector<int> udSlice;
            std::vector<int> minDist;
        };

        struct PhaseTwo
        {
            std::vector<int> corner;
            std::vector<int> edge4;
            std::vector<int> edge8;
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

        static std::size_t indexOf(int value) { return static_cast<std::size_t>(value); }
        static bool isPhaseTwoMove(int face, int power) { return !(face == 1 || face == 2 || face == 4 || face == 5) || power == 2; }


        const Tables        &tables;
        std::vector<Move>   solution;
        PhaseOne            phaseOne;
        PhaseTwo            phaseTwo;
        SearchPath          path;
        CubieCube           cube;
        CubieCube           initialCube;

        void initializeSearch();
        SearchResult searchPhaseOneDepths();
        int phaseOneHeuristic(int depth);
        void applyPhaseOneMove(int depth, int move);
        bool repeatsPreviousAxis(int depth, int face);
        SearchResult searchPhaseOneCandidatesAtDepth(int length, int depth);
        SearchResult tryPhaseTwoDepth(int length, int depth);
        void applyPhaseTwoMove(int depth, int move);
        SearchResult searchPhaseTwoDepths(int length);
        void initializePhaseTwo(int length);
        int phaseTwoHeuristic(int depth);
        const std::vector<Move> &buildSolution(int length);

    public:
        Solver(const std::vector<Move> &moves) : tables(Tables::instance()), cube(moves), initialCube(cube) { }

        const std::vector<Move> &solve();
};
