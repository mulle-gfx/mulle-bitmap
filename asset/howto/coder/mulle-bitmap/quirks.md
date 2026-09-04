<!-- Keywords: allocator, stride, encoding, flipY, BMP, stb_image, premultiplied, conversion, CGBitmapDone, CGBitmapNull -->
# Quirks

## Memory ownership via allocator

- `allocator == NULL` means **static/borrowed** memory — `CGBitmapDone` is a no-op.
- `allocator != NULL` means **owned** memory — `CGBitmapDone` calls `mulle_allocator_free`.
- `CGBitmapConvert` always allocates fresh bytes and sets the allocator you passed.
- `CGBitmapInitWithContentsOfFile` uses `&mulle_stb_allocator` — its `calloc`/`realloc` call `abort()`; `free` calls `stbi_image_free`. Only `CGBitmapDone` works to free.

## Stride vs line length

- **Stride** is bytes per scanline (may include padding or be negative).
- **Line length** *≤ stride*, is `width * pixelSize`, no padding. Use `CGBitmapGetLineLength` for data-without-padding.
- Negative stride is allowed (bottom-up bitmap), but `CGBitmapGetAllocationLength` takes absolute value.

## CGBitmapConvert always allocates

`CGBitmapConvert` always returns a bitmap with freshly-allocated bytes, even for a no-op. Check `CGBitmapNeedsConversion` first to avoid the allocation:

```c
if( CGBitmapNeedsConversion( src, dstInfo))
   dst = CGBitmapConvert( src, dstInfo, allocator);
else
   dst = src;   // same bitmap, no allocation
```

`CGBitmapConvert` returns `CGBitmapNull` if source or destination dimensions are < 1.

## Premultiplied alpha in RGB encodings

From `CGBitmap.c` (`RGBBytesWrite`, `RGBFloatsWrite`):

- Write functions for RGB (no alpha) **premultiply alpha** into the RGB values:
  `value = rgba[0] * rgba[3] * 255.0f`.

- Write functions for RGBA (with alpha) do **not** premultiply.

- Monochrome writes also premultiply by alpha.

## FlipY encoding

- `CGBitmapEncodingFlipYRGBABytes` and similarly named encodings store lines bottom-to-top.
- Use `CGBitmapEncodingIsFlipped` to detect, `CGBitmapEncodingByFlipping` to toggle, `CGBitmapEncodingByRemovingFlipping` to clear.
- `CGBitmapConvert` preserves flip-flip equivalence as a memcpy path; geometry+encoding changes handle flip internally.
- When flip changes, the built-in fallback conversion navigates the source in reverse Y order (`CGBitmap.c:358-363`).

## BMP writer is debug-only

- `CGBitmapWriteToBMPFile` and `CGBitmapDump` are for debugging, not production.
- No BMP reader exists in this library.
- `CGBitmapWriteToBMPFile` supports RGBA bytes and monochrome bytes only; other encodings return -1.
- `CGBitmapDump` writes to auto-incrementing file `./dump-NNNN.bmp`.

## All stb_image loading returns RGBA bytes

`CGBitmapInitWithContentsOfFile`, `_CGBitmapInitWithFILE`, and `CGBitmapInitWithFileBytes` always force 4 channels (`stbi_load(..., 4)`). The returned bitmap always has `CGBitmapEncodingRGBABytes`.

## PNG/JPG write requires RGBA byte encoding

`CGBitmapWriteToPNGFile` and `CGBitmapWriteToJPGFile` return -1 (with `errno = EINVAL`) if the bitmap does not have an RGBA byte encoding.

## Encoding bitfield layout

From `CGBitmap.h`:

```
| pppppp | xxxxffffobbbtnnn | ssssssss |
bits  0-7:  pixel size in bytes (s)
bits  8-10: color component count (n): 1=mono, 3=RGB, 4=RGBA, 0=palette
bit  11:    0=integer, 1=floating point (t)
bits 12-14: component size selector (b): 0=char/float, 1=int16/double, 2=int32, 3=int64
bit  15:    flip Y (o)
bits 16-19: color space (f): 0=RGB
bits 20-23: unused (x)
bits 24-29: palette size (p)
```

The only encodings "in use" according to comments are `CGBitmapEncodingRGBABytes` and `CGBitmapEncodingFlipYRGBABytes`. Others exist for framebuffer reads and I/O.

## CGBitmapIsNull vs CGBitmapNull

- `CGBitmapIsNull(bitmap)` returns 1 when `bitmap.bytes == NULL`.
- `CGBitmapNull` is a compound-literal constant `{ .bytes = NULL, ... }`.
- `CGBitmapConvert` returns `CGBitmapNull` on failure.

## Value vs pointer API naming

| Prefix | Semantics |
|--------|-----------|
| `CGBitmap*` (no underscore) | takes `struct CGBitmap` by value |
| `_CGBitmap*` | takes `struct CGBitmap *` by pointer |

Both forms exist for most query/access functions. Prefer value-form in calling code, pointer-form when working with pointers.

## Negative stride

`CGBitmapInfoGetAllocationLength` takes `abs(stride * height)`, allowing negative stride for bottom-up layouts. The line-offset and line-iteration code does not clamp stride sign automatically — callers must handle negative stride correctly when doing manual pixel access.
