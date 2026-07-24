#pragma once
#include <cstdint>
#include <string>
namespace search { struct Product { std::uint64_t id{}; std::string name; std::uint64_t frequency{}; bool operator==(const Product&) const = default; }; }
