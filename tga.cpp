#include "tga.h"
#include <fstream>
#include <utility>

void save_tga_image(unsigned char* data, TGA_Header header){
  std::ofstream file("output.tga", std::ios::binary);
  if(file.is_open()){
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(data), header.width*header.height*(header.bitsperpixel >> 3));
  }
  file.close();
}