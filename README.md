# CleverFox

Single-header C++ library for serialization and deserialization of [SmartFoxServer 2X](https://www.smartfoxserver.com/) binary packets.

Ported from the official SFS2X C++ API v1.7.5 with 64-bit fixes, boost dependency removed, and vendored zlib for compression.

## Including

Add `cleverfox.h` to your project and in **exactly one** `.cpp` file:

```cpp
#define CLEVERFOX_IMPLEMENTATION
#include "cleverfox.h"
```

All other files just include the header:

```cpp
#include "cleverfox.h"
```

Link against zlib (`-lz`), or compile the vendored zlib sources ( `src/ZLib/`).

## Usage

```cpp
#define CLEVERFOX_IMPLEMENTATION
#include "cleverfox.h"

using namespace Sfs2X::Entities::Data;
using namespace Sfs2X::Core;
using namespace Sfs2X::Util;

// Build a packet
auto params = SFSObject::NewInstance();
params->PutUtfString("cmd", std::string("login"));
params->PutInt("zone", (long int)1);

auto msg = SFSObject::NewInstance();
msg->PutByte("c", (unsigned char)0);       // controller id
msg->PutShort("a", (short int)1);          // action id
msg->PutSFSObject("p", params);            // params

// Serialize to binary
auto binary = msg->ToBinary();

// Compress (optional)
binary->Compress();

// Frame into a wire packet
PacketHeader hdr(false, true, false, false);  // encrypted, compressed, blueboxed, bigsized
ByteArray wire;
wire.WriteByte(hdr.Encode());
wire.WriteUShort((unsigned short)binary->Length());
wire.WriteBytes(binary->Bytes());

// Parse wire packet
wire.Position(0);
unsigned char headerByte;
wire.ReadByte(headerByte);
auto parsedHdr = PacketHeader::FromBinary(headerByte);

unsigned short payloadSize;
wire.ReadUShort(payloadSize);

std::vector<unsigned char> payload;
wire.ReadBytes(payloadSize, payload);
auto payloadBA = std::make_shared<ByteArray>(
    std::make_shared<std::vector<unsigned char>>(payload));

if (parsedHdr->Compressed())
    payloadBA->Uncompress();

// Deserialize
auto restored = SFSObject::NewFromBinaryData(payloadBA);
auto restoredParams = restored->GetSFSObject("p");
```

## Building from Source

### Build the static library

```bash
gcc -c -O2 -I src/ZLib src/ZLib/*.c

g++ -std=c++17 -c -O2 -I src src/Util/ByteArray.cpp \
    src/Entities/Data/SFSDataWrapper.cpp \
    src/Entities/Data/SFSObject.cpp \
    src/Entities/Data/SFSArray.cpp \
    src/Protocol/Serialization/DefaultObjectDumpFormatter.cpp \
    src/Protocol/Serialization/DefaultSFSDataSerializer.cpp \
    src/Core/PacketHeader.cpp \
    src/Exceptions/SFSCodecError.cpp \
    src/Exceptions/SFSError.cpp
```

### Regenerate the single header

```bash
python3 tools/build.py
```
