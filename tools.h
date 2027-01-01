// Name: Ahmad Masood Mirza    Roll No: bscs26020
#ifndef TOOLS_H
#define TOOLS_H

#include "picture.h"

struct Rgb {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

int absolute(int v);
void set_pixel(Picture& img, int x, int y, Rgb c);

bool load_bmp(Picture& img, const char filename[]);
bool save_bmp(const Picture& img, const char filename[]);

void mirror(Picture& img, bool horizontal);
void crop(Picture& img, int x1, int y1, int x2, int y2);

void line(Picture& img, int x1, int y1, int x2, int y2, Rgb c, int thick);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, Rgb c, bool filled, int thick);
void circle(Picture& img, int cx, int cy, int r, Rgb c, bool filled, int thick);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, Rgb c, bool filled, int thick);
void arc(Picture& img, int cx, int cy, int r, int part, Rgb c, int thick);
void border(Picture& img, int thick, Rgb c);
void frame(Picture& img, int margin, int thick, Rgb c);

void text(Picture& img, int x, int y, const char words[], Rgb c, int size);
void stretch(Picture& img, int new_w, int new_h);
void scale(Picture& img, int percent);
void shape(Picture& img, int cx, int cy, int r, int sides, Rgb c, bool filled, int thick);
bool read_number(int& number);

void tint(Picture& img, int dr, int dg, int db);
void grey(Picture& img);
void red(Picture& img);

#endif
