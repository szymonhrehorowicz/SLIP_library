#pragma once
#include "etl/vector.h"
#include <cstdint>
#include <vector>


namespace Slip {

template <size_t N>
etl::vector<uint8_t, N> to_etl(const std::vector<uint8_t> &v) {
  etl::vector<uint8_t, N> out;
  for (auto b : v) {
    if (out.full())
      break;
    out.push_back(b);
  }
  return out;
}

template <size_t N>
std::vector<uint8_t> to_std(const etl::vector<uint8_t, N> &v) {
  return std::vector<uint8_t>(v.begin(), v.end());
}

} // namespace Slip
