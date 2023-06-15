#include "CGBitmap.h"


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeByteRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;
   float    mono;

   mono     = *p++ / 255.0f;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeByteWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;
   float    mono;

   // little 'f's really make a difference in generated code!
   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = (uint8_t) (mono * 255.0f);
   return( p);
}


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeFloatRead( void *p_in, float rgba[ 4])
{
   float   *p = p_in;
   float   mono;

   mono     = *p++ / 255.0f;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *MonochromeFloatWrite( void *p_in, float rgba[ 4])
{
   float   *p = p_in;
   float   mono;

   mono = (0.2125f * rgba[ 0] * rgba[ 3]) +
          (0.7154f * rgba[ 1] * rgba[ 3]) +
          (0.0721f * rgba[ 2] * rgba[ 3]);
   *p++ = mono;
   return( p);
}


static void   *RGBBytesRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = 1.0f;
   return( p);
}

static void   *RGBBytesWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   *p++ = (uint8_t) (rgba[ 0] * rgba[ 3] * 255.0f); // premultiply alpha
   *p++ = (uint8_t) (rgba[ 1] * rgba[ 3] * 255.0f);
   *p++ = (uint8_t) (rgba[ 2] * rgba[ 3] * 255.0f);
   return( p);
}


static void   *RGBFloatsRead( void *p_in, float rgba[ 4])
{
   float   *p = p_in;

   rgba[ 0] = *p++;
   rgba[ 1] = *p++;
   rgba[ 2] = *p++;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBFloatsWrite( void *p_in, float rgba[ 4])
{
   float   *p = p_in;

   *p++ = rgba[ 0] * rgba[ 3];  // premultiply alpha
   *p++ = rgba[ 1] * rgba[ 3];
   *p++ = rgba[ 2] * rgba[ 3];
   return( p);
}

// problem here, endianness...
static void   *RGBAFloatsRead( void *p_in, float rgba[ 4])
{
   memcpy( rgba, p_in, sizeof( float[ 4]));
   return( ((uint8_t *) p_in) + sizeof( float[ 4]));
}


static void   *RGBAFloatsWrite( void *p_in, float rgba[ 4])
{
   memcpy( p_in, rgba, sizeof( float[ 4]));
   return( ((uint8_t *) p_in) + sizeof( float[ 4]));
}


static void   *RGBABytesRead( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = *p++ / 255.0f;
   return( p);
}


static void   *RGBABytesWrite( void *p_in, float rgba[ 4])
{
   uint8_t   *p = p_in;

   *p++ = (uint8_t) (rgba[ 0] * 255.0f);
   *p++ = (uint8_t) (rgba[ 1] * 255.0f);
   *p++ = (uint8_t) (rgba[ 2] * 255.0f);
   *p++ = (uint8_t) (rgba[ 3] * 255.0f);
   return( p);
}


typedef void  *(*IO_function_t)( void *bytes, float rgba[ 4]);

static IO_function_t  IOFunctionForReadingEncoding( enum CGBitmapEncoding encoding)
{
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             :
   case CGBitmapEncodingFlipYRGBABytes        : return( RGBABytesRead);
   case CGBitmapEncodingRGBAFloats            :
   case CGBitmapEncodingFlipYRGBAFloats       : return( RGBAFloatsRead);
   case CGBitmapEncodingMonochromeBytes       :
   case CGBitmapEncodingFlipYMonochromeBytes  : return( MonochromeByteRead);
   case CGBitmapEncodingMonochromeFloats      :
   case CGBitmapEncodingFlipYMonochromeFloats : return( MonochromeFloatRead);
   case CGBitmapEncodingRGBBytes              :
   case CGBitmapEncodingFlipYRGBBytes         : return( RGBBytesRead);
   case CGBitmapEncodingRGBFloats             :
   case CGBitmapEncodingFlipYRGBFloats        : return( RGBFloatsRead);
   }
   return( 0);
}


static IO_function_t  IOFunctionForWritingEncoding( enum CGBitmapEncoding encoding)
{
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             :
   case CGBitmapEncodingFlipYRGBABytes        : return( RGBABytesWrite);
   case CGBitmapEncodingRGBAFloats            :
   case CGBitmapEncodingFlipYRGBAFloats       : return( RGBAFloatsWrite);
   case CGBitmapEncodingMonochromeBytes       :
   case CGBitmapEncodingFlipYMonochromeBytes  : return( MonochromeByteWrite);
   case CGBitmapEncodingMonochromeFloats      :
   case CGBitmapEncodingFlipYMonochromeFloats : return( MonochromeFloatWrite);
   case CGBitmapEncodingRGBBytes              :
   case CGBitmapEncodingFlipYRGBBytes         : return( RGBBytesWrite);
   case CGBitmapEncodingRGBFloats             :
   case CGBitmapEncodingFlipYRGBFloats        : return( RGBFloatsWrite);
   }
   return( 0);
}


struct CGBitmapLineIterator
{
   uint8_t     *curr;
   uint8_t     *sentinel;
   NSInteger   offset;
   NSUInteger  lineSize;
};

static void   CGBitmapLineIteratorInit( struct CGBitmapLineIterator *p,
                                        struct CGBitmapInfo info,
                                        void *bytes)
{
   enum CGBitmapEncoding   encoding;
   NSInteger               stride;

   encoding     = CGBitmapInfoGetEncoding( info);
   stride       = CGBitmapInfoGetStride( info);

   p->curr      = bytes;
   p->lineSize  = CGBitmapInfoGetLineLength( info);

   if( CGBitmapEncodingIsFlipped( encoding))
   {
      p->sentinel = &p->curr[ CGBitmapInfoGetLineByteOffset( info, -1)];
      p->curr    += CGBitmapInfoGetLineByteOffset( info, info.size.height - 1);
      // after we consumed a line, move back to where we started and then
      // subtract the stride to get to the previous line
      p->offset   = - (NSInteger) p->lineSize - stride;
   }
   else
   {
      p->offset   = stride -  p->lineSize;
      p->sentinel = &p->curr[ info.size.height * stride];
   }
}

static inline int   CGBitmapLineIteratorHasLines( struct CGBitmapLineIterator *p)
{
   return( p->curr != p->sentinel);
}

//
// Only works if src and dst are of same size
//
static inline void
   CGBitmapLineIteratorMemcpyLineIterator( struct CGBitmapLineIterator *dst,
                                           struct CGBitmapLineIterator *src)
{
   memcpy( dst->curr, src->curr, dst->lineSize);
   dst->curr = &dst->curr[ dst->lineSize + dst->offset];
   src->curr = &src->curr[ src->lineSize + src->offset];
}


//
// TODO: use dstIO for multiple pixels like  bunches of 16 or so, for less
//       overhead
//
// Only works if src and dst are of same size
//
static inline void
   CGBitmapLineIteratorIOCopyLineIterator( struct CGBitmapLineIterator *dst,
                                           IO_function_t dstIO,
                                           struct CGBitmapLineIterator *src,
                                           IO_function_t srcIO)
{
   float     rgba[ 4];
   uint8_t   *dstSentinel;

   dstSentinel = &dst->curr[ dst->lineSize];
   while( dst->curr < dstSentinel)
   {
      src->curr = (*srcIO)( src->curr, rgba);
      dst->curr = (*dstIO)( dst->curr, rgba);
   }

   src->curr = &src->curr[ src->offset];
   dst->curr = &dst->curr[ dst->offset];
}


enum
{
   NoChange       = 0,
   GeometryChange = 0x1,
   StrideChange   = 0x2,
   EncodingChange = 0x4
};


// not "fast", but fairly small. Generally one does not use this routine
// that's a job OpenGL will do for us. But sometimes it can be convenient
// to have.
struct CGBitmap    CGBitmapConvert( struct CGBitmap srcImage,
                                    struct CGBitmapInfo dstInfo,
                                    struct mulle_allocator *allocator)
{
   struct CGBitmap                dstImage;
   enum CGBitmapEncoding          srcEncoding;
   enum CGBitmapEncoding          dstEncoding;
   void                           *dstBytes;
   struct CGBitmapInfo            srcInfo;
   struct CGBitmapLineIterator    dstRover;
   struct CGBitmapLineIterator    srcRover;
   IO_function_t                  srcIO;
   IO_function_t                  dstIO;
   struct MulleIntegerPoint       dstPoint;
   struct MulleIntegerPoint       srcPoint;
   double                         srcX, srcY;
   double                         dx, dy;
   float                          rgba[ 4];
   size_t                         length;
   void                           *p;
   void                           *q;
   int                            needsFlip;
   NSInteger                      y;
   int                            change;

   srcInfo = CGBitmapGetBitmapInfo( srcImage);

   if( srcInfo.size.width < 1 || srcInfo.size.height < 1)
      return( CGBitmapNull);
   if( dstInfo.size.width < 1 || dstInfo.size.height < 1)
      return( CGBitmapNull);

   srcEncoding = CGBitmapInfoGetEncoding( srcInfo);
   dstEncoding = CGBitmapInfoGetEncoding( dstInfo);

   change = NoChange;
   if( CGBitmapInfoGetEncoding( srcInfo) != CGBitmapInfoGetEncoding( dstInfo))
      change |= EncodingChange;
      // just a geometry change ?
   if( ! MulleIntegerSizeEqualToIntegerSize( srcInfo.size, dstInfo.size))
      change |= GeometryChange;
   if( srcInfo.stride != dstInfo.stride)
      change |= StrideChange;
      // just a stride change

   allocator   = allocator ? allocator : &mulle_default_allocator;
   length      = CGBitmapInfoGetAllocationSize( dstInfo);
   dstBytes    = mulle_allocator_malloc( allocator, length);
   dstImage    = CGBitmapMake( dstBytes, dstInfo, allocator);
   dstIO       = IOFunctionForWritingEncoding( dstEncoding);
   srcIO       = IOFunctionForReadingEncoding( srcEncoding);


   switch( change)
   {
   case NoChange     : 
      memcpy( dstBytes, srcImage.bytes, length);
      return( dstImage);

   case StrideChange : // just reorganize
      length = CGBitmapInfoGetLineLength( dstInfo);
      for( y = 0; y < dstInfo.size.height; y++)
      {
         memcpy( CGBitmapGetLineBytes( dstImage, y),
                 CGBitmapGetLineBytes( srcImage, y),
                 length);
      }
      return( dstImage);

   case EncodingChange                : 
   case StrideChange | EncodingChange : // just reorganize
      //
      // the conversion is pretty lame: we convert to RGBA float and then
      // convert to what we want, if the encoding differs.
      //
      if( MulleIntegerSizeEqualToIntegerSize( dstInfo.size, srcImage.info.size))
      {
         CGBitmapLineIteratorInit( &dstRover, dstInfo, dstBytes);
         CGBitmapLineIteratorInit( &srcRover, srcImage.info, srcImage.bytes);

         //
         // the conversion is pretty lame: we convert to RGBA float and then
         // convert to what we want, if the encoding differs.
         //
         if( CGBitmapEncodingByRemovingFlipping( srcEncoding) == 
             CGBitmapEncodingByRemovingFlipping( dstEncoding))  // can just memcpy from top to bottom
         {
            while( CGBitmapLineIteratorHasLines( &dstRover))
               CGBitmapLineIteratorMemcpyLineIterator( &dstRover, &srcRover);
            return( dstImage);
         }

         while( CGBitmapLineIteratorHasLines( &dstRover))
            CGBitmapLineIteratorIOCopyLineIterator( &dstRover, dstIO,
                                                    &srcRover, srcIO);
         return( dstImage);
      }

      default : ; // fall thru
   }


   // we hafta scale. So the first shot is we just do a retarded sampling
   // of the nearest pixel. Would be nice to use OpenGL with a shader for this
   // but at this level we don't have it. Could do better, but won't for now
   // and the GPU should be used for this anyway

   dx = (double) srcInfo.size.width / dstInfo.size.width;
   dy = (double) srcInfo.size.height / dstInfo.size.height;

   // assume double is good enough to avoid precision errors here
   srcY = 0.0;

   needsFlip = CGBitmapEncodingIsFlipped( srcEncoding) ^ CGBitmapEncodingIsFlipped( dstEncoding);
   if( needsFlip)
   {
      dy   = - dy;
      srcY = (double) (srcImage.info.size.height - 1);
   }
   
   for( dstPoint.y = 0; dstPoint.y < dstInfo.size.height; dstPoint.y++)
   {
      srcX         = 0.0;
      srcPoint.y   = (NSInteger) srcY;
      srcY        += dy;
      assert( srcPoint.y < srcImage.info.size.height);
      q            = CGBitmapGetLineBytes( dstImage, dstPoint.y);
 
      for( dstPoint.x = 0; dstPoint.x < dstInfo.size.width; dstPoint.x++)
      {
         srcPoint.x = (NSInteger) srcX;
         srcX      += dx;
         assert( srcPoint.x < srcImage.info.size.width);
 
         // TODO: could use a multi-pixel sampler to get a nicer
         //       interpolated color
         p = CGBitmapGetPixelBytes( srcImage, srcPoint);
         (*srcIO)( p, rgba);
         q = (*dstIO)( q, rgba);
      }
   }

   return( dstImage);
}

