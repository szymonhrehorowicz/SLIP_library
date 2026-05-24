#include "slip.h"
#include <algorithm>
#include <cassert>
#include <cstdint>

namespace Slip {

namespace {

enum Special_Bytes { END = 0xC0, ESC = 0xDB, ESC_END = 0xDC, ESC_ESC = 0xDD };

etl::vector<uint8_t, max_frame_size> const escaped_end{Special_Bytes::ESC,
                                                       Special_Bytes::ESC_END};

etl::vector<uint8_t, max_frame_size> const escaped_esc{Special_Bytes::ESC,
                                                       Special_Bytes::ESC_ESC};

} // namespace

etl::vector<uint8_t, max_frame_size>
slip_encode(const etl::vector<uint8_t, max_frame_size> &input) {
  etl::vector<uint8_t, max_frame_size> out{};

  out.push_back(Special_Bytes::END);

  for (uint8_t b : input) {
    switch (b) {
    case Special_Bytes::END:
      out.push_back(Special_Bytes::ESC);
      out.push_back(Special_Bytes::ESC_END);
      break;

    case Special_Bytes::ESC:
      out.push_back(Special_Bytes::ESC);
      out.push_back(Special_Bytes::ESC_ESC);
      break;

    default:
      out.push_back(b);
      break;
    }
  }

  out.push_back(Special_Bytes::END);

  return out;
};

etl::vector<uint8_t, max_frame_size>
slip_decode(const etl::vector<uint8_t, max_frame_size> &frame) {
  etl::vector<uint8_t, max_frame_size> out;

  if (frame.size() < 2)
    return {};

  if (frame.front() != Special_Bytes::END || frame.back() != Special_Bytes::END)
    return {};

  bool escape = false;

  // decode bytes between END markers
  for (size_t i = 1; i + 1 < frame.size(); i++) {
    uint8_t b = frame[i];

    if (escape) {
      if (b == Special_Bytes::ESC_END) {
        out.push_back(Special_Bytes::END);
      } else if (b == Special_Bytes::ESC_ESC) {
        out.push_back(Special_Bytes::ESC);
      } else {
        // Malformed message
        return {};
      }
      escape = false;
      continue;
    }

    if (b == Special_Bytes::ESC) {
      escape = true;
      continue;
    }

    out.push_back(b);
  }

  // Malformed message
  if (escape)
    return {};

  return out;
};

etl::vector<etl::vector<uint8_t, max_frame_size>, max_number_of_frames>
slip_decode_stream(const etl::vector<uint8_t, max_frame_size> &stream) {

  etl::vector<etl::vector<uint8_t, max_frame_size>, max_number_of_frames>
      frames;
  etl::vector<uint8_t, max_frame_size> current;

  bool in_frame = false;
  bool escape = false;

  for (uint8_t b : stream) {

    if (b == Special_Bytes::END) {
      if (in_frame) {
        if (!current.empty() && !frames.full()) {
          frames.push_back(current);
        }
        current.clear();
      }
      in_frame = true;
      escape = false;
      continue;
    }

    if (!in_frame)
      continue;

    if (escape) {
      if (b == Special_Bytes::ESC_END) {
        if (!current.full())
          current.push_back(Special_Bytes::END);
      } else if (b == Special_Bytes::ESC_ESC) {
        if (!current.full())
          current.push_back(Special_Bytes::ESC);
      } else {
        current.clear();
        in_frame = false;
      }
      escape = false;
      continue;
    }

    if (b == Special_Bytes::ESC) {
      escape = true;
      continue;
    }

    if (!current.full()) {
      current.push_back(b);
    } else {
      current.clear();
      in_frame = false;
    }
  }

  return frames;
}

}; // namespace Slip