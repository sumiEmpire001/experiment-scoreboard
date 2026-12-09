#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace scoreboard {
struct Variant { std::string name; std::uint64_t visitors=0, conversions=0; };
struct Result { std::string name; std::uint64_t visitors=0, conversions=0; double rate=0, low=0, high=0; };
bool add(Variant& v, std::uint64_t visitors, std::uint64_t conversions);
Result summarize(const Variant& v, double z=1.959963984540054);
}
