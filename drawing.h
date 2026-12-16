#ifndef DRAWING_H
#define DRAWING_H

struct color {
  unsigned char b,g,r,a;
};

void set_pixel(color color, int x, int y, unsigned char* data, TGA_Header header);

void draw_line(color color, int x0, int y0, int x1, int y1, unsigned char* data, TGA_Header header);

#endif