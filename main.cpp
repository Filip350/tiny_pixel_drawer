#include <fstream>
#include <cstring>
#include <cstdlib>
#include <utility>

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

TGA_Header header{};

struct color {
  unsigned char b,g,r,a;
};

void save_tga_image(unsigned char* data){
  std::ofstream file("output.tga", std::ios::binary);
  if(file.is_open()){
    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(data), header.width*header.height*(header.bitsperpixel >> 3));
  }
  file.close();
}

void set_pixel(color color, int x, int y, unsigned char* data){
  std::memcpy(data+(header.width*y*4)+(x*4),&color,4);
}

void draw_line(color color, int x0, int y0, int x1, int y1, unsigned char* data){

  if(x0==x1 && y0==y1){
    set_pixel(color, x0, y0, data);
  }else{
    int runs = x1-x0;
    int height = std::abs(y1-y0);

    bool stroma_linia = false;

    if(std::abs(height)>std::abs(runs)){
      stroma_linia = true;
      std::swap(x0,y0);
      std::swap(x1,y1);
      runs = x1-x0;
      height = std::abs(y1-y0);
    }

    if(x0>x1){
      std::swap(x0,x1);
      std::swap(y0,y1);
      runs = x1-x0;
    }

    int x = x0-1;

    float y_offset = (float)height/runs;
    float actual_y_error = 0;
    int y = y0;

    for (int i=0; i<runs+1; i++){
      x++;

      if(stroma_linia){
        set_pixel(color, y, x, data);
      }else{
        set_pixel(color, x, y, data);
      }

      actual_y_error += y_offset;

      if(actual_y_error >= 0.5){
        if(y0<y1){
          y++;
        }else{
          y -= 1;
        }
        actual_y_error += -1;
      }
    }
  }
}

int main(){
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
  header.imagedescriptor = 8;

  unsigned char* data;
  data = new unsigned char[header.width*header.height*(header.bitsperpixel >> 3)];

  color black{0,0,0,255};
  color white{255,255,255,255};
  
  for(int i=0; i<header.width*header.height; i++){
    std::memcpy(data+i*4,&black,4);
  }

  draw_line(white, 10, 10, 90, 90, data);

  save_tga_image(data);
  delete[] data;

  return 0;
}