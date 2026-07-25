<!-- Keywords: CGBitmap, CGBitmapInfo, CGBitmapEncoding, pixel, bitmap, BMP, stb_image, conversion, resize, encoding, flipY -->
# mulle-bitmap — coder howto

Use this topic when you need to work with uncompressed bitmaps using integer
coordinates, convert between pixel encodings, resize bitmaps, or perform
BMP/PNG/JPEG file I/O in code that uses the mulle-gfx library stack.

## Understand first

```bash
mulle-sde api cat mulle-bitmap
mulle-sde api cat CGBitmap
mulle-sde api cat CGBitmapEncoding
mulle-sde api apropos CGBitmap
```

## Local references

| Path | What |
|------|------|
| `src/CGBitmap.h` | Core types: CGPixelPoint, CGPixelSize, CGPixelRect, CGBitmapEncoding, CGBitmapInfo, CGBitmap |
| `src/CGBitmap+BMP.h` | Low-level BMP writing and CGBitmapWriteToBMPFile / CGBitmapDump |
| `src/CGBitmap+STBImage.h` | stb_image-based loading (CGBitmapInitWithContentsOfFile) and writing (CGBitmapWriteToPNGFile, CGBitmapWriteToJPGFile), resize allocators |
| `src/CGBitmap.c` | CGBitmapConvert, iterator-based copy, pixel sampling |
| `src/CGBitmap+STBImage.c` | STB image implementation, _CGBitmapConvertSTB, mulle_stb_allocator |
| `test/10-bmp/write-bmp.c` | BMP write-to-stdout demo |
| `test/20-resize/test-2x2.inc` | Shared conversion/resize test harness |
| `test/30-sample/sample-rgba-2x2.c` | Bilinear color sampling demo |
| `asset/dox/TOC.md` | Full API reference |

## API families

| Surface | Key types / functions | Source |
|---------|----------------------|--------|
| **Pixel geometry** | `CGPixelPoint`, `CGPixelSize`, `CGPixelRect` | `src/CGBitmap.h` |
| **Encoding** | `CGBitmapEncoding` (bitfield), query/predicate functions | `src/CGBitmap.h` |
| **Bitmap metadata** | `CGBitmapInfo` (size, stride, encoding, no data ownership) | `src/CGBitmap.h` |
| **Bitmap in memory** | `CGBitmap` (bytes + info + allocator), `CGBitmapMake`, `CGBitmapGetPixelBytes` | `src/CGBitmap.h` |
| **Conversion** | `CGBitmapConvert`, `CGBitmapCopy`, `CGBitmapNeedsConversion` | `src/CGBitmap.h`, `src/CGBitmap.c` |
| **BMP I/O (debug)** | `CGBitmapWriteToBMPFile`, `CGBitmapDump`, low-level `bmp_rgba32_write_file` | `src/CGBitmap+BMP.h` |
| **Image I/O (production)** | `CGBitmapInitWithContentsOfFile`, `CGBitmapWriteToPNGFile`, `CGBitmapWriteToJPGFile` | `src/CGBitmap+STBImage.h` |
| **Pixel sampling** | `CGBitmapColorAverage1x1AtPoint`, `_CGBitmapGetPixelRGBAFloatComponents` | `src/CGBitmap.h`, `src/CGBitmap.c` |

## Workflow

1. Create or obtain `struct CGBitmap` — via `CGBitmapMake` (static data), `CGBitmapInitWithContentsOfFile` (file load), or `CGBitmapConvert` (transform).
2. Query metadata with `CGBitmapGetSize`, `CGBitmapGetEncoding`, etc.
3. Access pixels with `CGBitmapGetPixelBytes` (integer coords) or `CGBitmapColorAverage1x1AtPoint` (bilinear float coords).
4. Convert format/size with `CGBitmapConvert` when needed.
5. Write to file via `CGBitmapWriteToBMPFile` (debug) or `CGBitmapWriteToPNGFile`/`CGBitmapWriteToJPGFile` (production).
6. Free with `CGBitmapDone` if the bitmap owns its memory (allocator != NULL).

## Verify / report

```bash
mulle-sde test
```
