#include "interop_raylib_cuda/log.h"

#include <cstdio>

namespace interopRaylibCUDA
{

namespace
{
LogCallback &currentCallback()
{
    static LogCallback callback = nullptr;
    return callback;
}
} // namespace

void setLogCallback(LogCallback callback)
{
    currentCallback() = callback;
}

void logError(const char *message)
{
    if (currentCallback() != nullptr)
    {
        currentCallback()(message);
        return;
    }
    std::fprintf(stderr, "[InteropRaylibCUDA] %s\n", message);
}

} // namespace interopRaylibCUDA
