#include "GraphicsCompatibility.hpp"

#include <array>
#include <cassert>

using namespace desktop::compat;

int main() {
    constexpr std::array Pattern{
        Instruction{0xa9be4ff4, UINT32_MAX},
        Instruction{0x94000000, 0xfc000000},
        Instruction{0xd65f03c0, UINT32_MAX},
    };
    const Signature signature{1, 0, Pattern};
    constexpr std::array one{0xd503201fu, 0xa9be4ff4u, 0x94000002u, 0xd65f03c0u, 0xd65f03c0u};
    constexpr std::array two{
        0xa9be4ff4u, 0x94000001u, 0xd65f03c0u, 0xa9be4ff4u, 0x94000002u, 0xd65f03c0u,
    };
    constexpr std::array changed{0xa9be4ff4u, 0x14000002u, 0xd65f03c0u};
    assert(FindUnique({0x2000, one}, signature) == 0x2008);
    assert(FindUnique({0x8000, one}, signature) == 0x8008);
    assert(!FindUnique({0x2000, two}, signature));
    assert(!FindUnique({0x2000, changed}, signature));
    assert(!FindUnique({0x2000, one}, {1, 1, Pattern}));
    assert(!MatchesAt({0x2000, one}, signature, 0x2009));
    assert(!MatchesAt({0x2000, one}, signature, 0x2014));
    assert(BranchTarget({0x2000, one}, 0x2008) == 0x2010);
    constexpr std::array backwards{0xd503201fu, 0x97ffffffu, 0x94001000u};
    assert(BranchTarget({0x3000, backwards}, 0x3004) == 0x3000);
    assert(!BranchTarget({0x3000, backwards}, 0x3008));
    assert(!BranchTarget({0x3000, backwards}, 0x3000));

    constexpr std::array references{0xb0000008u, 0x91012108u, 0xf9404900u, 0x91012109u};
    assert(PageReference({0x5000, references}, 0x5000, 0x5004) == 0x6048);
    assert(PageReference({0x5000, references}, 0x5000, 0x5008) == 0x6090);
    assert(!PageReference({0x5000, references}, 0x5000, 0x5010));

    // The dropdown prologue has one or two metadata index instructions.
    constexpr std::array dropdown{
        0xd105c3ffu, 0x6d0f2bebu, 0x6d1023e9u, 0xa9116ffcu,
        0xa91267fau, 0xa9135ff8u, 0xa91457f6u, 0xa9154ff4u,
        0xa9167bfdu, 0x910583fdu, 0xaa0003f3u, 0xb003a908u,
        0x913c8108u, 0x528e41a9u, 0x72a00029u, 0x38696908u, 0x36006c88u, 0xa937ffbfu,
    };
    constexpr uint32_t entry = 0x8000;
    assert(starrail::FindDropdownEntry({entry, dropdown}, entry + 0x44) == entry);
    auto shortIndex = dropdown;
    shortIndex[14] = dropdown[15];
    shortIndex[15] = dropdown[16];
    shortIndex[16] = dropdown[17];
    assert(starrail::FindDropdownEntry({entry, shortIndex}, entry + 0x40) == entry);
    auto wrongRegister = dropdown;
    wrongRegister[14] ^= 1;
    assert(!starrail::FindDropdownEntry({entry, wrongRegister}, entry + 0x44));
}
