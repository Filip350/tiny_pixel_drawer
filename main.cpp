#include <fstream>
#include <cstring>

#include "tga.h"
#include "drawing.h"

TGA_Header header{};

int main(){
  header.datatypecode = 2;
  header.width = 100;
  header.height = 100;
  header.bitsperpixel = 32;
  header.imagedescriptor = 8;

  unsigned char* data;
  data = new unsigned char[header.width*header.height*(header.bitsperpixel >> 3)];

  color black{0,0,0,255};
  color white{255,255,255,255};
  
  for(int i=0; i<header.width*header.height; i++){
    std::memcpy(data+i*4,&black,4);
  }

  draw_line(white, 10, 00, 90, 90, data, header);

  save_tga_image(data, header);
  delete[] data;

  return 0;
}