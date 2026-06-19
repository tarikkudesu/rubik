#include "CubieCube.hpp"

constexpr std::array<int, 8> solvedCorners{0, 1, 2, 3, 4, 5, 6, 7};
constexpr std::array<int, 12> solvedEdges{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

template <std::size_t N>
int permutationToIndex(const std::array<int, N>& perm)
{
    int value = 0;
    for (int j = static_cast<int>(N) - 1; j > 0; --j)
    {
        int s = 0;
        for (int i = 0; i < j; ++i)
        {
            if (perm[static_cast<std::size_t>(i)] > perm[static_cast<std::size_t>(j)]) {
                ++s;
            }
        }
        value = j * (value + s);
    }
    return value;
}

template <std::size_t N>
std::array<int, N> indexToPermutation(int value)
{
    std::vector<int> pieces(N);
    std::iota(pieces.begin(), pieces.end(), 0);

    std::array<int, N> perm{};
    std::array<int, N - 1> coeffs{};
    for (int i = 1; i < static_cast<int>(N); ++i)
    {
        coeffs[static_cast<std::size_t>(i - 1)] = value % (i + 1);
        value /= (i + 1);
    }

    for (int i = static_cast<int>(N) - 2; i >= 0; --i)
    {
        const int source = i + 1 - coeffs[static_cast<std::size_t>(i)];
        perm[static_cast<std::size_t>(i + 1)] = pieces[static_cast<std::size_t>(source)];
        pieces.erase(pieces.begin() + source);
    }
    perm[0] = pieces[0];
    return perm;
}

int choose(int n, int k)
{
    if (k < 0 || k > n)
        return 0;
        
    int num = 1;
    int den = 1;
    const int limit = std::min(k, n - k);
    for (int i = 1; i <= limit; ++i)
    {
        num *= n;
        den *= i;
        --n;
    }
    return num / den;
}





CubieCube::CubieCube() : cp(solvedCorners), ep(solvedEdges)
{
    co.fill(0);
    eo.fill(0);
}

CubieCube::CubieCube(const std::vector<Move> &scramblers) : cp(solvedCorners), ep(solvedEdges)
{
    co.fill(0);
    eo.fill(0);

    for (auto m : scramblers)
    {
        switch (m)
        {
            case U1: move(U); break; case U2: move(U); move(U); break; case U3: move(U); move(U); move(U); break;
            case R1: move(R); break; case R2: move(R); move(R); break; case R3: move(R); move(R); move(R); break;
            case F1: move(F); break; case F2: move(F); move(F); break; case F3: move(F); move(F); move(F); break;
            case D1: move(D); break; case D2: move(D); move(D); break; case D3: move(D); move(D); move(D); break;
            case B1: move(B); break; case B2: move(B); move(B); break; case B3: move(B); move(B); move(B); break;
            case L1: move(L); break; case L2: move(L); move(L); break; case L3: move(L); move(L); move(L); break;

            default:
                break;
        }
    }
}

CubieCube::CubieCube(
        std::array<int, 8> cpValue, std::array<int, 8> coValue,
        std::array<int, 12> epValue, std::array<int, 12> eoValue
    ) : cp(cpValue), co(coValue), ep(epValue), eo(eoValue) {}




void CubieCube::cornerMultiply(const CubieCube& b)
{
    std::array<int, 8> cornerPerm{};
    std::array<int, 8> cornerOri{};
    for (std::size_t i = 0; i < 8; ++i)
    {
        cornerPerm[i] = cp[static_cast<std::size_t>(b.cp[i])];
        cornerOri[i] = (co[static_cast<std::size_t>(b.cp[i])] + b.co[i]) % 3;
    }
    cp = cornerPerm;
    co = cornerOri;
}

void CubieCube::edgeMultiply(const CubieCube& b) {
    std::array<int, 12> edgePerm{};
    std::array<int, 12> edgeOri{};
    for (std::size_t i = 0; i < 12; ++i) {
        edgePerm[i] = ep[static_cast<std::size_t>(b.ep[i])];
        edgeOri[i] = (eo[static_cast<std::size_t>(b.ep[i])] + b.eo[i]) % 2;
    }
    ep = edgePerm;
    eo = edgeOri;
}

void CubieCube::multiply(const CubieCube& b)
{
    cornerMultiply(b);
    edgeMultiply(b);
}

void CubieCube::move(const Face &face)
{
    multiply(moveCubes().at(static_cast<std::size_t>(face)));
}
void CubieCube::move(int face)
{
    multiply(moveCubes().at(static_cast<std::size_t>(face)));
}




int CubieCube::verify() const
{
    int total = 0;
    std::array<int, 12> edgeCount{};
    for (int e = 0; e < 12; ++e) {
        const int edgeValue = ep[static_cast<std::size_t>(e)];
        if (edgeValue < 0 || edgeValue >= 12) {
            return -2;
        }
        ++edgeCount[static_cast<std::size_t>(edgeValue)];
    }
    for (int count : edgeCount) {
        if (count != 1) {
            return -2;
        }
    }
    for (int value : eo) {
        total += value;
    }
    if (total % 2 != 0) {
        return -3;
    }

    std::array<int, 8> cornerCount{};

    for (int c = 0; c < 8; ++c) {
        const int cornerValue = cp[static_cast<std::size_t>(c)];
        if (cornerValue < 0 || cornerValue >= 8) {
            return -4;
        }
        ++cornerCount[static_cast<std::size_t>(cornerValue)];
    }
    for (int count : cornerCount) {
        if (count != 1) {
            return -4;
        }
    }
    total = 0;
    for (int value : co) {
        total += value;
    }
    if (total % 3 != 0) {
        return -5;
    }
    if (edgeParity() != cornerParity()) {
        return -6;
    }
    return 0;
}

int CubieCube::cornerParity() const {
    int s = 0;
    for (int i = 7; i > 0; --i) {
        for (int j = i - 1; j >= 0; --j) {
            if (cp[static_cast<std::size_t>(j)] > cp[static_cast<std::size_t>(i)]) {
                ++s;
            }
        }
    }
    return s % 2;
}

int CubieCube::edgeParity() const {
    int s = 0;
    for (int i = 11; i > 0; --i) {
        for (int j = i - 1; j >= 0; --j) {
            if (ep[static_cast<std::size_t>(j)] > ep[static_cast<std::size_t>(i)]) {
                ++s;
            }
        }
    }
    return s % 2;
}








int CubieCube::twist() const {
    int value = 0;
    for (int i = 0; i < 7; ++i)
        value = 3 * value + co[static_cast<std::size_t>(i)];
    return value;
}

void CubieCube::setTwist(int value)
{
    if (value < 0 || value >= 2187)
        throw std::out_of_range("twist out of range");

    int total = 0;
    for (int i = 0; i < 7; ++i)
    {
        const int x = value % 3;
        co[static_cast<std::size_t>(6 - i)] = x;
        total += x;
        value /= 3;
    }
    co[7] = (3 - total % 3) % 3;
}

int CubieCube::flip() const {
    int value = 0;
    for (int i = 0; i < 11; ++i) {
        value = 2 * value + eo[static_cast<std::size_t>(i)];
    }
    return value;
}

void CubieCube::setFlip(int value) {
    if (value < 0 || value >= 2048) {
        throw std::out_of_range("flip out of range");
    }
    int total = 0;
    for (int i = 0; i < 11; ++i) {
        const int x = value % 2;
        eo[static_cast<std::size_t>(10 - i)] = x;
        total += x;
        value /= 2;
    }
    eo[11] = (2 - total % 2) % 2;
}

int CubieCube::udSlice() const {
    int value = 0;
    int seen = 0;
    for (int j = 0; j < 12; ++j) {
        if (ep[static_cast<std::size_t>(j)] >= 8 && ep[static_cast<std::size_t>(j)] < 12) {
            ++seen;
        } else if (seen >= 1) {
            value += choose(j, seen - 1);
        }
    }
    return value;
}

void CubieCube::setUdSlice(int value) {
    if (value < 0 || value >= choose(12, 4)) {
        throw std::out_of_range("udslice out of range");
    }
    constexpr std::array<int, 4> sliceEdges{8, 9, 10, 11};
    constexpr std::array<int, 8> otherEdges{0, 1, 2, 3, 4, 5, 6, 7};

    ep.fill(7);
    int seen = 3;
    for (int j = 11; j >= 0; --j) {
        if (value - choose(j, seen) < 0) {
            ep[static_cast<std::size_t>(j)] = sliceEdges[static_cast<std::size_t>(seen)];
            --seen;
        } else {
            value -= choose(j, seen);
        }
    }

    int x = 0;
    for (int j = 0; j < 12; ++j) {
        if (ep[static_cast<std::size_t>(j)] == 7) {
            ep[static_cast<std::size_t>(j)] = otherEdges[static_cast<std::size_t>(x++)];
        }
    }
}

int CubieCube::edge4() const {
    std::array<int, 4> perm{ep[8], ep[9], ep[10], ep[11]};
    return permutationToIndex(perm);
}

void CubieCube::setEdge4(int value) {
    if (value < 0 || value >= 24) {
        throw std::out_of_range("edge4 out of range");
    }
    std::vector<int> pieces{8, 9, 10, 11};
    std::array<int, 3> coeffs{};
    for (int i = 1; i < 4; ++i) {
        coeffs[static_cast<std::size_t>(i - 1)] = value % (i + 1);
        value /= (i + 1);
    }
    for (int i = 2; i >= 0; --i) {
        const int source = i + 1 - coeffs[static_cast<std::size_t>(i)];
        ep[static_cast<std::size_t>(8 + i + 1)] = pieces[static_cast<std::size_t>(source)];
        pieces.erase(pieces.begin() + source);
    }
    ep[8] = pieces[0];
}

int CubieCube::edge8() const {
    std::array<int, 8> perm{};
    std::copy(ep.begin(), ep.begin() + 8, perm.begin());
    return permutationToIndex(perm);
}

void CubieCube::setEdge8(int value) {
    const auto perm = indexToPermutation<8>(value);
    std::copy(perm.begin(), perm.end(), ep.begin());
}

int CubieCube::corner() const {
    return permutationToIndex(cp);
}

void CubieCube::setCorner(int value) {
    cp = indexToPermutation<8>(value);
}

int CubieCube::edge() const {
    return permutationToIndex(ep);
}

void CubieCube::setEdge(int value) {
    ep = indexToPermutation<12>(value);
}

const std::array<CubieCube, 6>& moveCubes()
{
    static const std::array<CubieCube, 6> moves
    {
        // --- U : top face, clockwise ---
        CubieCube({3, 0, 1, 2, 4, 5, 6, 7}, {0, 0, 0, 0, 0, 0, 0, 0},
                  {3, 0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
 
        // --- R : right face, clockwise ---
        CubieCube({4, 1, 2, 0, 7, 5, 6, 3}, {2, 0, 0, 1, 1, 0, 0, 2},
                  {8, 1, 2, 3, 11, 5, 6, 7, 4, 9, 10, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
 
        // --- F : front face, clockwise ---
        CubieCube({1, 5, 2, 3, 0, 4, 6, 7}, {1, 2, 0, 0, 2, 1, 0, 0},
                  {0, 9, 2, 3, 4, 8, 6, 7, 1, 5, 10, 11}, {0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0}),
 
        // --- D : bottom face, clockwise ---
        CubieCube({0, 1, 2, 3, 5, 6, 7, 4}, {0, 0, 0, 0, 0, 0, 0, 0},
                  {0, 1, 2, 3, 5, 6, 7, 4, 8, 9, 10, 11}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
 
        // --- L : left face, clockwise ---
        CubieCube({0, 2, 6, 3, 4, 1, 5, 7}, {0, 1, 2, 0, 0, 2, 1, 0},
                  {0, 1, 10, 3, 4, 5, 9, 7, 8, 2, 6, 11}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
 
        // --- B : back face, clockwise ---
        CubieCube({0, 1, 3, 7, 4, 5, 2, 6}, {0, 0, 1, 2, 0, 0, 2, 1},
                  {0, 1, 2, 11, 4, 5, 6, 10, 8, 9, 3, 7}, {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1})
    };

    return moves;
}
