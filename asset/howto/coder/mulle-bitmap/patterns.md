<!-- Keywords: static bitmap, CGBitmapMake, CGBitmapConvert, CGBitmapDump, CGBitmapWriteToBMPFile, CGBitmapInitWithContentsOfFile, CGBitmapColorAverage1x1AtPoint -->
# Patterns

## Create static RGBA bitmap and debug-dump as BMP

From `test/10-bmp/write-bmp.c` and `test/30-sample/sample-rgba-2x2.c`:

```c
static unsigned char   pixels[ 2][ 2][ 4] =
{
   { { 0xFF, 0x00, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF } },
   { { 0x00, 0x00, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x00, 0xFF } }
};

struct CGBitmap   bitmap;

bitmap = CGBitmapMake( pixels,
                       CGBitmapInfoMakeWHRGBABytes( 2, 2),
                       NULL);   // NULL = static, no free

CGBitmapDump( bitmap);   // writes ./bitmap-0000.bmp
```

## BMP write to stdout (for test harnesses)

From `test/10-bmp/write-bmp.c`:

```c
// low-level: write header then bitmap data
bmpfile_write_rgba32_header( stdout, 2, 2);
bmpfile_write_rgba32_bitmap( stdout, rgba_pixels, 2, 2, 2 * 4);
```

## Convert bitmap encoding or size

From `test/20-resize/test-2x2.inc`:

```c
struct CGBitmap   srcImage;

// source: static 2x2 RGBA
srcImage = CGBitmapMake( rgba_pixels,
                         CGBitmapInfoMakeWHRGBABytes( 2, 2),
                         NULL);

// target: monochrome, same size
struct CGBitmapInfo   dstInfo;
dstInfo = CGBitmapInfoMake( CGPixelSizeMake( 2, 2),
                            0,
                            CGBitmapEncodingMonochromeBytes);

struct CGBitmap   dstImage;
dstImage = CGBitmapConvert( srcImage, dstInfo, NULL);
// dstImage always has freshly allocated bytes

CGBitmapDone( dstImage);   // free converted bitmap
```

Check whether conversion is needed first to avoid unnecessary allocation:

```c
if( CGBitmapNeedsConversion( srcImage, dstInfo))
   dstImage = CGBitmapConvert( srcImage, dstInfo, allocator);
else
   dstImage = srcImage;   // no allocation
```

## Load image from file

From `CGBitmap+STBImage.h`:

```c
struct CGBitmap   bitmap;

CGBitmapInitWithContentsOfFile( &bitmap, "input.png");
if( CGBitmapIsNull( bitmap))
   return( 1);

CGBitmapWriteToPNGFile( bitmap, "output.png");   // re-encode as PNG
CGBitmapDone( bitmap);     // frees via mulle_stb_allocator
```

## Load from memory buffer

```c
CGBitmapInitWithFileBytes( &bitmap, filebytes, length);
```

## Load from FILE*

```c
_CGBitmapInitWithFILE( &bitmap, fp);
```

## Write to PNG or JPG

```c
// alternate channel order, premultiplied alpha, and flip are canonicalized
// to straight-alpha RGBA automatically
CGBitmapWriteToPNGFile( bitmap, "out.png");
CGBitmapWriteToJPGFile( bitmap, "out.jpg", 85);   // quality 1-100
```

## Bilinear color sampling at floating-point coordinates

From `test/30-sample/sample-rgba-2x2.c`:

```c
float   rgba[ 4];

CGBitmapColorAverage1x1AtPoint( bitmap, 0.5f, 0.5f, rgba);
// rgba[0..3] in 0.0-1.0 range, clamped at edges
```

## Copy a bitmap

```c
struct CGBitmap   copy;
copy = CGBitmapCopy( srcImage, &mulle_default_allocator);
// same encoding and size, newly allocated bytes
CGBitmapDone( copy);
```

## Use automatic stride calculation

Pass `0` for stride — it will be set to `width * pixelSize`:

```c
CGBitmapInfoMake( CGPixelSizeMake( 256, 256), 0, CGBitmapEncodingRGBABytes);
// stride == 256 * 4 == 1024
```

## Iterate scanlines

```c
NSUInteger   y;
for( y = 0; y < CGBitmapGetHeight( bitmap); y++)
{
   void   *line = CGBitmapGetLineBytes( bitmap, y);
   // process line (lineLength bytes per row)
}
```
