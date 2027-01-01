// Name: Ahmad Masood Mirza    Roll No: bscs26020
#include <iostream>
#include "picture.h"
#include "helper.h"
#include "tools.h"
using namespace std;

Picture img;
Picture undo_img;
Picture base_img;

int mode = 0;
char asking = 'Z';
int typed = 0;
int new_w = 0;
int sides = 5;
char tool = 'P';
char words[60];
int word_len = 0;
int text_x = 0;
int text_y = 0;

Rgb palette[8] = {
    {0, 0, 0},
    {255, 255, 255},
    {255, 0, 0},
    {0, 200, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 128, 0},
    {160, 32, 240}
};

void blank_canvas(Picture& p, int w, int h) {
    p.W = w;
    p.H = h;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            p.pic[y][x][0] = 255;
            p.pic[y][x][1] = 255;
            p.pic[y][x][2] = 255;
        }
    }
}

void print_controls() {
    cout << "===== PAINT CONTROLS =====\n";
    cout << "Mouse: hold left button and drag to draw\n";
    cout << "Tools:   P pen | L line | R rectangle | C circle | T triangle | N shape | E text | A arc (opens the way you drag)\n";
    cout << "Colours: 1 black 2 white 3 red 4 green 5 blue 6 yellow 7 orange 8 purple\n";
    cout << "F: toggle filled | Up/Down arrows: thickness\n";
    cout << "Filters: G grey | X red only | H brighter | D darker\n";
    cout << "Edges:   B border | M frame\n";
    cout << "Flip:    V left-right | Y up-down\n";
    cout << "K: crop tool (drag a box, release to crop)\n";
    cout << "Z: scale (type a percent, then Enter) | W: stretch (type width, Enter, then height, Enter)\n";
    cout << "N: choose how many sides the shape has (type a number, then Enter) | Esc: cancel typing\n";
    cout << "O: open input.bmp | S: save output.bmp\n";
    cout << "U: undo | Q: quit\n";
}

void draw_tool(char tool, int sx, int sy, int mx, int my, Rgb c, bool filled, int thick) {
    int d2 = (mx - sx) * (mx - sx) + (my - sy) * (my - sy);
    int r = 0;
    while ((r + 1) * (r + 1) <= d2) {
        r++;
    }
    if (tool == 'L') {
        line(img, sx, sy, mx, my, c, thick);
    } else if (tool == 'R') {
        rectangle(img, sx, sy, mx, my, c, filled, thick);
    } else if (tool == 'C') {
        circle(img, sx, sy, r, c, filled, thick);
    } else if (tool == 'T') {
        triangle(img, (sx + mx) / 2, sy, sx, my, mx, my, c, filled, thick);
    } else if (tool == 'A') {
        int dx = mx - sx;
        int dy = my - sy;
        int part = 3;
        if (absolute(dy) >= absolute(dx)) {
            part = 1;
            if (dy < 0) part = 0;
        } else {
            if (dx < 0) part = 2;
        }
        arc(img, sx, sy, r, part, c, thick);
    } else if (tool == 'N') {
        shape(img, sx, sy, r, sides, c, filled, thick);
    } else if (tool == 'K') {
        rectangle(img, sx, sy, mx, my, palette[2], false, 1);
    }
}

int main() {
    blank_canvas(img, 800, 600);

    Rgb color = palette[0];
    bool filled = false;
    int thick = 3;
    bool drawing = false;
    int sx = 0, sy = 0;
    int lx = 0, ly = 0;

    print_controls();

    while (display(img, 60)) {
        if (mode == 1) {
            if (read_number(typed)) {
                if (asking == 'Z') {
                    undo_img = img;
                    scale(img, typed);
                    mode = 0;
                } else if (asking == 'W') {
                    new_w = typed;
                    typed = 0;
                    asking = 'H';
                    cout << "Type the new height, then press Enter\n";
                } else if (asking == 'H') {
                    undo_img = img;
                    stretch(img, new_w, typed);
                    mode = 0;
                } else if (asking == 'N') {
                    if (typed < 3) typed = 3;
                    sides = typed;
                    tool = 'N';
                    cout << "Shape sides: " << sides << "\n";
                    mode = 0;
                }
            }
            if (is_key_pressed(256)) {
                mode = 0;
            }
            continue;
        }

        if (mode == 2) {
            int k = 0;
            while (k < 26) {
                if (is_key_pressed('A' + k) && word_len < 58) {
                    words[word_len] = 'A' + k;
                    word_len++;
                    words[word_len] = '\0';
                }
                k++;
            }
            k = 0;
            while (k < 10) {
                if (is_key_pressed('0' + k) && word_len < 58) {
                    words[word_len] = '0' + k;
                    word_len++;
                    words[word_len] = '\0';
                }
                k++;
            }
            if (is_key_pressed(32) && word_len < 58) {
                words[word_len] = ' ';
                word_len++;
                words[word_len] = '\0';
            }
            if (is_key_pressed(259) && word_len > 0) {
                word_len--;
                words[word_len] = '\0';
            }
            img = base_img;
            text(img, text_x, text_y, words, color, thick);
            if (is_key_pressed(257)) {
                mode = 0;
            }
            if (is_key_pressed(256)) {
                img = base_img;
                mode = 0;
            }
            continue;
        }

        char tools[] = { 'P', 'L', 'R', 'C', 'T', 'A', 'K', 'E' };
        for (int i = 0; i < 8; i++) {
            if (is_key_pressed(tools[i])) {
                tool = tools[i];
                cout << "Tool: " << tool << "\n";
            }
        }

        for (int i = 0; i < 8; i++) {
            if (is_key_pressed('1' + i)) {
                color = palette[i];
            }
        }

        if (is_key_pressed('F')) {
            filled = !filled;
            if (filled) {
                cout << "Filled: on\n";
            } else {
                cout << "Filled: off\n";
            }
        }
        if (is_key_pressed(265) && thick < 50) {
            thick++;
            cout << "Thickness: " << thick << "\n";
        }
        if (is_key_pressed(264) && thick > 1) {
            thick--;
            cout << "Thickness: " << thick << "\n";
        }

        if (is_key_pressed('Z')) {
            mode = 1;
            asking = 'Z';
            typed = 0;
            cout << "Type the scale percent (100 = same size), then press Enter\n";
        }
        if (is_key_pressed('W')) {
            mode = 1;
            asking = 'W';
            typed = 0;
            cout << "Type the new width, then press Enter\n";
        }
        if (is_key_pressed('N')) {
            mode = 1;
            asking = 'N';
            typed = 0;
            cout << "Type the number of sides (3 or more), then press Enter\n";
        }

        if (is_key_pressed('U')) {
            img = undo_img;
        }
        if (is_key_pressed('G')) { undo_img = img; grey(img); }
        if (is_key_pressed('X')) { undo_img = img; red(img); }
        if (is_key_pressed('H')) { undo_img = img; tint(img, 30, 30, 30); }
        if (is_key_pressed('D')) { undo_img = img; tint(img, -30, -30, -30); }
        if (is_key_pressed('B')) { undo_img = img; border(img, thick * 3, color); }
        if (is_key_pressed('M')) { undo_img = img; frame(img, 20, thick, color); }
        if (is_key_pressed('V')) { undo_img = img; mirror(img, true); }
        if (is_key_pressed('Y')) { undo_img = img; mirror(img, false); }
        if (is_key_pressed('S')) {
            if (save_bmp(img, "output.bmp")) cout << "Saved output.bmp\n";
        }
        if (is_key_pressed('O')) {
            undo_img = img;
            if (load_bmp(img, "input.bmp")) cout << "Loaded input.bmp\n";
        }

        Position m = get_mouse_pos();
        if (is_mouse_left_pressed() && tool == 'E') {
            undo_img = img;
            base_img = img;
            text_x = m.x;
            text_y = m.y;
            word_len = 0;
            words[0] = '\0';
            mode = 2;
            cout << "Type your text (letters, digits, space, Backspace), then press Enter\n";
        } else if (is_mouse_left_pressed()) {
            undo_img = img;
            base_img = img;
            drawing = true;
            sx = m.x; sy = m.y;
            lx = m.x; ly = m.y;
        }
        if (drawing) {
            if (tool == 'P') {
                line(img, lx, ly, m.x, m.y, color, thick);
                lx = m.x; ly = m.y;
            } else {
                img = base_img;
                draw_tool(tool, sx, sy, m.x, m.y, color, filled, thick);
            }
            if (!is_mouse_left_down()) {
                drawing = false;
                if (tool == 'K') {
                    img = base_img;
                    crop(img, sx, sy, m.x, m.y);
                }
            }
        }

        if (is_key_pressed('Q')) {
            close_display();
        }
    }
    return 0;
}
