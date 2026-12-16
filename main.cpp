#include <fstream>
#include <cstring>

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

struct color {
  unsigned char b,g,r,a;
};

void save_tga_image(unsigned char* data, TGA_Header header){
  std::ofstream file("output.tga", std::ios::binary);
  if(file.is_open()){
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(data), header.width*header.height*(header.bitsperpixel >> 3));
  }
  file.close();
}

void set_pixel(color color, int x, int y, unsigned char* data, TGA_Header header){
  std::memcpy(data+(header.width*y*4)+(x*4),&color,4);
}

int main(){

  TGA_Header header{};
  // header.idlength = 0;
  // header.colourmaptype = 0;
  header.datatypecode = 2;
  // header.colourmaporigin = 0;
  // header.colourmaplength = 0;
  // header.colourmapdepth = 0;
  // header.x_origin = 0;
  // header.y_origin = 0;
  header.width = 100;
  header.height = 100;
  header.bitsperpixel = 32;
  header.imagedescriptor = 40;

  unsigned char* data;
  data = new unsigned char[header.width*header.height*(header.bitsperpixel >> 3)];

  color black{0,0,0,255};
  color white{255,255,255,255};
  
  for(int i=0; i<header.width*header.height; i++){
    std::memcpy(data+i*4,&black,4);
  }

  set_pixel(white, 50, 50, data, header);

  save_tga_image(data, header);
  delete[] data;

  return 0;
}