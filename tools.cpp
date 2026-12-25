// Name: Ahmad Masood Mirza    Roll No: bscs26020
#include <cstdlib>
#include <cmath>
#include "tools.h"

void set_pixel(Picture& img, int x, int y, Rgb c) {
    if (x < 0 || x >= img.W || y < 0 || y >= img.H) return;
    img.pic[y][x][0] = c.r;
    img.pic[y][x][1] = c.g;
    img.pic[y][x][2] = c.b;
}

static void stamp(Picture& img, int x, int y, Rgb c, int t) {
    int start = -(t / 2);
    for (int dy = start; dy < start + t; dy++) {
        for (int dx = start; dx < start + t; dx++) {
            set_pixel(img, x + dx, y + dy, c);
        }
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, Rgb c, int thick) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while (true) {
        stamp(img, x1, y1, c, thick);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, Rgb c, bool filled, int thick) {
    if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
    if (filled) {
        for (int y = y1; y <= y2; y++) {
            for (int x = x1; x <= x2; x++) {
                set_pixel(img, x, y, c);
            }
        }
    } else {
        line(img, x1, y1, x2, y1, c, thick);
        line(img, x2, y1, x2, y2, c, thick);
        line(img, x2, y2, x1, y2, c, thick);
        line(img, x1, y2, x1, y1, c, thick);
    }
}

void circle(Picture& img, int cx, int cy, int r, Rgb c, bool filled, int thick) {
    int inner = r - thick;
    if (inner < 0) inner = 0;
    for (int y = cy - r; y <= cy + r; y++) {
        for (int x = cx - r; x <= cx + r; x++) {
            int d2 = (x - cx) * (x - cx) + (y - cy) * (y - cy);
            if (d2 > r * r) continue;
            if (filled || d2 >= inner * inner) {
                set_pixel(img, x, y, c);
            }
        }
    }
}

static int side(int px, int py, int ax, int ay, int bx, int by) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, Rgb c, bool filled, int thick) {
    if (!filled) {
        line(img, x1, y1, x2, y2, c, thick);
        line(img, x2, y2, x3, y3, c, thick);
        line(img, x3, y3, x1, y1, c, thick);
        return;
    }
    int minx = x1, maxx = x1, miny = y1, maxy = y1;
    if (x2 < minx) minx = x2;
    if (x3 < minx) minx = x3;
    if (x2 > maxx) maxx = x2;
    if (x3 > maxx) maxx = x3;
    if (y2 < miny) miny = y2;
    if (y3 < miny) miny = y3;
    if (y2 > maxy) maxy = y2;
    if (y3 > maxy) maxy = y3;
    for (int y = miny; y <= maxy; y++) {
        for (int x = minx; x <= maxx; x++) {
            int a = side(x, y, x1, y1, x2, y2);
            int b = side(x, y, x2, y2, x3, y3);
            int d = side(x, y, x3, y3, x1, y1);
            bool has_neg = (a < 0) || (b < 0) || (d < 0);
            bool has_pos = (a > 0) || (b > 0) || (d > 0);
            if (!(has_neg && has_pos)) {
                set_pixel(img, x, y, c);
            }
        }
    }
}

void arc(Picture& img, int cx, int cy, int r, int start_deg, int end_deg, Rgb c, int thick) {
    const double PI = 3.14159265358979;
    if (r < 1) {
        stamp(img, cx, cy, c, thick);
        return;
    }
    double step = 0.5 / r;
    double a = start_deg * PI / 180.0;
    double stop = end_deg * PI / 180.0;
    while (a <= stop) {
        int x = cx + (int)lround(r * cos(a));
        int y = cy - (int)lround(r * sin(a));
        stamp(img, x, y, c, thick);
        a += step;
    }
}

void border(Picture& img, int thick, Rgb c) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            if (x < thick || x >= img.W - thick || y < thick || y >= img.H - thick) {
                set_pixel(img, x, y, c);
            }
        }
    }
}

void frame(Picture& img, int margin, int thick, Rgb c) {
    rectangle(img, margin, margin, img.W - 1 - margin, img.H - 1 - margin, c, false, thick);
}

void tint(Picture& img, int dr, int dg, int db) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            int v[3] = { dr, dg, db };
            for (int k = 0; k < 3; k++) {
                int n = img.pic[y][x][k] + v[k];
                if (n > 255) n = 255;
                if (n < 0) n = 0;
                img.pic[y][x][k] = (unsigned char)n;
            }
        }
    }
}

void grey(Picture& img) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            int avg = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            img.pic[y][x][0] = (unsigned char)avg;
            img.pic[y][x][1] = (unsigned char)avg;
            img.pic[y][x][2] = (unsigned char)avg;
        }
    }
}

void red(Picture& img) {
    for (int y = 0; y < img.H; y++) {
        for (int x = 0; x < img.W; x++) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
        }
    }
}
