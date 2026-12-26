#include "DesktopCompatibility.hpp"
#include "GraphicsCompatibility.hpp"

#include <array>
#include <cassert>

using namespace desktop::compat;

// Generate a synthetic text section. Relative offsets change with the base,
// while all platform predicates must still call the same function.
namespace {
using namespace starrail::compatibility;
using Words = std::array<uint32_t, 200>;
constexpr uint32_t Call(size_t index) { return 0x94000000u | (180u - index); }

void Insert(Words &code, size_t start, Signature pattern) {
    assert(start + pattern.words.size() <= code.size());
    for (size_t i = 0; i < pattern.words.size(); ++i) {
        const auto value = pattern.words[i].value;
        code[start + i] = value == 0x94000000u ? Call(start + i) : value;
    }
}

void TestCursor(bool reversed) {
    Words code{};
    constexpr std::array sites{CursorShow48, CursorHide48, CursorControl48, CursorRefresh48, CursorReset48};
    for (size_t i = 0; i < sites.size(); ++i) Insert(code, 32 * i, sites[i]);
    // The two regions store the same flags in opposite order.
    for (const auto index : {6, 9, 32 + 11, 32 + 14, 96 + 2}) code[index] |= reversed << 10;
    for (const auto index : {12, 32 + 17, 64 + 6, 64 + 11, 128 + 4}) code[index] |= !reversed << 10;
    const Text text{0x9000, code};
    assert(starrail::ResolveCursor(text, {}));
    code[128 + 4] ^= 0x400;
    assert(!starrail::ResolveCursor(text, {}));
    code[128 + 4] ^= 0x400;
    code[64 + 9] += 1;
    assert(!starrail::ResolveCursor(text, {}));
    code[64 + 9] -= 1;
    code[32] += 1;
    assert(!starrail::ResolveCursor(text, {}));
}

void TestLayout() {
    Words code{};
    Insert(code, 0, LayoutA48);
    Insert(code, 32, LayoutB48);
    Insert(code, 64, LayoutC48);
    Insert(code, 96, SuppressNavigation48);
    code[94] = Call(94);
    starrail::InputChanges original{};
    original[3].original = 0x3900c01f;
    original[4].original = 0x3900c41f;
    const Text text{0x5000, code};
    auto result = starrail::ResolveLayout(text, original);
    assert(result && result->at(4).address == 0x5000 + 99 * 4);
    code[32 + 2] ^= 0x400;
    assert(!starrail::ResolveLayout(text, original));
    code[32 + 2] ^= 0x400;
    code[94] += 1;
    assert(!starrail::ResolveLayout(text, original));
    code[94] -= 1;
    Insert(code, 128, LayoutA48);
    assert(!starrail::ResolveLayout(text, original));
}

void TestNewEntries() {
    for (const auto entry : {TextPopulate48, OpenDropdown48, RefreshDropdown48,
                             BuildDesktopPostProcessing48, RoundDesktopScene48}) {
        Words code{};
        const Text text{0x4000, code};
        Insert(code, 16, entry);
        assert(FindUnique(text, entry) == 0x4040 + 4 * entry.output);
        code[16 + entry.anchor] ^= 1;
        assert(!FindUnique(text, entry));
        code[16 + entry.anchor] ^= 1;
        Insert(code, 112, entry);
        assert(!FindUnique(text, entry));
    }
}
} // namespace

int main() {
    TestLayout();
    TestCursor(false);
    TestCursor(true);
    TestNewEntries();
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
