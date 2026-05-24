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

#include "etl/vector.h"
#include <cstdint>

namespace Slip {

constexpr uint8_t max_frame_size{34u};
constexpr uint8_t max_number_of_frames{16u};

etl::vector<uint8_t, max_frame_size>
slip_encode(const etl::vector<uint8_t, max_frame_size> &input);

etl::vector<uint8_t, max_frame_size>
slip_decode(const etl::vector<uint8_t, max_frame_size> &frame);

etl::vector<etl::vector<uint8_t, max_frame_size>, max_number_of_frames>
slip_decode_stream(const etl::vector<uint8_t, max_frame_size> &stream);

} // namespace Slip