

#include "Solver.hpp"

#define MAX_DEPTH 50

std::size_t Solver::indexOf(int value)
{
    return static_cast<std::size_t>(value);
}

bool    Solver::isPhaseTwoMove(int face, int power)
{
    return !(face == 1 || face == 2 || face == 4 || face == 5) || power == 2;
}

const std::vector<Move> &Solver::buildSolution(int length)
{
    for (int i = 0; i < length; ++i)
        this->solution.push_back(FaceToMove(path.axis[Solver::indexOf(i)], path.power[Solver::indexOf(i)]));
    return solution;
}

int Solver::phaseTwoHeuristic(int depth)
{
    return std::max(
        tables.phase2CornerCost(phaseTwo.edge4[indexOf(depth)], phaseTwo.corner[indexOf(depth)]),
        tables.phase2Edge8Cost(phaseTwo.edge4[indexOf(depth)], phaseTwo.edge8[indexOf(depth)])
    );
}

void Solver::initializePhaseTwo(int length)
{
    cube = initialCube;
    for (int i = 0; i < length; ++i)
    for (int j = 0; j < path.power[indexOf(i)]; ++j)
        cube.move(path.axis[indexOf(i)]);

    phaseTwo.edge4[indexOf(length)] = cube.edge4();
    phaseTwo.edge8[indexOf(length)] = cube.edge8();
    phaseTwo.corner[indexOf(length)] = cube.corner();
    phaseTwo.minDist[indexOf(length)] = phaseTwoHeuristic(length);
}

void Solver::applyPhaseTwoMove(int depth, int move) {
    phaseTwo.edge4[indexOf(depth + 1)] =
        tables.edge4Move[indexOf(phaseTwo.edge4[indexOf(depth)])][indexOf(move)];
    phaseTwo.edge8[indexOf(depth + 1)] =
        tables.edge8Move[indexOf(phaseTwo.edge8[indexOf(depth)])][indexOf(move)];
    phaseTwo.corner[indexOf(depth + 1)] =
        tables.cornerMove[indexOf(phaseTwo.corner[indexOf(depth)])][indexOf(move)];
    phaseTwo.minDist[indexOf(depth + 1)] = phaseTwoHeuristic(depth + 1);
}

SearchResult Solver::tryPhaseTwoDepth(int length, int depth)
{
    if (phaseTwo.minDist[indexOf(length)] == 0)
        return SearchResult { SearchStatus::Found, length };

    if (phaseTwo.minDist[indexOf(length)] > depth)
        return SearchResult { SearchStatus::NotFound, 0 };

    for (int face = 0; face < 6; ++face)
    {
        if (repeatsPreviousAxis(length, face))
            continue;

        for (int power = 1; power < 4; ++power)
        {
            if (!Solver::isPhaseTwoMove(face, power)) continue;

            path.axis[indexOf(length)] = face;
            path.power[indexOf(length)] = power;
            applyPhaseTwoMove(length, 3 * face + power - 1);

            const SearchResult result = tryPhaseTwoDepth(length + 1, depth - 1);
            if (result.status != SearchStatus::NotFound)
                return result;
        }
    }
    return SearchResult { SearchStatus::NotFound, 0 };
}

SearchResult Solver::searchPhaseTwoDepths(int length)
{
    for (int depth = 0; depth <= MAX_DEPTH - length; ++depth)
    {
        const SearchResult result = tryPhaseTwoDepth(length, depth);
        if (result.status != SearchStatus::NotFound)
            return result;
    }
    return SearchResult { SearchStatus::NotFound, 0 };
}

//------------ --------------- --------------- -------------

int Solver::phaseOneHeuristic(int depth)
{
    return std::max(
        tables.phase1TwistCost(phaseOne.udSlice[indexOf(depth)], phaseOne.twist[indexOf(depth)]),
        tables.phase1FlipCost(phaseOne.udSlice[indexOf(depth)], phaseOne.flip[indexOf(depth)])
    );
}

void Solver::applyPhaseOneMove(int depth, int move)
{
    phaseOne.twist[indexOf(depth + 1)] =
        tables.twistMove[indexOf(phaseOne.twist[indexOf(depth)])][indexOf(move)];
    phaseOne.flip[indexOf(depth + 1)] =
        tables.flipMove[indexOf(phaseOne.flip[indexOf(depth)])][indexOf(move)];
    phaseOne.udSlice[indexOf(depth + 1)] =
        tables.udSliceMove[indexOf(phaseOne.udSlice[indexOf(depth)])][indexOf(move)];
    phaseOne.minDist[indexOf(depth + 1)] = phaseOneHeuristic(depth + 1);
}

bool Solver::repeatsPreviousAxis(int depth, int face)
{
    if (depth == 0) return false;
    const int previous = path.axis[indexOf(depth - 1)];
    return previous == face || previous == face + 3;
}

SearchResult Solver::searchPhaseOneCandidatesAtDepth(int length, int depth)
{
    if (phaseOne.minDist[indexOf(length)] == 0)
    {
        initializePhaseTwo(length);
        return searchPhaseTwoDepths(length);
    }

    if (phaseOne.minDist[indexOf(length)] > depth)
        return SearchResult { SearchStatus::NotFound, 0 };

    for (int face = 0; face < 6; ++face)
    {
        if (repeatsPreviousAxis(length, face))
            continue;

        for (int power = 1; power < 4; ++power)
        {
            path.axis[indexOf(length)] = face;
            path.power[indexOf(length)] = power;
            applyPhaseOneMove(length, 3 * face + power - 1);
            const SearchResult result = searchPhaseOneCandidatesAtDepth(length + 1, depth - 1);
            if (result.status != SearchStatus::NotFound)
                return result;
        }
    }
    return SearchResult { SearchStatus::NotFound, 0 };
}

SearchResult Solver::searchPhaseOneDepths()
{
    for (int depth = 0; depth <= MAX_DEPTH; ++depth)
    {
        const SearchResult result = searchPhaseOneCandidatesAtDepth(0, depth);
        if (result.status != SearchStatus::NotFound)
            return result;
    }
    return SearchResult { SearchStatus::NotFound, 0 };
}

void Solver::initializeSearch()
{
    const std::size_t size = indexOf(MAX_DEPTH + 1);

    path.axis.assign(size, 0);
    path.power.assign(size, 0);

    phaseOne.twist.assign(size, 0);
    phaseOne.flip.assign(size, 0);
    phaseOne.udSlice.assign(size, 0);
    phaseOne.minDist.assign(size, 0);

    phaseTwo.corner.assign(size, 0);
    phaseTwo.edge4.assign(size, 0);
    phaseTwo.edge8.assign(size, 0);
    phaseTwo.minDist.assign(size, 0);

    phaseOne.twist[0] = cube.twist();
    phaseOne.flip[0] = cube.flip();
    phaseOne.udSlice[0] = cube.udSlice();
    phaseOne.minDist[0] = phaseOneHeuristic(0);

    phaseTwo.corner[0] = cube.corner();
    phaseTwo.edge4[0] = cube.edge4();
    phaseTwo.edge8[0] = cube.edge8();
}

const std::vector<Move> &Solver::solve()
{
    this->initializeSearch();
    const SearchResult result = this->searchPhaseOneDepths();
    if (result.status == SearchStatus::Found)
        return buildSolution(result.length);
    throw std::runtime_error("no solution found within max length out");
}
