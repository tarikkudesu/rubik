#include "Tables.hpp"
#include <fstream>

bool validPhase2Move(int move)
{
    const int face = move / 3;
    const int power = move % 3;
    return face == 0 || face == 3 || power == 1;
}

const Tables& Tables::instance()
{
    static const Tables tables = Tables::generate();
    return tables;
}

Tables Tables::generate()
{
    Tables tables;

    tables.twistMove = makeTwistTable();
    tables.flipMove = makeFlipTable();
    tables.udSliceMove = makeUdSliceTable();

    tables.edge4Move = makeEdge4Table();
    tables.edge8Move = makeEdge8Table();
    tables.cornerMove = makeCornerTable();

    tables.udSliceTwistPrune = tables.makeUdSliceTwistPrune();
    tables.udSliceFlipPrune = tables.makeUdSliceFlipPrune();
    tables.edge4Edge8Prune = tables.makeEdge4Edge8Prune();
    tables.edge4CornerPrune = tables.makeEdge4CornerPrune();

    return tables;
}

int Tables::phase1TwistCost(int udSlice, int twist) const
{
    return udSliceTwistPrune[static_cast<std::size_t>(udSlice * TWIST + twist)];
}

int Tables::phase1FlipCost(int udSlice, int flip) const
{
    return udSliceFlipPrune[static_cast<std::size_t>(udSlice * FLIP + flip)];
}

int Tables::phase2Edge8Cost(int edge4, int edge8) const
{
    return edge4Edge8Prune[static_cast<std::size_t>(edge4 * EDGE8 + edge8)];
}

int Tables::phase2CornerCost(int edge4, int corner) const {
    return edge4CornerPrune[static_cast<std::size_t>(edge4 * CORNER + corner)];
}

std::vector<Tables::MoveRow> Tables::makeTwistTable()
{
    // std::ofstream file;
    // file.open("twisttable", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: twisttable");

    std::vector<MoveRow> table(TWIST);
    CubieCube cube;

    for (int twist = 0; twist < TWIST; ++twist)
    {
        cube = CubieCube();
        cube.setTwist(twist);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.cornerMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                table[static_cast<std::size_t>(twist)][static_cast<std::size_t>(3 * face + power)] = cube.twist();
                // file << cube.twist() << " ";
            }
            cube.cornerMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<Tables::MoveRow> Tables::makeFlipTable()
{
    // std::ofstream file;
    // file.open("fliptable", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: fliptable");

    std::vector<MoveRow> table(FLIP);
    CubieCube cube;

    for (int flip = 0; flip < FLIP; ++flip)
    {
        cube = CubieCube();
        cube.setFlip(flip);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                table[static_cast<std::size_t>(flip)][static_cast<std::size_t>(3 * face + power)] = cube.flip();
                // file << cube.flip() << " ";
            }
            cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<Tables::MoveRow> Tables::makeUdSliceTable()
{
    // std::ofstream file;
    // file.open("UdSlicetable", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: UdSlicetable");

    std::vector<MoveRow> table(UDSLICE);
    CubieCube cube;

    for (int i = 0; i < UDSLICE; ++i)
    {
        cube = CubieCube();
        cube.setUdSlice(i);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                table[static_cast<std::size_t>(i)][static_cast<std::size_t>(3 * face + power)] = cube.udSlice();
                // file << cube.udSlice() << " ";
            }
            cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<Tables::MoveRow> Tables::makeEdge4Table()
{
    // std::ofstream file;
    // file.open("Edge4table", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: Edge4table");

    std::vector<MoveRow> table(EDGE4);
    CubieCube cube;
    for (int i = 0; i < EDGE4; ++i)
    {
        cube = CubieCube();
        cube.setEdge4(i);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                const int move = 3 * face + power;
                table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] =
                    validPhase2Move(move) ? cube.edge4() : -1;
                // file << table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] << " ";
            }
            cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<Tables::MoveRow> Tables::makeEdge8Table()
{
    // std::ofstream file;
    // file.open("Edge8table", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: Edge8table");

    std::vector<MoveRow> table(EDGE8);
    CubieCube cube;

    for (int i = 0; i < EDGE8; ++i)
    {
        cube = CubieCube();
        cube.setEdge8(i);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                const int move = 3 * face + power;
                table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] =
                    validPhase2Move(move) ? cube.edge8() : -1;
                // file << table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] << " ";
            }
            cube.edgeMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<Tables::MoveRow> Tables::makeCornerTable()
{
    // std::ofstream file;
    // file.open("Cornertable", std::ios::trunc);

    // if (!file.is_open())
    //     throw std::runtime_error("Failed to open file: Cornertable");

    std::vector<MoveRow> table(CORNER);
    CubieCube cube;
    for (int i = 0; i < CORNER; ++i)
    {
        cube = CubieCube();
        cube.setCorner(i);
        for (int face = 0; face < 6; ++face)
        {
            for (int power = 0; power < 3; ++power)
            {
                cube.cornerMultiply(moveCubes()[static_cast<std::size_t>(face)]);
                const int move = 3 * face + power;
                table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] =
                    validPhase2Move(move) ? cube.corner() : -1;
                // file << table[static_cast<std::size_t>(i)][static_cast<std::size_t>(move)] << " ";
            }
            cube.cornerMultiply(moveCubes()[static_cast<std::size_t>(face)]);
        }
        // file << std::endl;
    }
    return table;
}

std::vector<int8_t> Tables::makeUdSliceTwistPrune() const
{
    std::vector<int8_t> prune(static_cast<std::size_t>(UDSLICE * TWIST), -1);
    prune[0] = 0;
    int count = 1;
    int depth = 0;
    while (count < UDSLICE * TWIST)
    {
        for (int i = 0; i < UDSLICE * TWIST; ++i)
        {
            if (prune[static_cast<std::size_t>(i)] != depth)
            {
                continue;
            }
            const int udSlice = i / TWIST;
            const int twist = i % TWIST;
            for (int move = 0; move < MOVES; ++move)
            {
                const int next = udSliceMove[static_cast<std::size_t>(udSlice)][static_cast<std::size_t>(move)] * TWIST +
                                twistMove[static_cast<std::size_t>(twist)][static_cast<std::size_t>(move)];
                if (prune[static_cast<std::size_t>(next)] == -1)
                {
                    prune[static_cast<std::size_t>(next)] = static_cast<int8_t>(depth + 1);
                    ++count;
                }
            }
        }
        ++depth;
    }
    return prune;
}

std::vector<int8_t> Tables::makeUdSliceFlipPrune() const
{
    std::vector<int8_t> prune(static_cast<std::size_t>(UDSLICE * FLIP), -1);
    prune[0] = 0;
    int count = 1;
    int depth = 0;

    while (count < UDSLICE * FLIP)
    {
        for (int i = 0; i < UDSLICE * FLIP; ++i)
        {
            if (prune[static_cast<std::size_t>(i)] != depth)
            {
                continue;
            }
            const int udSlice = i / FLIP;
            const int flip = i % FLIP;
            for (int move = 0; move < MOVES; ++move)
            {
                const int next = udSliceMove[static_cast<std::size_t>(udSlice)][static_cast<std::size_t>(move)] * FLIP +
                                flipMove[static_cast<std::size_t>(flip)][static_cast<std::size_t>(move)];
                if (prune[static_cast<std::size_t>(next)] == -1)
                {
                    prune[static_cast<std::size_t>(next)] = static_cast<int8_t>(depth + 1);
                    ++count;
                }
            }
        }
        ++depth;
    }
    return prune;
}

std::vector<int8_t> Tables::makeEdge4Edge8Prune() const
{
    std::vector<int8_t> prune(static_cast<std::size_t>(EDGE4 * EDGE8), -1);
    prune[0] = 0;
    int count = 1;
    int depth = 0;

    while (count < EDGE4 * EDGE8)
    {
        for (int i = 0; i < EDGE4 * EDGE8; ++i)
        {
            if (prune[static_cast<std::size_t>(i)] != depth)
            {
                continue;
            }
            const int edge4 = i / EDGE8;
            const int edge8 = i % EDGE8;
            for (int move = 0; move < MOVES; ++move)
            {
                const int nextEdge4 = edge4Move[static_cast<std::size_t>(edge4)][static_cast<std::size_t>(move)];
                const int nextEdge8 = edge8Move[static_cast<std::size_t>(edge8)][static_cast<std::size_t>(move)];
                if (nextEdge4 < 0 || nextEdge8 < 0)
                {
                    continue;
                }
                const int next = nextEdge4 * EDGE8 + nextEdge8;
                if (prune[static_cast<std::size_t>(next)] == -1)
                {
                    prune[static_cast<std::size_t>(next)] = static_cast<int8_t>(depth + 1);
                    ++count;
                }
            }
        }
        ++depth;
    }
    return prune;
}

std::vector<int8_t> Tables::makeEdge4CornerPrune() const
{
    std::vector<int8_t> prune(static_cast<std::size_t>(EDGE4 * CORNER), -1);
    prune[0] = 0;
    int count = 1;
    int depth = 0;
    while (count < EDGE4 * CORNER)
    {
        for (int i = 0; i < EDGE4 * CORNER; ++i)
        {
            if (prune[static_cast<std::size_t>(i)] != depth)
            {
                continue;
            }
            const int edge4 = i / CORNER;
            const int corner = i % CORNER;
            for (int move = 0; move < MOVES; ++move)
            {
                const int nextEdge4 = edge4Move[static_cast<std::size_t>(edge4)][static_cast<std::size_t>(move)];
                const int nextCorner = cornerMove[static_cast<std::size_t>(corner)][static_cast<std::size_t>(move)];
                if (nextEdge4 < 0 || nextCorner < 0)
                {
                    continue;
                }
                const int next = nextEdge4 * CORNER + nextCorner;
                if (prune[static_cast<std::size_t>(next)] == -1)
                {
                    prune[static_cast<std::size_t>(next)] = static_cast<int8_t>(depth + 1);
                    ++count;
                }
            }
        }
        ++depth;
    }
    return prune;
}
