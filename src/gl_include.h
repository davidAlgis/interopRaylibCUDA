/**
 * @file gl_include.h
 * @brief cuda_gl_interop.h with what it needs, kept out of the public
 * headers so windows.h and GL never meet raylib's own declarations.
 */
#pragma once

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <cuda_gl_interop.h>

// GL 1.1 headers lack the targets introduced later
#ifndef GL_TEXTURE_2D_ARRAY
#define GL_TEXTURE_2D_ARRAY 0x8C1A
#endif
