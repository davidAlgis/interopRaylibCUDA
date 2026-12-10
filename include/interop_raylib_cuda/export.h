/**
 * @file export.h
 * @brief Symbol export of the InteropRaylibCUDA shared library.
 */
#pragma once

#if defined _WIN32 || defined __CYGWIN__
#ifdef INTEROP_RAYLIB_CUDA_EXPORTS
#define INTEROP_RAYLIB_CUDA_API __declspec(dllexport)
#else
#define INTEROP_RAYLIB_CUDA_API __declspec(dllimport)
#endif
#elif __GNUC__ >= 4 || defined __clang__
#define INTEROP_RAYLIB_CUDA_API __attribute__((visibility("default")))
#else
#define INTEROP_RAYLIB_CUDA_API
#endif

namespace interopRaylibCUDA
{
/** Returned by every call that succeeds; anything else is a failure. */
constexpr int SUCCESS_INTEROP_CODE = 0;
} // namespace interopRaylibCUDA
