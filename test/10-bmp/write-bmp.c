#include <mulle-bitmap/mulle-bitmap.h>

#include <stdio.h>


static unsigned char   rgba_pixels[ 2][ 2][ 4] = 
{
   { { 0xFF, 0x00, 0x00, 0xFF }, { 0x00, 0xFF, 0x00, 0xFF } },
   { { 0x00, 0x00, 0xFF, 0xFF }, { 0x80, 0x40, 0x20, 0x10 } }
};


int   main( int argc, char *argv[])
{
   if( ! freopen( NULL, "wb", stdout))
      return( 1);

   if( bmpfile_write_rgba32_header( stdout, 2, 2))
   {
      perror( "fwrite");
      return( 2);
   }

   if( bmpfile_write_rgba32_bitmap( stdout, rgba_pixels, 2, 2, 2 * 4))
   {
      perror( "putc_unlocked");
      return( 3);
   }
  
   return( 0);
}

