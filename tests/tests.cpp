#include "slip.h"
#include <cstdlib>
#include <gtest/gtest.h>
#include <vector>

// ------------------------------------------------------------
// 1. Basic encoding
// ------------------------------------------------------------

TEST(SLIPEncoding, EncodesSimplePayload) {
  std::vector<uint8_t> input = {0x01, 0x02, 0x03};
  auto encoded = Slip::slip_encode(input);

  std::vector<uint8_t> expected = {0xC0, 0x01, 0x02, 0x03, 0xC0};
  EXPECT_EQ(encoded, expected);
}

// ------------------------------------------------------------
// 2. Encoding special bytes
// ------------------------------------------------------------

TEST(SLIPEncoding, EncodesENDByte) {
  std::vector<uint8_t> input = {0xC0};
  auto encoded = Slip::slip_encode(input);

  std::vector<uint8_t> expected = {0xC0, 0xDB, 0xDC, 0xC0};
  EXPECT_EQ(encoded, expected);
}

TEST(SLIPEncoding, EncodesESCByte) {
  std::vector<uint8_t> input = {0xDB};
  auto encoded = Slip::slip_encode(input);

  std::vector<uint8_t> expected = {0xC0, 0xDB, 0xDD, 0xC0};
  EXPECT_EQ(encoded, expected);
}

// ------------------------------------------------------------
// 3. Basic decoding
// ------------------------------------------------------------

TEST(SLIP_Decoding, DecodesSimpleFrame) {
  std::vector<uint8_t> frame = {0xC0, 0x10, 0x20, 0x30, 0xC0};
  auto decoded = Slip::slip_decode(frame);

  std::vector<uint8_t> expected = {0x10, 0x20, 0x30};
  EXPECT_EQ(decoded, expected);
}

// ------------------------------------------------------------
// 4. Decoding escaped bytes
// ------------------------------------------------------------

TEST(SLIP_Decoding, DecodesEscapedEND) {
  std::vector<uint8_t> frame = {0xC0, 0xDB, 0xDC, 0xC0};
  auto decoded = Slip::slip_decode(frame);

  std::vector<uint8_t> expected = {0xC0};
  EXPECT_EQ(decoded, expected);
}

TEST(SLIP_Decoding, DecodesEscapedESC) {
  std::vector<uint8_t> frame = {0xC0, 0xDB, 0xDD, 0xC0};
  auto decoded = Slip::slip_decode(frame);

  std::vector<uint8_t> expected = {0xDB};
  EXPECT_EQ(decoded, expected);
}

// ------------------------------------------------------------
// 5. Round-trip fuzz tests
// ------------------------------------------------------------

TEST(SLIP_RoundTrip, RandomPayloads) {
  for (int i = 0; i < 1000; i++) {
    std::vector<uint8_t> input;
    int len = rand() % 256;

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
  std::vector<uint8_t> stream = {0xC0, 0x01, 0x02, 0xC0,
                                 0xC0, 0xAA, 0xBB, 0xC0};

  auto frames = Slip::slip_decode_stream(stream);

  ASSERT_EQ(frames.size(), 2);
  EXPECT_EQ(frames[0], (std::vector<uint8_t>{0x01, 0x02}));
  EXPECT_EQ(frames[1], (std::vector<uint8_t>{0xAA, 0xBB}));
}

// ------------------------------------------------------------
// 7. Malformed frame handling
// ------------------------------------------------------------

TEST(SLIP_Decoding, HandlesIncompleteEscape) {
  std::vector<uint8_t> frame = {0xC0, 0xDB, 0xC0};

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
  std::vector<uint8_t> input(4096);
  for (size_t i = 0; i < input.size(); i++)
    input[i] = i % 256;

  auto encoded = Slip::slip_encode(input);
  auto decoded = Slip::slip_decode(encoded);

  EXPECT_EQ(decoded, input);
}
