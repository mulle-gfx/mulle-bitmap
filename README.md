# mulle-bitmap

#### 👾 mulle-bitmap describes and handles... bitmaps

Bitmaps use integer coordinates instead of floats like mulle-geometry. The
datatypes are fairly similiar though. The library can do a limited amount of
bitmap format conversions, which are very inefficent. They are intended as
fallback code.

mulle-bitmap also contains a small BMP file format writer. For more file
formats use [MulleUIImage](//github.com/MulleUI/MulleUIImage).

The `struct CGBitmap` can be used to maintain an uncompressed bitmap. It
references the bitmap data and contains the information about the bitmap
organization: width, height, pixel encoding and stride.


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
