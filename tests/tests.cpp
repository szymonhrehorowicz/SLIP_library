#include "etl/vector.h"
#include "slip.h"
#include <cstdint>
#include <cstdlib>
#include <gtest/gtest.h>

// ------------------------------------------------------------
// 1. Basic encoding
// ------------------------------------------------------------

TEST(SLIPEncoding, EncodesSimplePayload) {
  etl::vector<uint8_t, Slip::max_frame_size> input = {0x01, 0x02, 0x03};
  auto encoded = Slip::slip_encode(input);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0xC0, 0x01, 0x02, 0x03,
                                                         0xC0};
  EXPECT_EQ(encoded, expected);
}

// ------------------------------------------------------------
// 2. Encoding special bytes
// ------------------------------------------------------------

TEST(SLIPEncoding, EncodesENDByte) {
  etl::vector<uint8_t, Slip::max_frame_size> input = {0xC0};
  auto encoded = Slip::slip_encode(input);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0xC0, 0xDB, 0xDC,
                                                         0xC0};
  EXPECT_EQ(encoded, expected);
}

TEST(SLIPEncoding, EncodesESCByte) {
  etl::vector<uint8_t, Slip::max_frame_size> input = {0xDB};
  auto encoded = Slip::slip_encode(input);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0xC0, 0xDB, 0xDD,
                                                         0xC0};
  EXPECT_EQ(encoded, expected);
}

// ------------------------------------------------------------
// 3. Basic decoding
// ------------------------------------------------------------

TEST(SLIP_Decoding, DecodesSimpleFrame) {
  etl::vector<uint8_t, Slip::max_frame_size> frame = {0xC0, 0x10, 0x20, 0x30,
                                                      0xC0};
  auto decoded = Slip::slip_decode(frame);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0x10, 0x20, 0x30};
  EXPECT_EQ(decoded, expected);
}

// ------------------------------------------------------------
// 4. Decoding escaped bytes
// ------------------------------------------------------------

TEST(SLIP_Decoding, DecodesEscapedEND) {
  etl::vector<uint8_t, Slip::max_frame_size> frame = {0xC0, 0xDB, 0xDC, 0xC0};
  auto decoded = Slip::slip_decode(frame);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0xC0};
  EXPECT_EQ(decoded, expected);
}

TEST(SLIP_Decoding, DecodesEscapedESC) {
  etl::vector<uint8_t, Slip::max_frame_size> frame = {0xC0, 0xDB, 0xDD, 0xC0};
  auto decoded = Slip::slip_decode(frame);

  etl::vector<uint8_t, Slip::max_frame_size> expected = {0xDB};
  EXPECT_EQ(decoded, expected);
}

// ------------------------------------------------------------
// 5. Round-trip fuzz tests
// ------------------------------------------------------------

TEST(SLIP_RoundTrip, RandomPayloads) {
  for (int i = 0; i < Slip::max_frame_size; i++) {
    etl::vector<uint8_t, Slip::max_frame_size> input;
    int len = rand() % (Slip::max_frame_size / 2);

    input.reserve(len);
    for (int j = 0; j < len; j++)
      input.push_back(rand() % 256);

    auto encoded = Slip::slip_encode(input);
    auto decoded = Slip::slip_decode(encoded);

    EXPECT_EQ(decoded, input);
  }
}

// ------------------------------------------------------------
// 6. Multiple frames in a stream
// ------------------------------------------------------------

TEST(SLIP_Stream, DecodesMultipleFrames) {
  etl::vector<uint8_t, Slip::max_frame_size> stream = {0xC0, 0x01, 0x02, 0xC0,
                                                       0xC0, 0xAA, 0xBB, 0xC0};

  auto frames = Slip::slip_decode_stream(stream);

  ASSERT_EQ(frames.size(), 2);
  EXPECT_EQ(frames[0],
            (etl::vector<uint8_t, Slip::max_frame_size>{0x01, 0x02}));
  EXPECT_EQ(frames[1],
            (etl::vector<uint8_t, Slip::max_frame_size>{0xAA, 0xBB}));
}

// ------------------------------------------------------------
// 7. Malformed frame handling
// ------------------------------------------------------------

TEST(SLIP_Decoding, HandlesIncompleteEscape) {
  etl::vector<uint8_t, Slip::max_frame_size> frame = {0xC0, 0xDB, 0xC0};

  auto decoded = Slip::slip_decode(frame);

  // Depending on your design:
  // - empty vector
  // - error flag
  // - exception
  EXPECT_TRUE(decoded.empty());
}

// ------------------------------------------------------------
// 8. Stress test: long payload
// ------------------------------------------------------------

TEST(SLIP_RoundTrip, LongPayload) {
  etl::vector<uint8_t, Slip::max_frame_size> input(Slip::max_frame_size);
  for (size_t i = 0; i < input.size(); i++)
    input[i] = i % 256;

  auto encoded = Slip::slip_encode(input);
  auto decoded = Slip::slip_decode(encoded);

  EXPECT_EQ(decoded, input);
}
