#include "interop_raylib_cuda/buffer.h"

#include "cuda_check.h"
#include "gl_include.h"
#include <string>

namespace interopRaylibCUDA
{

Buffer::Buffer(unsigned int glId, std::size_t sizeBytes, Access access)
    : GraphicsResource(glId, access), _sizeBytes(sizeBytes)
{
}

Buffer::~Buffer()
{
    if (unregisterInCUDA() != SUCCESS_INTEROP_CODE)
    {
        logError("~Buffer: could not unregister the buffer.");
    }
}

int Buffer::registerResource(cudaGraphicsResource_t *resource)
{
    INTEROP_CUDA_CHECK_RETURN(
        cudaGraphicsGLRegisterBuffer(resource, _glId, registerFlags()));
    return SUCCESS_INTEROP_CODE;
}

int Buffer::onMapped()
{
    std::size_t mappedBytes = 0;
    INTEROP_CUDA_CHECK_RETURN(
        cudaGraphicsResourceGetMappedPointer(&d_data, &mappedBytes, _resource));
    if (mappedBytes < _sizeBytes)
    {
        logError(("Buffer: OpenGL holds " + std::to_string(mappedBytes) +
                  " bytes, less than the " + std::to_string(_sizeBytes) +
                  " expected.")
                     .c_str());
        d_data = nullptr;
        return -1;
    }
    return SUCCESS_INTEROP_CODE;
}

int Buffer::onUnmapping()
{
    d_data = nullptr;
    return SUCCESS_INTEROP_CODE;
}

} // namespace interopRaylibCUDA
