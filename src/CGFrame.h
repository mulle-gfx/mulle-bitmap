#ifndef cg_framebuffer_h__
#define cg_framebuffer_h__

#include "include.h"

#include "CGBitmap.h"


enum CGFramebufferBitmapType
{
   CGFramebufferRGBABytes,
   CGFramebufferRGBAFloats,
//   CGFramebufferStencilBytes,   // Nvidia/GL crashes when you try GL_UNSIGNED as return type
   CGFramebufferStencilFloats,
   // CGFramebufferDepthBytes,  // Nvidia/GL crashes when you try GL_UNSIGNED as return type
   CGFramebufferDepthFloats
};



// mulle addition
typedef struct CGFrameInfo
{
   CGSize                 size;             // window coordinates size
   struct CGBitmapSize    framebufferSize;  // actual pixels (frameSize * pixelRatio)
   struct CGBitmapRect    viewportFrame;    // used for the viewport (use: 0, 0, frameSize)
   CGVector               UIScale;
   CGFloat                pixelRatio;
   mulle_timeinterval_t   now;              // CAAbsoluteTime
} CGFrameInfo;


// this is a convenience constructor, it's not fully flexible
static inline struct CGFrameInfo
   CGFrameInfoSFMake( CGSize size, struct CGBitmapSize framebufferSize, CGFloat scale)
{
   struct CGFrameInfo   info;

   memset( &info, 0, sizeof( info));
   info.size               = size;
   info.framebufferSize    = framebufferSize;
   info.viewportFrame.size = framebufferSize;
   info.UIScale            = CGVectorMake( scale, scale);
   info.pixelRatio         = size.width / framebufferSize.width;

   return( info);
}


static inline struct CGFrameInfo
   CGFrameInfoFBMake( struct CGBitmapSize framebufferSize, CGFloat pixelRatio, CGFloat scale)
{
   struct CGFrameInfo   info;

   memset( &info, 0, sizeof( info));
   info.size               = CGSizeMake( framebufferSize.width * pixelRatio,
                                         framebufferSize.height * pixelRatio);
   info.framebufferSize    = framebufferSize;
   info.viewportFrame.size = framebufferSize;
   info.UIScale            = CGVectorMake( scale, scale);
   info.pixelRatio         = pixelRatio;

   return( info);
}


struct CGFramebufferBitmap
{
   void                     *bytes;
   struct mulle_allocator   *allocator;
   struct CGBitmapInfo      info;
};


static inline  void   CGFramebufferBitmapInit( struct CGFramebufferBitmap *p,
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


static inline void   CGFramebufferBitmapDone( struct CGFramebufferBitmap *p)
{
   if( p && p->allocator)
      mulle_allocator_free( p->allocator, p->bytes);
}


#endif
