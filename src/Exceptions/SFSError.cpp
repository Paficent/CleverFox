#include <memory>
#include <stdexcept>
#include <cstdint>
#include "SFSError.h"

namespace Sfs2X {
namespace Exceptions {

SFSError::SFSError(std::shared_ptr<string> message)
    : std::runtime_error(message ? *message : ""), message(message)
{
}

}
}
