# mulle-bitmap

#### 👾 mulle-bitmap describes and handles... bitmaps

Bitmaps use integer values. That's in contrast to [mulle-geometry](//github.com/MulleUI/mulle-geometry),
which uses floating point values.
The datatypes of both libraries are fairly similiar though. mulle-bitmap can
perform a limited amount of bitmap format conversions. These conversions are
very inefficent though and only intended as fallback code.

mulle-bitmap also contains a small BMP file format writer. For more file
formats use [MulleUIImage](//github.com/MulleUI/MulleUIImage).

The `struct CGBitmap` can be used to maintain an uncompressed bitmap. It
references the bitmap data and contains the information about the bitmap
organization: width, height, pixel encoding and stride.

| Datatype                   | Description                                        |
|----------------------------|----------------------------------------------------|
| `struct MulleIntegerPoint` | `.x` and `.y` in integer                           |
| `struct MulleIntegerSize`  | `.width` and `.height` in integer                  |
| `struct MulleIntegerRect`  | combines point `.origin` and size as `.size `      |
| `CGBitmapEncoding`         | an enumeration of various bitmap encodings         |
| `struct CGBitmapInfo`      | description of a bitmap except for the actual data |
| `struct CGBitmap`          | representation of an actual bitmap in memory       |





| Release Version                                       | Release Notes
|-------------------------------------------------------|--------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/mulle-gfx/mulle-bitmap.svg?branch=release) [![Build Status](https://github.com/mulle-gfx/mulle-bitmap/workflows/CI/badge.svg?branch=release)](//github.com/mulle-gfx/mulle-bitmap/actions) | [RELEASENOTES](RELEASENOTES.md) |






### You are here

![Overview](overview.dot.svg)





## Add

**This project is a component of the [mulle-core](//github.com/mulle-core/mulle-core) library. As such you usually will *not* add or install it
individually, unless you specifically do not want to link against
`mulle-core`.**


### Add as an individual component

Use [mulle-sde](//github.com/mulle-sde) to add mulle-bitmap to your project:

``` sh
mulle-sde add github:mulle-gfx/mulle-bitmap
```

To only add the sources of mulle-bitmap with dependency
sources use [clib](https://github.com/clibs/clib):


``` sh
clib install --out src/mulle-gfx mulle-gfx/mulle-bitmap
```

Add `-isystem src/mulle-gfx` to your `CFLAGS` and compile all the sources that were downloaded with your project.


## Install

### Install with mulle-sde

Use [mulle-sde](//github.com/mulle-sde) to build and install mulle-bitmap and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/mulle-gfx/mulle-bitmap/archive/latest.tar.gz
```

### Manual Installation

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [mulle-core](https://github.com/mulle-core/mulle-core)             | 🌋 Almagamated library of mulle-core and mulle-c

Install **mulle-bitmap** into `/usr/local` with [cmake](https://cmake.org):

``` sh
cmake -B build \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      -DCMAKE_PREFIX_PATH=/usr/local \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



