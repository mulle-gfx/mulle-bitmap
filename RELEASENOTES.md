### 0.0.1



feature: add PNG/JPG writers and STB-based resize/convert support

* new CGBitmapWriteToPNGFile() and CGBitmapWriteToJPGFile() to write bitmaps to PNG/JPEG files
* integrated `stb_image_write` and `stb_image_resize2` to provide fast image resizing and conversion via `_CGBitmapConvertSTB()`
* exposed BMP helper APIs and dump functions `(MULLE__BITMAP_GLOBAL)` so BMP/PNG/JPG writers are part of the public API
* added Windows compatibility shim for `putc_unlocked` to improve portability
* updated/bundled `stb_image_resize2` (internal) and added optional zlib compression hook for stb write



* MulleInteger... has renamed to CGPixel
* made `_CGBitmapGetPixelRGBAFloatComponents` global

* mulle-bitmap now provides and implement `stb_image.h`





* rename CGBitmapPoint et al. to MulleIntegerPoint, because we need it also elsewhere and duplication of basic types is bad
