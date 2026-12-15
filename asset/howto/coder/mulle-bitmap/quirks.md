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

## Channel order and premultiplied alpha

`CGBitmapEncoding` carries two extra pieces of layout information:

- **Channel order** — RGBA, BGRA, ARGB, or ABGR.
- **Alpha mode** — straight or premultiplied.

The older `CGBitmapEncodingRGBABytes` remains **straight-alpha RGBA**.
Premultiplied variants are explicit, for example:

```c
CGBitmapEncodingRGBAPremultipliedBytes
CGBitmapEncodingBGRAPremultipliedBytes
CGBitmapEncodingNativeARGB32      /* B,G,R,A on little-endian */
```

Conversions always use a canonical **straight-alpha RGBA float** as the
intermediate. Reading a premultiplied bitmap unpremultiplies; writing a
premultiplied bitmap premultiplies. An alpha of zero reads as RGB zero.

RGB and monochrome writes still composite over black by multiplying alpha into
the color channels. That is independent of the bitmap's alpha mode.

`CGBitmapEncodingIsRGBABytes()` intentionally stays strict: it matches only the
canonical straight-alpha RGBA byte encodings. Use
`CGBitmapEncodingGetChannelOrder()` or `CGBitmapEncodingIsRGBAOrder()` when you
only care about channel order.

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

Top-down BMPs (negative `biHeight`) are supported. The bundled `stb_image` 2.34
carries a one-line local guard fix for them: upstream validates the height
while it is still unsigned, before normalizing the sign. Keep that patch when
updating the bundled header.

## PNG/JPG write canonicalizes

`CGBitmapWriteToPNGFile` and `CGBitmapWriteToJPGFile` accept any supported
encoding. They convert BGRA/ARGB/ABGR, premultiplied alpha, and flipped bitmaps
to tightly packed straight-alpha RGBA before calling stb_image_write. If that
conversion fails, they return -1 with `errno = EINVAL`.

## Encoding bitfield layout

From `CGBitmap.h`:

```
| pppppp | xaccffffobbbtnnn | ssssssss |
bits  0-7:  pixel size in bytes (s)
bits  8-10: color component count (n): 1=mono, 3=RGB, 4=RGBA, 0=palette
bit  11:    0=integer, 1=floating point (t)
bits 12-14: component size selector (b): 0=char/float, 1=int16/double, 2=int32, 3=int64
bit  15:    flip Y (o)
bits 16-19: color space (f): 0=RGB
bits 20-21: channel order (c): 0=RGBA, 1=BGRA, 2=ARGB, 3=ABGR
bit  22:    premultiplied alpha (a): 0=straight, 1=premultiplied
bit  23:    unused (x)
bits 24-29: palette size (p)
```

`CGBitmapEncodingRGBABytes` and `CGBitmapEncodingFlipYRGBABytes` remain the
canonical straight-alpha RGBA forms. Other orders and premultiplied variants
are opt-in.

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
