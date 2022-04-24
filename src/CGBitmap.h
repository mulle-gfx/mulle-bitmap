#ifndef cg_bitmap_h__
#define cg_bitmap_h__

#include "include.h"
#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include <string.h>

#ifndef NSINTEGER_DEFINED

//
// this must be identical to MulleObjC/src/MulleObjCIntegral.h
//
typedef uintptr_t   NSUInteger;
typedef intptr_t    NSInteger;

#define NSIntegerMax    ((NSInteger) (((NSUInteger) -1) >> 1))
#define NSIntegerMin    (-((NSInteger) (((NSUInteger) -1) >> 1)) - 1)
#define NSUIntegerMax   ((NSUInteger) -1)
#define NSUIntegerMin   (0)

#define NSINTEGER_DEFINED

#endif


//
// these definitions are for "framebuffer" bitmaps
// for algorithms its often easier to have point and width as signed
// so for example for a small width (w = 1) something like i <  w - 2
// doesn't suddenly overflow
//


// This is pixel position, not byte offset
struct CGBitmapPoint
{
   NSInteger   x;
   NSInteger   y;
};

static inline struct CGBitmapPoint    CGBitmapPointMake( NSInteger x, NSInteger y)
{
   return( (struct CGBitmapPoint){ .x = x, .y = y });
}

#define CGBitmapPointZero   CGBitmapPointMake( 0, 0)


//
// these are pixel values, not bytes. To get to the size of a line
// multiply width with sizeof( pixel)
//
struct CGBitmapSize
{
   NSInteger   width;
   NSInteger   height;
};

static inline struct CGBitmapSize    CGBitmapSizeMake(NSInteger w, NSInteger h)
{
   assert( w >= 0);
   assert( h >= 0);

   return( (struct CGBitmapSize){ .width = w, .height = h });
}

#define CGBitmapSizeZero  CGBitmapSizeMake( 0, 0)


static inline int   CGBitmapSizeEqualToSize( struct CGBitmapSize a,
                                             struct CGBitmapSize b)
{
    return( a.width == b.width && a.height == b.height);
}


struct CGBitmapRect
{
   struct CGBitmapPoint   origin;
   struct CGBitmapSize    size;
};

static inline struct CGBitmapRect    CGBitmapRectMake( NSInteger x,
                                                       NSInteger y,
                                                       NSInteger w,
                                                       NSInteger h)
{
   return( (struct CGBitmapRect){ .origin.x = x,
                                  .origin.y = y,
                                  .size.width = w,
                                  .size.height = h
                                });
}


#define CGBitmapRectZero   CGBitmapRectMake( 0, 0, 0, 0)


// MulleCG can only draw CGBitmapEncodingRGBABytes and
// CGBitmapEncodingFlipYRGBABytes. But occasionally it needs to handle other
// formats as welll.
//
// ffffobbbtnnn
// ------------
// 109876543210
// 110000000000
// n: color count 0-7
// t: 0 integer 1: FP
// b: 0: char/float  1:int16_t,double  2:int32_t, 3: int64_t
// o: 0 not flipped, 1 flipped
// f: 0 RGB(A)
// f: 1 HSV

#define  CGBitmapEncodingMake( f, o, b, t, n) \
   (((f & 0xF) << 8) | ((o & 0x1) << 7) | ((b & 0x7) << 4) | ((t & 0x1) << 3) | (n & 0x7))


enum CGBitmapEncoding
{
   CGBitmapEncodingRGBABytes            = CGBitmapEncodingMake( 0, 0, 0, 0, 4),
   CGBitmapEncodingFlipYRGBABytes       = CGBitmapEncodingMake( 0, 1, 0, 0, 4),

   // only supported by framebuffer reads ATM
   CGBitmapEncodingMonochromeBytes      = CGBitmapEncodingMake( 0, 0, 0, 0, 1),
   CGBitmapEncodingFlipYMonochromeBytes = CGBitmapEncodingMake( 0, 1, 0, 0, 1),

   // only supported by framebuffer reads ATM
   CGBitmapEncodingRGBAFloats            = CGBitmapEncodingMake( 0, 0, 0, 1, 4),
   CGBitmapEncodingFlipYRGBAFloats       = CGBitmapEncodingMake( 0, 1, 0, 1, 4),
   CGBitmapEncodingMonochromeFloats      = CGBitmapEncodingMake( 0, 0, 0, 1, 1),
   CGBitmapEncodingFlipYMonochromeFloats = CGBitmapEncodingMake( 0, 1, 0, 1, 1),

   CGBitmapEncodingRGBBytes              = CGBitmapEncodingMake( 0, 0, 0, 0, 3),
   CGBitmapEncodingFlipYRGBBytes         = CGBitmapEncodingMake( 0, 1, 0, 0, 3),
   CGBitmapEncodingRGBFloats             = CGBitmapEncodingMake( 0, 0, 0, 1, 3),
   CGBitmapEncodingFlipYRGBFloats        = CGBitmapEncodingMake( 0, 1, 0, 1, 3),
};


static inline int  CGBitmapEncodingGetNumberOfColorComponents( enum CGBitmapEncoding e)
{
   return( e & 0x7);
}

static inline size_t  CGBitmapEncodingGetSizeOfComponent( enum CGBitmapEncoding e)
{
   switch( (e >> 3) & 0xF)
   {
        // integer
   case 0x0 + (0x00 << 1) : return( sizeof( char));
   case 0x0 + (0x01 << 1) : return( sizeof( int16_t));
   case 0x0 + (0x02 << 1) : return( sizeof( int32_t));
   case 0x0 + (0x03 << 1) : return( sizeof( int64_t));

        // fp
   case 0x1 + (0x00 << 1) : return( sizeof( float));
   default                : return( sizeof( double));
   }
}


static inline int   CGBitmapEncodingHasAlpha( enum CGBitmapEncoding e)
{
   // seems true for now
   return( CGBitmapEncodingGetNumberOfColorComponents( e) == 4);
}

// for now, as we don't have float and other representations
static inline size_t  CGBitmapEncodingGetPixelSize( enum CGBitmapEncoding e)
{
   return( CGBitmapEncodingGetNumberOfColorComponents( e) * CGBitmapEncodingGetSizeOfComponent( e));
}

static inline int  CGBitmapEncodingIsFlipped( enum CGBitmapEncoding e)
{
   return( (e >> 7) & 0x1);
}


static inline int  CGBitmapEncodingByFlipping( enum CGBitmapEncoding e)
{
   return( e ^ 0x80);
}


static inline int  CGBitmapEncodingIsFP( enum CGBitmapEncoding e)
{
   return( (e >> 3) & 0x1);
}


static inline int  CGBitmapEncodingGetColorSpace( enum CGBitmapEncoding e)
{
   return( e >> 8);
}



static inline int   CGBitmapEncodingIsRGBABytes( enum CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingRGBABytes || e == CGBitmapEncodingFlipYRGBABytes);
}


static inline int   CGBitmapEncodingIsRGBAFloats( enum CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingRGBAFloats || e == CGBitmapEncodingFlipYRGBAFloats);
}


static inline int   CGBitmapEncodingIsRGBA( enum CGBitmapEncoding e)
{
   return( CGBitmapEncodingIsRGBABytes( e) || CGBitmapEncodingIsRGBAFloats( e));
}


static inline int   CGBitmapEncodingIsMonochromeBytes( enum CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingMonochromeBytes || e == CGBitmapEncodingFlipYMonochromeBytes);
}


static inline int   CGBitmapEncodingIsMonochromeFloats( enum CGBitmapEncoding e)
{
   return( e == CGBitmapEncodingMonochromeFloats || e == CGBitmapEncodingFlipYMonochromeFloats);
}


static inline int   CGBitmapEncodingIsMonochrome( enum CGBitmapEncoding e)
{
   return( CGBitmapEncodingIsMonochromeBytes( e) || CGBitmapEncodingIsMonochromeFloats( e));
}



// this is a a mulle addition
struct CGBitmapInfo
{
   struct CGBitmapSize     size;
   NSInteger               stride;
   enum CGBitmapEncoding   encoding;
};


//
//             |......... size.width ........|
//     -       .-----------------------------.-------.
//     :       |                             |       |
// size.height |                             |       |
//     :       |                             |       |
//     -       '-----------------------------'-------'
//             |............... stride ..............|
//
// size is in pixels, stride in bytes
//

static inline struct CGBitmapInfo
   CGBitmapInfoMake( struct CGBitmapSize size,
                     NSInteger stride,
                     enum CGBitmapEncoding encoding)
{
   return( (struct CGBitmapInfo){ .size = size,
                                  .stride = stride
                                                ? stride
                                                : size.width * CGBitmapEncodingGetPixelSize( encoding),
                                  .encoding = encoding});
}


static inline struct CGBitmapSize   CGBitmapInfoGetSize( struct CGBitmapInfo info)
{
   return( info.size);
}


static inline NSInteger   CGBitmapInfoGetStride( struct CGBitmapInfo info)
{
   return( info.stride);
}


static inline enum CGBitmapEncoding
  CGBitmapInfoGetEncoding( struct CGBitmapInfo info)
{
   return( info.encoding);
}

//
// MEMO:
// If the GL version does not support non-power-of-two sizes, this value must
// be 2^n + 2*border for some integer n. All implementations support texture
// images that are at least 64 texels wide
// Non-power-of-two textures are supported if the GL version is 2.0 or greater,
// or if the implementation exports the GL_ARB_texture_non_power_of_two
// extension.
// We don't do anything here though.
static inline NSUInteger   CGBitmapInfoGetAllocationSize( struct CGBitmapInfo info)
{
   NSInteger   size;

   size = info.stride * info.size.height;
   return( size < 0 ? -size : size);
}

//
// This is always less or equal to stride. Stride could have some padding
// pixels.
//
static inline NSInteger   CGBitmapInfoGetLineSize( struct CGBitmapInfo info)
{
   NSInteger   nPixels;

   nPixels  = info.size.width;
   nPixels *= CGBitmapEncodingGetPixelSize( info.encoding);
   return( nPixels);
}


static inline NSInteger   CGBitmapInfoGetLineByteOffset( struct CGBitmapInfo info,
                                                         NSInteger y)
{
   return( info.stride * y);
}


static inline NSInteger
  CGBitmapInfoGetByteOffset( struct CGBitmapInfo info, struct CGBitmapPoint point)
{
   assert( info.size.width > 0);
   assert( info.size.height > 0);
   assert( point.x < info.size.width);
   assert( point.y < info.size.height);

   return( info.stride * point.y + point.x * CGBitmapEncodingGetPixelSize( info.encoding));
}


// There is also an iterator in CGBitmap.c, which may need to be exposed
//
// curr is start of line, not end of line, for sequential stepping
static inline void *
  CGBitmapInfoPreviousLineBytes( struct CGBitmapInfo info, void *curr)
{
   return( &((uint8_t *) curr)[ - (NSInteger) info.stride]);
}

// curr is start of line, not end of line, for sequential stepping
static inline void *
  CGBitmapInfoNextLineBytes( struct CGBitmapInfo info, void *curr)
{
   return( &((uint8_t *) curr)[ info.stride]);
}

// curr is start of image
static inline void *
  CGBitmapInfoGetLineBytes( struct CGBitmapInfo info, NSInteger y, void *bytes)
{
   return( &((uint8_t *) bytes)[ CGBitmapInfoGetLineByteOffset( info, y)]);
}


// returns NULL  : conversion not possible
//         bytes : conversion not necessary, returned unchanged
//         else  : convered bytes (you need to free them)
void   *CGBitmapConvertBytesToEncoding( void *srcBytes,
                                        struct CGBitmapInfo srcInfo,
                                        enum CGBitmapEncoding dstEncoding,
                                        struct mulle_allocator *allocator);



struct CGBitmap
{
   void                     *bytes;
   struct mulle_allocator   *allocator;
   struct CGBitmapInfo      info;
};


static inline void   CGBitmapInit( struct CGBitmap *p,
                                   void *bytes,
                                   struct CGBitmapInfo info,
                                   struct mulle_allocator *allocator)
{
   if( ! p)
      return;

   p->bytes     = bytes;
   p->info      = info;
   p->allocator = allocator; // if NULL no free
}


static inline void   CGBitmapDone( struct CGBitmap *p)
{
   if( p && p->allocator)
      mulle_allocator_free( p->allocator, p->bytes);
}


static inline int   _CGBitmapHasRGBABytesEncoding( struct CGBitmap *p)
{
   return( CGBitmapEncodingIsRGBABytes( p->info.encoding));
}


static inline int   _CGBitmapHasGrayscaleByteEncoding( struct CGBitmap *p)
{
   return( CGBitmapEncodingIsMonochromeBytes( p->info.encoding));
}


#endif
