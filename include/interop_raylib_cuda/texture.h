/**
 * @file texture.h
 * @brief A raylib texture (or texture array) that CUDA reads or writes.
 *
 * @details Build it from a raylib Texture2D with `Texture(tex.id, tex.width,
 * tex.height)`. Once mapped, write it from a kernel through
 * \ref getSurfaceObject (surf2Dwrite) or copy a device buffer into it with
 * \ref copyFromDevice. raylib does not refresh the mipmaps: call
 * GenTextureMipmaps after unmapping if the texture has some.
 */
#pragma once

#include "graphics_resource.h"
#include <cstddef>
#include <vector>

namespace interopRaylibCUDA
{

class INTEROP_RAYLIB_CUDA_API Texture : public GraphicsResource
{
    public:
    /**
     * @param glId    OpenGL name of the texture (raylib's Texture2D::id).
     * @param width   Width in texels.
     * @param height  Height in texels.
     * @param depth   1 for a GL_TEXTURE_2D, the layer count of a
     *                GL_TEXTURE_2D_ARRAY otherwise.
     * @param access  How CUDA uses it.
     */
    Texture(unsigned int glId, int width, int height, int depth = 1,
            Access access = Access::WriteDiscard);
    ~Texture() override;

    /**
     * @brief Copy @p height rows of @p rowBytes bytes from the device buffer
     * @p source, @p sourcePitch bytes apart, into level 0 of @p layer.
     * Must be mapped. Asynchronous on @p stream.
     */
    int copyFromDevice(const void *source, std::size_t rowBytes,
                       std::size_t sourcePitch, int layer = 0,
                       cudaStream_t stream = 0) const;

    /**
     * @brief Surface object of @p layer, valid while mapped. Passed by value
     * to a kernel.
     */
    [[nodiscard]] cudaSurfaceObject_t getSurfaceObject(int layer = 0) const;

    /** Device array of the depth surface objects, valid while mapped. */
    [[nodiscard]] const cudaSurfaceObject_t *getSurfaceObjectArray() const
    {
        return d_surfaces;
    }

    /** CUDA array of @p layer, valid while mapped. */
    [[nodiscard]] cudaArray_t getArray(int layer = 0) const;

    /** Block of 8x8 threads, one per texel. */
    [[nodiscard]] dim3 getDimBlock() const
    {
        return {8, 8, 1};
    }

    /** Grid covering the texture with \ref getDimBlock. */
    [[nodiscard]] dim3 getDimGrid() const
    {
        return {static_cast<unsigned int>((_width + 7) / 8),
                static_cast<unsigned int>((_height + 7) / 8), 1};
    }

    [[nodiscard]] int getWidth() const
    {
        return _width;
    }
    [[nodiscard]] int getHeight() const
    {
        return _height;
    }
    [[nodiscard]] int getDepth() const
    {
        return _depth;
    }

    protected:
    int registerResource(cudaGraphicsResource_t *resource) override;
    int onMapped() override;
    int onUnmapping() override;

    private:
    int _width;
    int _height;
    int _depth;
    std::vector<cudaArray_t> _arrays;
    std::vector<cudaSurfaceObject_t> _surfaces;
    cudaSurfaceObject_t *d_surfaces{nullptr};
};

} // namespace interopRaylibCUDA
