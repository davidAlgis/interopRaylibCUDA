/**
 * @file graphics_resource.h
 * @brief An OpenGL object registered with CUDA, the base of \ref Texture and
 * \ref Buffer.
 *
 * @details The life cycle is register once, then map / use in CUDA / unmap
 * around each use, then unregister (the destructor does it). While mapped,
 * OpenGL must not use the object. Each map synchronises CUDA with OpenGL, so
 * map the resources of one frame together with \ref mapResources.
 */
#pragma once

#include "export.h"
#include <cuda_runtime.h>

namespace interopRaylibCUDA
{

class GraphicsResource;

/**
 * @brief Map @p count registered resources in one call: a single CUDA/OpenGL
 * synchronisation instead of one per resource.
 * @return SUCCESS_INTEROP_CODE if it works; on failure none is left mapped.
 */
INTEROP_RAYLIB_CUDA_API int mapResources(GraphicsResource *const *resources,
                                         int count, cudaStream_t stream = 0);

/** @brief Unmap @p count resources mapped by \ref mapResources. */
INTEROP_RAYLIB_CUDA_API int unmapResources(GraphicsResource *const *resources,
                                           int count, cudaStream_t stream = 0);

/** How CUDA uses the object, given when it is registered. */
enum class Access
{
    /** CUDA reads and writes. */
    ReadWrite,
    /** CUDA only reads. */
    ReadOnly,
    /** CUDA overwrites everything: OpenGL's content is not kept. */
    WriteDiscard
};

class INTEROP_RAYLIB_CUDA_API GraphicsResource
{
    public:
    virtual ~GraphicsResource();
    GraphicsResource(const GraphicsResource &) = delete;
    GraphicsResource &operator=(const GraphicsResource &) = delete;

    /**
     * @brief Register the OpenGL object with CUDA. Needs the OpenGL context
     * current (after raylib's InitWindow).
     * @return SUCCESS_INTEROP_CODE if it works.
     */
    int registerInCUDA();

    /** @brief Unmap if needed, then unregister. Safe if not registered. */
    int unregisterInCUDA();

    /** @brief Map this resource alone, see \ref mapResources. */
    int map(cudaStream_t stream = 0);

    /** @brief Unmap this resource alone, see \ref unmapResources. */
    int unmap(cudaStream_t stream = 0);

    [[nodiscard]] bool isRegistered() const
    {
        return _resource != nullptr;
    }

    [[nodiscard]] bool isMapped() const
    {
        return _mapped;
    }

    /** OpenGL name of the object. */
    [[nodiscard]] unsigned int getGLId() const
    {
        return _glId;
    }

    protected:
    GraphicsResource(unsigned int glId, Access access);

    /** cudaGraphicsRegisterFlags matching \ref Access. */
    [[nodiscard]] unsigned int registerFlags() const;

    /** Register the object, filling @p resource. */
    virtual int registerResource(cudaGraphicsResource_t *resource) = 0;
    /** Read what CUDA sees of the object, once mapped. */
    virtual int onMapped() = 0;
    /** Release what onMapped created, before unmapping. */
    virtual int onUnmapping() = 0;

    unsigned int _glId;
    Access _access;
    cudaGraphicsResource_t _resource{nullptr};
    bool _mapped{false};

    friend int mapResources(GraphicsResource *const *resources, int count,
                            cudaStream_t stream);
    friend int unmapResources(GraphicsResource *const *resources, int count,
                              cudaStream_t stream);
};

} // namespace interopRaylibCUDA
