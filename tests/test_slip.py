from sliplib import encode as py_encode
from sliplib.legacy import decode as py_decode_legacy
import random
import pytest
import sys
import os

# Add build directory to Python path
build_dir = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "build"))
sys.path.insert(0, build_dir)

import slip

# ------------------------------------------------------------
# Helpers to normalize Python sliplib <-> C++ SLIP
# ------------------------------------------------------------


def py_frame(payload):
    """Python SLIP frame with END delimiters added."""
    return [0xC0] + list(py_encode(bytes(payload))) + [0xC0]


def py_decode_frame(frame):
    """Decode a full SLIP frame using sliplib legacy decoder (accepts framed packets)."""
    return list(py_decode_legacy(bytes(frame)))


# ------------------------------------------------------------
# 1. Basic encode compatibility
# ------------------------------------------------------------


def test_encode_simple():
    payload = [1, 2, 3]
    assert slip.encode(payload) == py_frame(payload)


def test_encode_special_END():
    payload = [0xC0]
    assert slip.encode(payload) == py_frame(payload)


def test_encode_special_ESC():
    payload = [0xDB]
    assert slip.encode(payload) == py_frame(payload)


# ------------------------------------------------------------
# 2. Basic decode compatibility
# ------------------------------------------------------------


def test_decode_simple():
    frame = py_frame([0x10, 0x20, 0x30])
    assert slip.decode(frame) == [0x10, 0x20, 0x30]


def test_decode_escaped_END():
    frame = py_frame([0xC0])
    assert slip.decode(frame) == [0xC0]


def test_decode_escaped_ESC():
    frame = py_frame([0xDB])
    assert slip.decode(frame) == [0xDB]


# ------------------------------------------------------------
# 3. Round‑trip fuzz tests (C++ ↔ Python)
# ------------------------------------------------------------


def test_roundtrip_fuzz():
    for _ in range(200):
        length = random.randint(0, slip.max_frame_size // 2)
        payload = [random.randint(0, 255) for _ in range(length)]

        cpp_encoded = slip.encode(payload)
        py_encoded = py_frame(payload)

        assert cpp_encoded == py_encoded

        cpp_decoded = slip.decode(cpp_encoded)
        assert cpp_decoded == payload


# ------------------------------------------------------------
# 4. Multi‑frame stream decode
# ------------------------------------------------------------


def test_decode_stream():
    stream = py_frame([1, 2]) + py_frame([0xAA, 0xBB])
    frames = slip.decode_stream(stream)

    assert frames == [[1, 2], [0xAA, 0xBB]]


# ------------------------------------------------------------
# 5. Malformed frame handling
# ------------------------------------------------------------


def test_decode_incomplete_escape():
    frame = [0xC0, 0xDB, 0xC0]
    assert slip.decode(frame) == []


# ------------------------------------------------------------
# 6. Cross‑language decode_stream test
# ------------------------------------------------------------


def test_decode_stream_cross_language():
    payloads = [
        [1, 2, 3],
        [0xC0],
        [0xDB, 0xC0, 0xDB],
        [],
        [42] * 5,
    ]

    # Build a combined stream using Python’s sliplib
    stream = []
    for p in payloads:
        stream.extend(py_frame(p))

    # Decode using C++
    cpp_frames = slip.decode_stream(stream)

    # Decode using Python (legacy framed decoder)
    py_frames = []
    buf = []
    in_frame = False

    for b in stream:
        if b == 0xC0:
            if in_frame and buf:
                py_frames.append(py_decode_frame([0xC0] + buf + [0xC0]))
            buf = []
            in_frame = True
        else:
            buf.append(b)

    assert cpp_frames == py_frames


print("All SLIP tests passed.")
