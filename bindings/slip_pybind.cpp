#include "helpers.h"
#include "slip.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

PYBIND11_MODULE(slip, m) {
  m.doc() = "SLIP encoder/decoder bindings";

  m.def("encode", [](const std::vector<uint8_t> &input) {
    auto etl_in = Slip::to_etl<Slip::max_frame_size>(input);
    auto etl_out = Slip::slip_encode(etl_in);
    return Slip::to_std(etl_out);
  });

  m.def("decode", [](const std::vector<uint8_t> &frame) {
    auto etl_in = Slip::to_etl<Slip::max_frame_size>(frame);
    auto etl_out = Slip::slip_decode(etl_in);
    return Slip::to_std(etl_out);
  });

  m.def("decode_stream", [](const std::vector<uint8_t> &stream) {
    auto etl_in = Slip::to_etl<Slip::max_frame_size>(stream);
    auto etl_frames = Slip::slip_decode_stream(etl_in);

    std::vector<std::vector<uint8_t>> out;
    for (auto &f : etl_frames)
      out.push_back(Slip::to_std(f));

    return out;
  });

  m.attr("max_frame_size") = Slip::max_frame_size;
}
