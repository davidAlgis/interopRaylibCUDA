#include "interop_raylib_cuda/texture.h"

#include "cuda_check.h"
#include "gl_include.h"
#include <cstring>
#include <string>

namespace interopRaylibCUDA
{

Texture::Texture(unsigned int glId, int width, int height, int depth,
                 Access access)
    : GraphicsResource(glId, access), _width(width), _height(height),
      _depth(depth < 1 ? 1 : depth), _arrays(_depth, nullptr),
      _surfaces(_depth, 0)
{
}

Texture::~Texture()
{
    if (unregisterInCUDA() != SUCCESS_INTEROP_CODE)
    {
        logError("~Texture: could not unregister the texture.");
    }
    if (d_surfaces != nullptr)
    {
        INTEROP_CUDA_CHECK(cudaFree(d_surfaces));
    }
}

int Texture::registerResource(cudaGraphicsResource_t *resource)
{
    const GLenum target = _depth > 1 ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D;
    // load/store is what lets a surface object be created on the texture
    const unsigned int flags =
        registerFlags() | cudaGraphicsRegisterFlagsSurfaceLoadStore;
    INTEROP_CUDA_CHECK_RETURN(
        cudaGraphicsGLRegisterImage(resource, _glId, target, flags));
    return SUCCESS_INTEROP_CODE;
}

int Texture::onMapped()
{
    for (int layer = 0; layer < _depth; layer++)
    {
        INTEROP_CUDA_CHECK_RETURN(cudaGraphicsSubResourceGetMappedArray(
            &_arrays[layer], _resource, static_cast<unsigned int>(layer), 0));

        cudaResourceDesc description;
        std::memset(&description, 0, sizeof(description));
        description.resType = cudaResourceTypeArray;
        description.res.array.array = _arrays[layer];
        INTEROP_CUDA_CHECK_RETURN(
            cudaCreateSurfaceObject(&_surfaces[layer], &description));
    }
    if (d_surfaces == nullptr)
    {
        INTEROP_CUDA_CHECK_RETURN(
            cudaMalloc(&d_surfaces, _depth * sizeof(cudaSurfaceObject_t)));
    }
    INTEROP_CUDA_CHECK_RETURN(cudaMemcpy(d_surfaces, _surfaces.data(),
                                         _depth * sizeof(cudaSurfaceObject_t),
                                         cudaMemcpyHostToDevice));
    return SUCCESS_INTEROP_CODE;
}

int Texture::onUnmapping()
{
    for (int layer = 0; layer < _depth; layer++)
    {
        if (_surfaces[layer] != 0)
        {
            INTEROP_CUDA_CHECK_RETURN(
                cudaDestroySurfaceObject(_surfaces[layer]));
        }
        _surfaces[layer] = 0;
        _arrays[layer] = nullptr;
    }
    return SUCCESS_INTEROP_CODE;
}

int Texture::copyFromDevice(const void *source, std::size_t rowBytes,
                            std::size_t sourcePitch, int layer,
                            cudaStream_t stream) const
{
    if (!_mapped || layer < 0 || layer >= _depth)
    {
        logError(("copyFromDevice: the texture is not mapped or layer " +
                  std::to_string(layer) + " is out of range.")
                     .c_str());
        return -1;
    }
    INTEROP_CUDA_CHECK_RETURN(cudaMemcpy2DToArrayAsync(
        _arrays[layer], 0, 0, source, sourcePitch, rowBytes,
        static_cast<std::size_t>(_height), cudaMemcpyDeviceToDevice, stream));
    return SUCCESS_INTEROP_CODE;
}

cudaSurfaceObject_t Texture::getSurfaceObject(int layer) const
{
    if (!_mapped || layer < 0 || layer >= _depth)
    {
        logError("getSurfaceObject: the texture is not mapped or the layer "
                 "is out of range.");
        return 0;
    }
    return _surfaces[layer];
}

cudaArray_t Texture::getArray(int layer) const
{
    if (!_mapped || layer < 0 || layer >= _depth)
    {
        logError("getArray: the texture is not mapped or the layer is out "
                 "of range.");
        return nullptr;
    }
    return _arrays[layer];
}

} // namespace interopRaylibCUDA
