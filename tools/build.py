import re, os

SRC = "src"

HEADERS = [
    "Util/Common.h",
    "Entities/Data/SFSDataType.h",
    "Util/StringFormatter.h",
    "Util/ByteArray.h",
    "Entities/Data/SFSDataWrapper.h",
    "Protocol/Serialization/SerializableSFSType.h",
    "Entities/Data/ISFSObject.h",
    "Entities/Data/ISFSArray.h",
    "Exceptions/SFSError.h",
    "Exceptions/SFSCodecError.h",
    "Protocol/Serialization/ISFSDataSerializer.h",
    "Protocol/Serialization/DefaultObjectDumpFormatter.h",
    "Protocol/Serialization/DefaultSFSDataSerializer.h",
    "Entities/Data/SFSObject.h",
    "Entities/Data/SFSArray.h",
    "Core/PacketHeader.h",
]

IMPLS = [
    "Exceptions/SFSError.cpp",
    "Exceptions/SFSCodecError.cpp",
    "Entities/Data/SFSDataWrapper.cpp",
    "Util/ByteArray.cpp",
    "Protocol/Serialization/DefaultObjectDumpFormatter.cpp",
    "Protocol/Serialization/DefaultSFSDataSerializer.cpp",
    "Entities/Data/SFSObject.cpp",
    "Entities/Data/SFSArray.cpp",
    "Core/PacketHeader.cpp",
]


def strip_file(path):
    with open(os.path.join(SRC, path), "r") as f:
        lines = f.readlines()
    out = []
    for line in lines:
        s = line.strip()
        if s in ("#include <memory>", "#include <stdexcept>", "#include <cstdint>"):
            continue
        if re.match(r"\s*#\s*include\s*[<\"]", s):
            continue
        if re.match(r"\s*#\s*pragma\s+warning", s):
            continue
        out.append(line)
    return "".join(out)


def strip_include_guards(text):
    lines = text.split("\n")
    guard_name = None
    guard_start = -1
    for i, line in enumerate(lines):
        m = re.match(r"\s*#\s*ifndef\s+(__\w+__)", line)
        if m:
            guard_name = m.group(1)
            guard_start = i
            break
    if guard_name is None:
        return text
    define_line = -1
    for i in range(guard_start + 1, min(guard_start + 3, len(lines))):
        if re.match(r"\s*#\s*define\s+" + re.escape(guard_name), lines[i]):
            define_line = i
            break
    if define_line == -1:
        return text
    endif_line = -1
    for i in range(len(lines) - 1, -1, -1):
        if re.match(r"\s*#\s*endif", lines[i]):
            endif_line = i
            break
    if endif_line == -1:
        return text
    result = [l for i, l in enumerate(lines) if i not in (guard_start, define_line, endif_line)]
    return "\n".join(result)


def process_file(path):
    text = strip_file(path)
    text = strip_include_guards(text)
    while text.startswith("\n"):
        text = text[1:]
    while text.endswith("\n\n"):
        text = text[:-1]
    return text


def main():
    parts = []
    parts.append(
        """\
// ===================================================================
// Single-header library for serialization/deserialization of
// SmartFoxServer 2X binary packets.
//
// Modified from the original SmartFox C++ client source to
// have minimal dependencies
//
// Dependencies: zlib (link with -lz or compile zlib sources alongside)
//
// Usage:
//   In exactly ONE .cpp file, before including this header:
//     #define CLEVERFOX_IMPLEMENTATION
//     #include "cleverfox.h"
//
//   In all other files:
//     #include "cleverfox.h"
// ===================================================================
#ifndef CLEVERFOX_H
#define CLEVERFOX_H

#include <memory>
#include <stdexcept>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <climits>
#include <bitset>
#include <algorithm>
#include <string>
#include <vector>
#include <map>
#include <stdio.h>
#include <zlib.h>

// --- Util/Common.h ---
#if defined(WIN32) && defined(SMARTFOXCLIENTAPI_EXPORTS)
    #define DLLImportExport __declspec(dllexport)
#else
    #define DLLImportExport
#endif

template<typename T>
struct array_deleter {
    void operator()(T const* p) { delete[] p; }
};

// Forward declarations for circular dependency resolution
namespace Sfs2X {
namespace Entities {
namespace Data {
    class ISFSObject;
    class ISFSArray;
}
}
}

"""
    )

    for h in HEADERS:
        if h == "Util/Common.h":
            continue
        content = process_file(h)
        parts.append(f"// --- {h} ---\n")
        parts.append(content)
        parts.append("\n\n")

    parts.append(
        """
#ifdef CLEVERFOX_IMPLEMENTATION
"""
    )

    for impl in IMPLS:
        content = process_file(impl)
        parts.append(f"// --- {impl} ---\n")
        parts.append(content)
        parts.append("\n\n")

    parts.append(
        """
#endif // CLEVERFOX_IMPLEMENTATION
#endif // CLEVERFOX_H
"""
    )

    output = "".join(parts)
    output = re.sub(r"\n{4,}", "\n\n\n", output)

    with open("cleverfox.h", "w") as f:
        f.write(output)

    print(f"Built ({len(output)} bytes, {output.count(chr(10))} lines)")


if __name__ == "__main__":
    main()
