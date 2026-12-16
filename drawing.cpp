#include <utility>
#include <cstring>

#include "tga.h"
#include "drawing.h"

void set_pixel(color color, int x, int y, unsigned char* data, TGA_Header header){
  std::memcpy(data+(header.width*y*4)+(x*4),&color,4);
}

void draw_line(color color, int x0, int y0, int x1, int y1, unsigned char* data, TGA_Header header){

  if(x0==x1 && y0==y1){
    set_pixel(color, x0, y0, data, header);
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
        set_pixel(color, y, x, data, header);
      }else{
        set_pixel(color, x, y, data, header);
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