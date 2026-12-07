# mulle-bitmap

#### 👾 Integer-based bitmap handling

Bitmaps use integer values. That's in contrast to [mulle-geometry](//github.com/mulle-gfx/mulle-geometry),
which uses floating point values.

mulle-bitmap provides:

- An uncompressed bitmap container (`struct CGBitmap`) with clear ownership
  semantics
- A packed, self-describing pixel format descriptor (`CGBitmapEncoding`) that
  can be queried, compared and flipped without knowing the pixel type
- Integer-based pixel geometry (`CGPixelPoint`, `CGPixelSize`, `CGPixelRect`)
- Format conversion between mono/RGB/RGBA in byte or float variants
- Bitmap resizing via the bundled `stb_image_resize2`
- Image loading from file, FILE* or memory via the bundled `stb_image`
- A debug BMP writer

| Datatype                   | Description                                        |
|----------------------------|----------------------------------------------------|
| `struct CGPixelPoint`      | `.x` and `.y` in integer                           |
| `struct CGPixelSize`       | `.width` and `.height` in integer                  |
| `struct CGPixelRect`       | combines point `.origin` and size as `.size`       |
| `CGBitmapEncoding`         | a packed, self-describing pixel format descriptor  |
| `struct CGBitmapInfo`      | description of a bitmap except for the actual data |
| `struct CGBitmap`          | representation of an actual bitmap in memory       |

The types and encoding descriptor are available standalone via
`#include <mulle-bitmap/CGBitmapTypes.h>` — no linkage required.

### AI agent support

This library ships with structured documentation for AI-assisted development:

- **[Coder Guide](asset/howto/coder/mulle-bitmap)** — quirks, patterns, encoding layout
- **[API Summary](asset/dox/api/toc)** — function index
- **[DeepWiki](https://deepwiki.com/mulle-gfx/mulle-bitmap)** — generated deep documentation

Run `mulle-sde howto cat` and `mulle-sde api list` inside the project for
inline access.



| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/mulle-gfx/mulle-bitmap.svg) [![Build Status](https://github.com/mulle-gfx/mulle-bitmap/workflows/CI/badge.svg)](//github.com/mulle-gfx/mulle-bitmap/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for mulle-bitmap](https://deepwiki.com/mulle-gfx/mulle-bitmap)




## Documentation & Guides

* [API Summary](asset/dox/api/toc)
* [Coder Guide](asset/howto/coder/mulle-bitmap)

## Usage

Create an `RGBA` bitmap in memory, fill it and store it as a BMP file:

``` c
#include <mulle-bitmap/mulle-bitmap.h>
#include <mulle-bitmap/CGBitmap+BMP.h>

int  main( void)
{
   uint8_t  bytes[ 32 * 32 * 4];

   for( int y = 0; y < 32; y++)
      for( int x = 0; x < 32; x++)
      {
         uint8_t  *p = &bytes[ (y * 32 + x) * 4];
         p[ 0] = x * 8;      /* red   -> horizontal */
         p[ 1] = y * 8;      /* green -> vertical   */
         p[ 2] = 0x40;       /* blue                */
         p[ 3] = 0xFF;       /* alpha               */
      }

   struct CGBitmap  bitmap = CGBitmapStaticRGBABytesData( bytes, 32, 32);
   CGBitmapWriteToBMPFile( bitmap, "gradient.bmp");
   return( 0);
}
```

The `CGBitmapEncoding` is a packed, self-describing format code. You can
decode it and even flip it, without knowing the pixel type:

``` c
CGBitmapEncoding  encoding = CGBitmapGetEncoding( bitmap);

printf( "%s (%zu bytes/pixel, %d channels, flipped: %d)\n",
        CGBitmapEncodingUTF8String( encoding),
        CGBitmapEncodingGetPixelSize( encoding),
        CGBitmapEncodingGetNumberOfColorComponents( encoding),
        CGBitmapEncodingIsFlipped( encoding));

CGBitmapEncoding  topdown = CGBitmapEncodingByFlipping( encoding);
```

Load any image file and resize it:

``` c
#include <mulle-bitmap/mulle-bitmap.h>
#include <mulle-bitmap/CGBitmap+STBImage.h>

int  main( void)
{
   struct CGBitmap   src;
   struct CGBitmap   dst;

   CGBitmapInitWithContentsOfFile( &src, "photo.jpg");
   if( CGBitmapIsNull( src))
      return( 1);

   // resize to 128x128 RGBA
   struct CGBitmapInfo  dstInfo = CGBitmapInfoMakeWH( 128, 128, 0,
                                                      CGBitmapEncodingRGBABytes);
   dst = CGBitmapConvert( src, dstInfo);
   CGBitmapDone( &src);

   // use dst.bytes ...
   CGBitmapDone( &dst);
   return( 0);
}
```


### You are here

![Overview](overview.dot.svg)





## Add

**This project is a component of the [mulle-gfx](//github.com/mulle-gfx/mulle-gfx) library.
As such you usually will *not* add or install it individually, unless you
specifically do not want to link against `mulle-gfx`.**


### Add as a cmake subproject

Add [mulle-core](//github.com/mulle-core/mulle-core) and
mulle-bitmap with
[FetchContent](https://cmake.org/cmake/help/latest/module/FetchContent.html):

``` cmake
include( FetchContent)

set( MULLE__CORE_TAG "master" CACHE STRING "branch or tag to fetch mulle-core from")

FetchContent_Declare( MULLE__CORE
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core.git
   GIT_TAG        "${MULLE__CORE_TAG}")
FetchContent_MakeAvailable( MULLE__CORE)

set( MULLE__BITMAP_TAG "master" CACHE STRING "branch or tag to fetch mulle-bitmap from")

FetchContent_Declare( MULLE__BITMAP
   GIT_REPOSITORY https://github.com/mulle-gfx/mulle-bitmap.git
   GIT_TAG        "${MULLE__BITMAP_TAG}")
FetchContent_MakeAvailable( MULLE__BITMAP)

target_link_libraries( ${PROJECT_NAME} PUBLIC mulle-bitmap)
target_link_libraries( ${PROJECT_NAME} PUBLIC mulle-core)
```

### Add with mulle-sde

Use [mulle-sde](https://mulle-sde.github.io/) to add mulle-bitmap to your project:

``` sh
mulle-sde add github:mulle-gfx/mulle-bitmap
```

### Add sources with clib

``` sh
clib install --out src/mulle-gfx mulle-gfx/mulle-bitmap
```

Add `-isystem src/mulle-gfx` to your `CFLAGS` and compile all the sources that were downloaded with your project.


## Install

### Install with cmake

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [zlib](https://github.com/madler/zlib)             | 
| [mulle-core](https://github.com/mulle-core/mulle-core)             | 🌋 Amalgamated library of mulle-core + mulle-concurrent + mulle-c

Download the latest [tar](https://github.com/mulle-gfx/mulle-bitmap/archive/refs/tags/latest.tar.gz) or [zip](https://github.com/mulle-gfx/mulle-bitmap/archive/refs/tags/latest.zip) archive and unpack it.

Install **mulle-bitmap** into `/usr/local` with [cmake](https://cmake.org):

``` sh
cmake -B build \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      -DCMAKE_PREFIX_PATH=/usr/local \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```

### Install with mulle-sde

Use [mulle-sde](https://mulle-sde.github.io/) to build and install mulle-bitmap and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/mulle-gfx/mulle-bitmap/archive/latest.tar.gz
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



