#include <memory>
#include <stdexcept>
#include <cstdint>
#include "SFSCodecError.h"

namespace Sfs2X {
namespace Exceptions {

SFSCodecError::SFSCodecError(std::shared_ptr<string> message)
    : std::runtime_error(message ? *message : ""), message(message)
{
}

}
}
