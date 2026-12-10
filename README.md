# interopRaylibCUDA

Let CUDA read and write raylib textures and vertex buffers in place, without a
copy through the host. It is the raylib counterpart of
[InteropUnityCUDA](https://github.com/davidAlgis/InteropUnityCUDA), without what
Unity needs (render-API factory, Direct3D, plugin events): raylib runs on
OpenGL, so a `Texture` and a `Buffer` wrap an OpenGL object directly.

## Build

A shared library with CMake, depending only on the CUDA toolkit:

```cmake
add_subdirectory(interopRaylibCUDA)
target_link_libraries(myApp PRIVATE InteropRaylibCUDA)
```

## Use

Register once the window is open, map around each CUDA use, unregister before
`CloseWindow` (the destructors do it).

```cpp
#include "interop_raylib_cuda.h"

Texture2D tex = LoadTextureFromImage(GenImageColor(512, 512, BLACK));
interopRaylibCUDA::Texture cudaTex(tex.id, tex.width, tex.height);
cudaTex.registerInCUDA();

// each frame
cudaTex.map();
writeKernel<<<cudaTex.getDimGrid(), cudaTex.getDimBlock()>>>(
    cudaTex.getSurfaceObject(), time); // surf2Dwrite inside
cudaTex.unmap();
DrawTexture(tex, 0, 0, WHITE);
```

* **Several resources a frame:** `mapResources` / `unmapResources` map them in
  one call, a single CUDA/OpenGL synchronisation instead of one per resource.
* **Copy instead of a kernel:** `Texture::copyFromDevice` copies a device
  buffer into a mapped texture.
* **Vertex buffers:** `interopRaylibCUDA::Buffer buffer(mesh.vboId[0], bytes)`,
  then `buffer.getDevicePointer<float3>()` while mapped.
* **Mipmaps:** raylib does not refresh them; call `GenTextureMipmaps` after
  unmapping.
* **Errors:** every call returns `SUCCESS_INTEROP_CODE` (0) or an error code,
  and logs to stderr or to the callback given to `setLogCallback`.
