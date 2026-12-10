/**
 * @file buffer.h
 * @brief A raylib vertex buffer that CUDA reads or writes.
 *
 * @details Build it from a buffer raylib created, such as Mesh::vboId[i] or
 * the id rlLoadVertexBuffer returns. Once mapped, \ref getDevicePointer
 * gives the device address of its content.
 */
#pragma once

#include "graphics_resource.h"
#include <cstddef>

namespace interopRaylibCUDA
{

class INTEROP_RAYLIB_CUDA_API Buffer : public GraphicsResource
{
    public:
    /**
     * @param glId       OpenGL name of the buffer.
     * @param sizeBytes  Size of the buffer, checked when mapped.
     * @param access     How CUDA uses it.
     */
    Buffer(unsigned int glId, std::size_t sizeBytes,
           Access access = Access::ReadWrite);
    ~Buffer() override;

    /** Device address of the buffer as @p T, valid while mapped. */
    template <typename T> [[nodiscard]] T *getDevicePointer() const
    {
        return static_cast<T *>(d_data);
    }

    [[nodiscard]] std::size_t getSizeBytes() const
    {
        return _sizeBytes;
    }

    protected:
    int registerResource(cudaGraphicsResource_t *resource) override;
    int onMapped() override;
    int onUnmapping() override;

    private:
    std::size_t _sizeBytes;
    void *d_data{nullptr};
};

} // namespace interopRaylibCUDA
