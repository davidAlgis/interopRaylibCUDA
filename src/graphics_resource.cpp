#include "interop_raylib_cuda/graphics_resource.h"

#include "cuda_check.h"
#include <vector>

namespace interopRaylibCUDA
{

GraphicsResource::GraphicsResource(unsigned int glId, Access access)
    : _glId(glId), _access(access)
{
}

// the derived destructors unregister: onUnmapping is pure here
GraphicsResource::~GraphicsResource() = default;

unsigned int GraphicsResource::registerFlags() const
{
    switch (_access)
    {
    case Access::ReadOnly:
        return cudaGraphicsRegisterFlagsReadOnly;
    case Access::WriteDiscard:
        return cudaGraphicsRegisterFlagsWriteDiscard;
    default:
        return cudaGraphicsRegisterFlagsNone;
    }
}

int GraphicsResource::registerInCUDA()
{
    if (isRegistered())
    {
        return SUCCESS_INTEROP_CODE;
    }
    if (_glId == 0)
    {
        logError("registerInCUDA: the OpenGL id is 0, the object was not "
                 "created (is the window open?).");
        return -1;
    }
    return registerResource(&_resource);
}

int GraphicsResource::unregisterInCUDA()
{
    if (!isRegistered())
    {
        return SUCCESS_INTEROP_CODE;
    }
    if (_mapped)
    {
        INTEROP_CHECK_RETURN(unmap());
    }
    INTEROP_CUDA_CHECK_RETURN(cudaGraphicsUnregisterResource(_resource));
    _resource = nullptr;
    return SUCCESS_INTEROP_CODE;
}

int GraphicsResource::map(cudaStream_t stream)
{
    GraphicsResource *self = this;
    return mapResources(&self, 1, stream);
}

int GraphicsResource::unmap(cudaStream_t stream)
{
    GraphicsResource *self = this;
    return unmapResources(&self, 1, stream);
}

int mapResources(GraphicsResource *const *resources, int count,
                 cudaStream_t stream)
{
    std::vector<cudaGraphicsResource_t> handles;
    handles.reserve(count);
    for (int k = 0; k < count; k++)
    {
        if (!resources[k]->isRegistered() || resources[k]->isMapped())
        {
            logError("mapResources: a resource is not registered or is "
                     "already mapped.");
            return -1;
        }
        handles.push_back(resources[k]->_resource);
    }
    INTEROP_CUDA_CHECK_RETURN(
        cudaGraphicsMapResources(count, handles.data(), stream));
    for (int k = 0; k < count; k++)
    {
        resources[k]->_mapped = true;
    }
    for (int k = 0; k < count; k++)
    {
        if (resources[k]->onMapped() != SUCCESS_INTEROP_CODE)
        {
            // left mapped, OpenGL could not use them again
            unmapResources(resources, count, stream);
            return -1;
        }
    }
    return SUCCESS_INTEROP_CODE;
}

int unmapResources(GraphicsResource *const *resources, int count,
                   cudaStream_t stream)
{
    std::vector<cudaGraphicsResource_t> handles;
    handles.reserve(count);
    int ret = SUCCESS_INTEROP_CODE;
    for (int k = 0; k < count; k++)
    {
        if (!resources[k]->isMapped())
        {
            continue;
        }
        if (resources[k]->onUnmapping() != SUCCESS_INTEROP_CODE)
        {
            ret = -1;
        }
        handles.push_back(resources[k]->_resource);
        resources[k]->_mapped = false;
    }
    if (!handles.empty())
    {
        INTEROP_CUDA_CHECK_RETURN(cudaGraphicsUnmapResources(
            static_cast<int>(handles.size()), handles.data(), stream));
    }
    return ret;
}

} // namespace interopRaylibCUDA
