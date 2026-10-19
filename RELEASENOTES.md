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
