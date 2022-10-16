# mulle-bitmap

#### 👾 mulle-bitmap describes and handles... bitmaps

Bitmaps use integer values. That's in contrast to [mulle-geometry](//github.com/MulleUI/mulle-geometry), which uses
floating point values.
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


## Example

``` c
void  convertFromRGBAByteComponents( struct CGBitmapInfo dstInfo,
                                     unsigned char *rgba_pixels,
                                     unsigned int w,
                                     unsigned int h)
{
   struct CGBitmap   srcImage;
   struct CGBitmap   dstImage;

   CGBitmapInit( &srcImage,
                 rgba_pixels,
                 CGBitmapInfoMakeWHRGBABytes( w, h),
                 NULL);

   CGBitmapInitWithBitmapConvertedToEncoding( &dstImage,
                                              dstInfo,
                                              srcImage,
                                              NULL);

   ...
   CGBitmapDone( &dstImage);
}
```

### You are here

![Overview](overview.dot.svg)


## mulle-sde

This is a [mulle-sde](//github.com/mulle-sde) project. mulle-sde combines
recursive package management with cross-platform builds via **cmake**:

Action  | Command                               | Description
--------|---------------------------------------|---------------
Build   | `mulle-sde craft [--release|--debug]` | Builds into local `kitchen` folder
Add     | `mulle-sde dependency add --c --github MulleUI mulle-bitmap` | Add mulle-bitmap to another mulle-sde project as a dependency
Install | `mulle-sde install --prefix /usr/local https://github.com/MulleUI/mulle-bitmap.git` | Like `make install`


### Manual Installation


Install the requirements:

Requirements                                      | Description
--------------------------------------------------|-----------------------
[some-requirement](//github.com/some/requirement) | Some requirement

Install into `/usr/local`:

``` sh
cmake -B build \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      -DCMAKE_PREFIX_PATH=/usr/local \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


<!--
extension : mulle-sde/sde
directory : demo/library
template  : .../README.md
Suppress this comment with `export MULLE_SDE_GENERATE_FILE_COMMENTS=NO`
-->
