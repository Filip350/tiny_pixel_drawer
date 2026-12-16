#ifndef TGA_H
#define TGA_H

#pragma pack(push,1)
struct TGA_Header{
  char  idlength;
  char  colourmaptype;
  char  datatypecode;
  short int colourmaporigin;
  short int colourmaplength;
  char  colourmapdepth;
  short int x_origin;
  short int y_origin;
  short width;
  short height;
  char  bitsperpixel;
  char  imagedescriptor;
};
#pragma pack(pop)

void save_tga_image(unsigned char* data, TGA_Header header);

#endif