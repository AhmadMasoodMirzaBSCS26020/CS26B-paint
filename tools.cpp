// Name: Ahmad Masood Mirza    Roll No: bscs26020
#include <fstream>
#include <iostream>
#include <cmath>
#include "helper.h"
#include "tools.h"
using namespace std;

Picture old_img;

int absolute(int v) {
    if (v < 0) return -v;
    return v;
}

void set_pixel(Picture& img, int x, int y, Rgb c) {
    if (x < 0 || x >= img.W || y < 0 || y >= img.H) return;
    img.pic[y][x][0] = c.r;
    img.pic[y][x][1] = c.g;
    img.pic[y][x][2] = c.b;
}

void stamp(Picture& img, int x, int y, Rgb c, int t) {
    int start = -(t / 2);
    for (int dy = start; dy < start + t; dy++) {
        for (int dx = start; dx < start + t; dx++) {
            set_pixel(img, x + dx, y + dy, c);
        }
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, Rgb c, int thick) {
    int dx = absolute(x2 - x1);
    int dy = absolute(y2 - y1);
    int sx = 1;
    if (x1 > x2) sx = -1;
    int sy = 1;
    if (y1 > y2) sy = -1;
    int err = dx - dy;
    bool done = false;
    while (!done) {
        stamp(img, x1, y1, c, thick);
        if (x1 == x2 && y1 == y2) {
            done = true;
        } else {
            int e2 = 2 * err;
            if (e2 > -dy) { err -= dy; x1 += sx; }
            if (e2 < dx)  { err += dx; y1 += sy; }
        }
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
            if (d2 <= r * r) {
                if (filled || d2 >= inner * inner) {
                    set_pixel(img, x, y, c);
                }
            }
        }
    }
}

int side(int px, int py, int ax, int ay, int bx, int by) {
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

void arc(Picture& img, int cx, int cy, int r, int part, Rgb c, int thick) {
    int inner = r - thick;
    if (inner < 0) inner = 0;
    for (int y = cy - r; y <= cy + r; y++) {
        for (int x = cx - r; x <= cx + r; x++) {
            int dx = x - cx;
            int dy = y - cy;
            int d2 = dx * dx + dy * dy;
            if (d2 <= r * r && d2 >= inner * inner) {
                bool keep = false;
                if (part == 0 && dy <= 0) keep = true;
                if (part == 1 && dy >= 0) keep = true;
                if (part == 2 && dx <= 0) keep = true;
                if (part == 3 && dx >= 0) keep = true;
                if (keep) {
                    set_pixel(img, x, y, c);
                }
            }
        }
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


void put32(unsigned char h[], int pos, int v) {
    h[pos] = v & 255;
    h[pos + 1] = (v >> 8) & 255;
    h[pos + 2] = (v >> 16) & 255;
    h[pos + 3] = (v >> 24) & 255;
}

int get32(const unsigned char h[], int pos) {
    return h[pos] | (h[pos + 1] << 8) | (h[pos + 2] << 16) | (h[pos + 3] << 24);
}

bool load_bmp(Picture& img, const char filename[]) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Could not open " << filename << "\n";
        return false;
    }
    unsigned char header[54];
    file.read((char*)header, 54);
    if (!file || header[0] != 'B' || header[1] != 'M') {
        cout << filename << " is not a BMP file\n";
        return false;
    }
    int offset = get32(header, 10);
    int w = get32(header, 18);
    int h = get32(header, 22);
    int bits = header[28] | (header[29] << 8);
    bool top_down = false;
    if (h < 0) {
        h = -h;
        top_down = true;
    }
    if (bits != 24 || w < 1 || h < 1 || w > 1000 || h > 1000) {
        cout << "Need a 24-bit BMP up to 1000x1000\n";
        return false;
    }
    file.seekg(offset);
    int row_padding = (4 - (w * 3) % 4) % 4;
    unsigned char row[3000];
    for (int i = 0; i < h; i++) {
        file.read((char*)row, 3 * w);
        file.ignore(row_padding);
        int y = h - 1 - i;
        if (top_down) y = i;
        for (int x = 0; x < w; x++) {
            img.pic[y][x][0] = row[3 * x + 2];
            img.pic[y][x][1] = row[3 * x + 1];
            img.pic[y][x][2] = row[3 * x];
        }
    }
    img.W = w;
    img.H = h;
    return true;
}

bool save_bmp(const Picture& img, const char filename[]) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Could not write " << filename << "\n";
        return false;
    }
    int row_padding = (4 - (img.W * 3) % 4) % 4;
    int image_size = (img.W * 3 + row_padding) * img.H;
    unsigned char header[54] = { 0 };
    header[0] = 'B';
    header[1] = 'M';
    put32(header, 2, 54 + image_size);
    put32(header, 10, 54);
    put32(header, 14, 40);
    put32(header, 18, img.W);
    put32(header, 22, img.H);
    header[26] = 1;
    header[28] = 24;
    put32(header, 34, image_size);
    file.write((char*)header, 54);
    char padding[3] = { 0, 0, 0 };
    unsigned char row[3000];
    for (int y = img.H - 1; y >= 0; y--) {
        for (int x = 0; x < img.W; x++) {
            row[3 * x] = img.pic[y][x][2];
            row[3 * x + 1] = img.pic[y][x][1];
            row[3 * x + 2] = img.pic[y][x][0];
        }
        file.write((char*)row, 3 * img.W);
        file.write(padding, row_padding);
    }
    return true;
}

void mirror(Picture& img, bool horizontal) {
    if (horizontal) {
        for (int y = 0; y < img.H; y++) {
            for (int x = 0; x < img.W / 2; x++) {
                for (int k = 0; k < 3; k++) {
                    unsigned char t = img.pic[y][x][k];
                    img.pic[y][x][k] = img.pic[y][img.W - 1 - x][k];
                    img.pic[y][img.W - 1 - x][k] = t;
                }
            }
        }
    } else {
        for (int y = 0; y < img.H / 2; y++) {
            for (int x = 0; x < img.W; x++) {
                for (int k = 0; k < 3; k++) {
                    unsigned char t = img.pic[y][x][k];
                    img.pic[y][x][k] = img.pic[img.H - 1 - y][x][k];
                    img.pic[img.H - 1 - y][x][k] = t;
                }
            }
        }
    }
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= img.W) x2 = img.W - 1;
    if (y2 >= img.H) y2 = img.H - 1;
    if (x1 > x2 || y1 > y2) return;
    int w = x2 - x1 + 1;
    int h = y2 - y1 + 1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            for (int k = 0; k < 3; k++) {
                img.pic[y][x][k] = img.pic[y1 + y][x1 + x][k];
            }
        }
    }
    img.W = w;
    img.H = h;
}

bool read_number(int& number) {
    int digit = 0;
    while (digit <= 9) {
        if (is_key_pressed('0' + digit) && number < 10000) {
            number = number * 10 + digit;
            cout << "Number: " << number << "\n";
        }
        digit++;
    }
    if (is_key_pressed(259)) {
        number = number / 10;
        cout << "Number: " << number << "\n";
    }
    return is_key_pressed(257);
}

void shape(Picture& img, int cx, int cy, int r, int sides, Rgb c, bool filled, int thick) {
    double pi = 3.14159265;
    int prev_x = 0;
    int prev_y = 0;
    int i = 0;
    while (i <= sides) {
        double angle = -pi / 2 + 2 * pi * i / sides;
        int x = (int)(cx + r * cos(angle) + 0.5);
        int y = (int)(cy + r * sin(angle) + 0.5);
        if (i > 0) {
            if (filled) {
                triangle(img, cx, cy, prev_x, prev_y, x, y, c, true, thick);
            } else {
                line(img, prev_x, prev_y, x, y, c, thick);
            }
        }
        prev_x = x;
        prev_y = y;
        i++;
    }
}

void stretch(Picture& img, int new_w, int new_h) {
    if (new_w < 1) new_w = 1;
    if (new_h < 1) new_h = 1;
    if (new_w > 1000) new_w = 1000;
    if (new_h > 1000) new_h = 1000;
    old_img = img;
    int y = 0;
    while (y < new_h) {
        int x = 0;
        while (x < new_w) {
            int from_x = x * old_img.W / new_w;
            int from_y = y * old_img.H / new_h;
            int k = 0;
            while (k < 3) {
                img.pic[y][x][k] = old_img.pic[from_y][from_x][k];
                k++;
            }
            x++;
        }
        y++;
    }
    img.W = new_w;
    img.H = new_h;
}

void scale(Picture& img, int percent) {
    if (percent < 1) percent = 1;
    stretch(img, img.W * percent / 100, img.H * percent / 100);
}

char font_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
char font[36][16] = {
    "010101111101101",
    "110101110101110",
    "011100100100011",
    "110101101101110",
    "111100110100111",
    "111100110100100",
    "011100101101011",
    "101101111101101",
    "111010010010111",
    "001001001101010",
    "101101110101101",
    "100100100100111",
    "101111111101101",
    "110101101101101",
    "010101101101010",
    "110101110100100",
    "010101101110011",
    "110101110101101",
    "011100010001110",
    "111010010010010",
    "101101101101111",
    "101101101101010",
    "101101111111101",
    "101101010101101",
    "101101010010010",
    "111001010100111",
    "111101101101111",
    "010110010010111",
    "111001111100111",
    "111001111001111",
    "101101111001001",
    "111100111001111",
    "111100111101111",
    "111001001010010",
    "111101111101111",
    "111101111001111"
};

void text(Picture& img, int x, int y, const char words[], Rgb c, int size) {
    int i = 0;
    while (words[i] != '\0') {
        int k = 0;
        int found = -1;
        while (k < 36) {
            if (font_chars[k] == words[i]) {
                found = k;
            }
            k++;
        }
        if (found >= 0) {
            int row = 0;
            while (row < 5) {
                int col = 0;
                while (col < 3) {
                    if (font[found][row * 3 + col] == '1') {
                        int px = x + i * 4 * size + col * size;
                        int py = y + row * size;
                        rectangle(img, px, py, px + size - 1, py + size - 1, c, true, 1);
                    }
                    col++;
                }
                row++;
            }
        }
        i++;
    }
}
