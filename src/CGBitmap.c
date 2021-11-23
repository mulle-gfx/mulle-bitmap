#include "CGBitmap.h"

// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeByteIO( void *p_in, float rgba[ 4], int write)
{
   uint8_t   *p = p_in;
   float    mono;
   if( write)
   {  // little 'f's really make a difference in generated code!
      mono = (0.2125f * rgba[ 0]) + (0.7154f * rgba[ 1]) + (0.0721f * rgba[ 2]);
      *p++ = (uint8_t) (mono / 255.0f);
      return( p);
   }

   mono     = *p++ / 255.0f;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}


// https://stackoverflow.com/questions/14330/rgb-to-monochrome-conversion
static void   *MonochromeFloatIO( void *p_in, float rgba[ 4], int write)
{
   float   *p = p_in;
   float   mono;

   if( write)
   {
      mono = (0.2125f * rgba[ 0]) + (0.7154f * rgba[ 1]) + (0.0721f * rgba[ 2]);
      *p++ = mono;
      return( p);
   }

   mono     = *p++;
   rgba[ 0] = 0.2125f * mono;
   rgba[ 1] = 0.7154f * mono;
   rgba[ 2] = 0.0721f * mono;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBBytesIO( void *p_in, float rgba[ 4], int write)
{
   uint8_t   *p = p_in;

   if( write)
   {
      *p++ = (uint8_t) (rgba[ 0] * 255.0f);
      *p++ = (uint8_t) (rgba[ 1] * 255.0f);
      *p++ = (uint8_t) (rgba[ 2] * 255.0f);
      return( p);
   }

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBFloatsIO( void *p_in, float rgba[ 4], int write)
{
   float   *p = p_in;

   if( write)
   {
      *p++ = rgba[ 0];
      *p++ = rgba[ 1];
      *p++ = rgba[ 2];
      return( p);
   }

   rgba[ 0] = *p++;
   rgba[ 1] = *p++;
   rgba[ 2] = *p++;
   rgba[ 3] = 1.0f;
   return( p);
}


static void   *RGBAFloatsIO( void *p_in, float rgba[ 4], int write)
{
   if( write)
      memcpy( p_in, rgba, sizeof( float[ 4]));
   else
      memcpy( rgba, p_in, sizeof( float[ 4]));
   return( ((uint8_t *) p_in) + sizeof( float[ 4]));
}


static void   *RGBABytesIO( void *p_in, float rgba[ 4], int write)
{
   uint8_t   *p = p_in;

   if( write)
   {
      *p++ = (uint8_t) (rgba[ 0] * 255.0f);
      *p++ = (uint8_t) (rgba[ 1] * 255.0f);
      *p++ = (uint8_t) (rgba[ 2] * 255.0f);
      *p++ = (uint8_t) (rgba[ 3] * 255.0f);
      return( p);
   }

   rgba[ 0] = *p++ / 255.0f;
   rgba[ 1] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   rgba[ 2] = *p++ / 255.0f;
   return( p);
}

typedef void  *(*IO_function_t)( void *p_in, float rgba[ 4], int write);

static IO_function_t  IOFunctionForEncoding( enum CGBitmapEncoding encoding)
{
   switch( encoding)
   {
   case CGBitmapEncodingRGBABytes             :
   case CGBitmapEncodingFlipYRGBABytes        : return( RGBABytesIO);
   case CGBitmapEncodingRGBAFloats            :
   case CGBitmapEncodingFlipYRGBAFloats       : return( RGBAFloatsIO);
   case CGBitmapEncodingMonochromeBytes       :
   case CGBitmapEncodingFlipYMonochromeBytes  : return( MonochromeByteIO);
   case CGBitmapEncodingMonochromeFloats      :
   case CGBitmapEncodingFlipYMonochromeFloats : return( MonochromeFloatIO);
   case CGBitmapEncodingRGBBytes              :
   case CGBitmapEncodingFlipYRGBBytes         : return( RGBBytesIO);
   case CGBitmapEncodingRGBFloats             :
   case CGBitmapEncodingFlipYRGBFloats        : return( RGBFloatsIO);
   }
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
   p->lineSize  = CGBitmapInfoGetLineSize( info);

   if( CGBitmapEncodingIsFlipped( encoding))
   {
      p->curr    += CGBitmapInfoGetLineByteOffset( info, info.size.height - 1);
      // after we consumed a line, move back to where we started and then
      // subtract the stride to get to the previous line
      p->offset   = - (NSInteger) p->lineSize - stride;
      p->sentinel = &p->curr[ - stride];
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
   float      rgba[ 4];
   uint8_t   *dstSentinel;

   dstSentinel = &dst->curr[ dst->lineSize];
   while( dst->curr < dstSentinel)
   {
      src->curr = (*srcIO)( src->curr, rgba, 0);
      dst->curr = (*dstIO)( dst->curr, rgba, 1);
   }

   src->curr = &src->curr[ src->offset];
   src->curr = &src->curr[ src->offset];
}


// not "fast", but fairly small. Generally one does not use this routine
// that's a job OpenGL will do for us. But sometimes it can be convenient
// to have.
void   *CGBitmapConvertBytesToEncoding( void *srcBytes,
                                        struct CGBitmapInfo srcInfo,
                                        enum CGBitmapEncoding dstEncoding,
                                        struct mulle_allocator *allocator)
{
   enum CGBitmapEncoding          srcEncoding;
   struct CGBitmapInfo            dstInfo;
   size_t                         dstSize;
   void                           *dstBytes;
   struct CGBitmapLineIterator    dstRover;
   struct CGBitmapLineIterator    srcRover;
   IO_function_t                  srcIO;
   IO_function_t                  dstIO;

   if( ! srcBytes)
      return( srcBytes);
   if( srcInfo.size.width < 1 || srcInfo.size.height < 1)
      return( NULL);

   srcEncoding = CGBitmapInfoGetEncoding( srcInfo);
   if( dstEncoding == srcEncoding)
      return( srcBytes);

   dstInfo  = CGBitmapInfoMake( srcInfo.size, 0, dstEncoding);
   dstSize  = CGBitmapInfoGetAllocationSize( dstInfo);
   dstBytes = mulle_allocator_malloc( allocator, dstSize);

   //
   // the conversion is pretty lame: we convert to RGBA float and then
   // convert to what we want, if the encoding differs.
   //

   CGBitmapLineIteratorInit( &dstRover, dstInfo, dstBytes);
   CGBitmapLineIteratorInit( &srcRover, srcInfo, srcBytes);

   //
   // the conversion is pretty lame: we convert to RGBA float and then
   // convert to what we want, if the encoding differs.
   //
   dstIO = IOFunctionForEncoding( dstEncoding);
   srcIO = IOFunctionForEncoding( srcEncoding);
   if( srcIO == dstIO)  // can just memcpy from top to bottom
   {
      while( CGBitmapLineIteratorHasLines( &dstRover))
         CGBitmapLineIteratorMemcpyLineIterator( &dstRover, &srcRover);
      return( dstBytes);
   }

   while( CGBitmapLineIteratorHasLines( &dstRover))
      CGBitmapLineIteratorIOCopyLineIterator( &dstRover, dstIO,
                                              &srcRover, srcIO);
   return( dstBytes);
}
