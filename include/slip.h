/**
 * @file slip.h
 * @author Szymon Hrehorowicz
 * @brief
 * @version 0.1
 * @date 2026-05-24
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include <vector>

namespace Slip {

std::vector<uint8_t> slip_encode(const std::vector<uint8_t> &input);

std::vector<uint8_t> slip_decode(const std::vector<uint8_t> &frame);

std::vector<std::vector<uint8_t>>
slip_decode_stream(const std::vector<uint8_t> &stream);

} // namespace Slip