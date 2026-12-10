/**
 * @file cuda_check.h
 * @brief Private error macros: log and return the error code.
 */
#pragma once

#include "interop_raylib_cuda/log.h"
#include <cstdio>
#include <cuda_runtime.h>

namespace interopRaylibCUDA::detail
{
/** Log @p status if it is an error; return it as an int. */
inline int check(cudaError_t status, const char *call, const char *file,
                 int line)
{
    if (status == cudaSuccess)
    {
        return SUCCESS_INTEROP_CODE;
    }
    char message[512];
    std::snprintf(message, sizeof(message), "%s failed with %s (%s:%d)", call,
                  cudaGetErrorString(status), file, line);
    logError(message);
    return static_cast<int>(status);
}
} // namespace interopRaylibCUDA::detail

/** Return the CUDA error of @p call, logged, from an int function. */
#define INTEROP_CUDA_CHECK_RETURN(call)                                        \
    do                                                                         \
    {                                                                          \
        const int interopRet = ::interopRaylibCUDA::detail::check(             \
            (call), #call, __FILE__, __LINE__);                                \
        if (interopRet != ::interopRaylibCUDA::SUCCESS_INTEROP_CODE)           \
        {                                                                      \
            return interopRet;                                                 \
        }                                                                      \
    } while (0)

/** Log the CUDA error of @p call, where nothing can be returned. */
#define INTEROP_CUDA_CHECK(call)                                               \
    (void)::interopRaylibCUDA::detail::check((call), #call, __FILE__, __LINE__)

/** Return the non-zero code of an int @p call of this library. */
#define INTEROP_CHECK_RETURN(call)                                             \
    do                                                                         \
    {                                                                          \
        const int interopRet = (call);                                         \
        if (interopRet != ::interopRaylibCUDA::SUCCESS_INTEROP_CODE)           \
        {                                                                      \
            return interopRet;                                                 \
        }                                                                      \
    } while (0)
