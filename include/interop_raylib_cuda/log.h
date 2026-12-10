/**
 * @file log.h
 * @brief Where the library reports its errors.
 */
#pragma once

#include "export.h"

namespace interopRaylibCUDA
{
/** Receives each error message, without a trailing newline. */
using LogCallback = void (*)(const char *message);

/**
 * @brief Send the errors to @p callback instead of stderr; nullptr restores
 * stderr. Raylib users can forward them to TraceLog.
 */
INTEROP_RAYLIB_CUDA_API void setLogCallback(LogCallback callback);

/** @brief Report @p message through the current callback. */
INTEROP_RAYLIB_CUDA_API void logError(const char *message);
} // namespace interopRaylibCUDA
