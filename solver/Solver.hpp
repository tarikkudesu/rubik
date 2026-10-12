#pragma once

#include "Tables.hpp"

class Solver
{
    private:
        static std::size_t          indexOf(int value);
        static bool                 isPhaseTwoMove(int face, int power);


        CubieCube                   cube;
        SearchPath                  path;
        const Tables                &tables;
        std::vector<Move>           solution;
        CubieCube                   initialCube;
        PhaseOne                    phaseOne;
        PhaseTwo                    phaseTwo;

        void                        initializeSearch();
        SearchResult                searchPhaseOneDepths();
        int                         phaseOneHeuristic(int depth);
        void                        applyPhaseOneMove(int depth, int move);
        bool                        repeatsPreviousAxis(int depth, int face);
        SearchResult                searchPhaseOneCandidatesAtDepth(int length, int depth);
        SearchResult                tryPhaseTwoDepth(int length, int depth);
        void                        applyPhaseTwoMove(int depth, int move);
        SearchResult                searchPhaseTwoDepths(int length);
        void                        initializePhaseTwo(int length);
        int                         phaseTwoHeuristic(int depth);
        const std::vector<Move>     &buildSolution(int length);

    public:
        Solver(const std::vector<Move> &moves) : cube(moves), tables(Tables::instance()), initialCube(cube) { }

        const std::vector<Move> &solve();
};
