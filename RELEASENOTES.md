## 0.2.0











* new "Image Info Query Functions" section explains querying image dimensions, type and component count without fully decoding the image
* ``stbi_info_res`` struct returns `type`, `x`, `y`, `comp`, ``is_16_bit`,` ``is_hdr`` and ``is_iphone_png``
* ``stbi_info2`,` ``stbi_info2_from_memory`,` ``stbi_info2_from_file`` and ``stbi_info2_from_callbacks`` replace the older out-parameter ``stbi_info*`` functions, which remain available
* documents additional configuration macros ``STB_IMAGE_STATIC`,` ``STBI_NO_LINEAR`` and ``STBI_MINGW_ENABLE_SSE2``



* image loading picks up the upstream 2.31–2.34 bug fixes (JPEG progressive decode, BMP/TGA/PNG header parsing, size-overflow checks, palette initialization)
* **BREAKING** Softimage PIC decoding was removed; the `STBI_NO_PIC` / `STBI_ONLY_PIC` defines no longer exist
* iPhone (CgBI) PNGs are now returned in their stored BGR/BGRA byte order unless `stbi_convert_iphone_png_to_rgb(1)` is enabled


feature: add channel order and premultiplied alpha encodings

* `CGBitmapEncoding` now carries channel order (RGBA/BGRA/ARGB/ABGR) and a
  premultiplied alpha flag, with named encodings for all variants
* new `CGBitmapEncodingNativeARGB32` for Cairo ARGB32 surfaces (BGRA bytes on
  little-endian, ARGB on big-endian)
* new `CGBitmapGetRGBABytes()` batch read API: converts any pixel rect to
  straight RGBA bytes, clips to the bitmap and keeps 4-component byte sources
  on an integer fast path
* pixel reads/writes now honor channel order and unpremultiply/premultiply
  alpha as the encoding dictates
* `CGBitmapWriteToPNGFile` and `CGBitmapWriteToJPGFile` accept any supported
  encoding, canonicalizing to tightly packed straight-alpha RGBA first
* `CGBitmapEncodingGetColorSpace()` masks its result to 4 bits, so the new
  channel-order and alpha bits no longer leak into the color space value


### 0.1.1








* Correct global allocator notes: `stb_image` and `stb_image_resize2` abort on calloc/reallocarray
* Document `MULLE__BITMAP_VERSION` as 0.1.1



* replace the removed `realloc` callback with `reallocarray` in the STB image allocators, so the library builds against current mulle-allocator

## 0.1.0




feature: split pixel geometry and encoding types into a standalone header

* new `mulle-bitmap/CGBitmapTypes.h` exposes `CGPixelPoint`, `CGPixelSize`, `CGPixelRect` and the `CGBitmapEncoding` descriptor without requiring linkage
* **BREAKING**: static bitmap macro `CGBitmapEncodingRGBAFloats` renamed to `CGBitmapStaticRGBAFloatsData` to match the RGBABytes/static naming scheme
* added ``mulle_stbir_allocator`` alongside ``mulle_stb_allocator`` for stb-based resizing
* monochrome conversions now reproduce the monochrome value directly instead of weighting via Rec. 601 luminance coefficients (fix)
* image loading from file/`FILE*`/memory now uses the default computed stride instead of forcing `channels * width`
* exported `STBIDEF`, `STBIWDEF` and `STBIRDEF` for the stb image and resize APIs
* `CGBitmapDump` output renamed to `dump-NNNN.bmp`; BMP dump no longer depends on mulle-buffer


### 0.0.1

Various small improvements
