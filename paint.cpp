
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

using namespace std;

Picture img;

// Filling the canvas
void fill_canvas(Picture& p, unsigned char r,
                 unsigned char g, unsigned char b) {

    int y = 0;

    while (y < p.H) {
        int x = 0;

        while (x < p.W) {

            p.pic[y][x][0] = r;
            p.pic[y][x][1] = g;
            p.pic[y][x][2] = b;

            x++;
        }

        y++;
    }
}

// Drawing a Rectangle
void rectangle(Picture& p, int x1, int y1,
               int x2, int y2,
               unsigned char r, unsigned char g,
               unsigned char b) {

    int minX = (x1 < x2) ? x1 : x2;
    int maxX = (x1 > x2) ? x1 : x2;
    int minY = (y1 < y2) ? y1 : y2;
    int maxY = (y1 > y2) ? y1 : y2;

    int y = minY;

    while (y <= maxY) {
        int x = minX;

        while (x <= maxX) {

            if (x >= 0 && x < p.W &&
                y >= 0 && y < p.H) {

                p.pic[y][x][0] = r;
                p.pic[y][x][1] = g;
                p.pic[y][x][2] = b;
            }

            x++;
        }

        y++;
    }
}

// Drawing a Circle
void circle(Picture& p, int cx, int cy, int radius,
            unsigned char r, unsigned char g,
            unsigned char b) {

    int y = cy - radius;

    while (y <= cy + radius) {

        int x = cx - radius;

        while (x <= cx + radius) {

            int dx = x - cx;
            int dy = y - cy;

            if (dx * dx + dy * dy <= radius * radius) {

                if (x >= 0 && x < p.W &&
                    y >= 0 && y < p.H) {

                    p.pic[y][x][0] = r;
                    p.pic[y][x][1] = g;
                    p.pic[y][x][2] = b;
                }
            }

            x++;
        }

        y++;
    }
}

// Drawing a Line
void line(Picture& p, int x1, int y1,
          int x2, int y2,
          unsigned char r, unsigned char g,
          unsigned char b) {

    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx);

    if (abs(dy) > steps) {
        steps = abs(dy);
    }

    int i = 0;

    while (i <= steps) {

        int x = x1;
        int y = y1;

        if (steps != 0) {
            x = x1 + dx * i / steps;
            y = y1 + dy * i / steps;
        }

        if (x >= 0 && x < p.W &&
            y >= 0 && y < p.H) {

            p.pic[y][x][0] = r;
            p.pic[y][x][1] = g;
            p.pic[y][x][2] = b;
        }

        i++;
    }
}

// Drawing a Triangle
void triangle(Picture& p, int x1, int y1,
              int x2, int y2,
              int x3, int y3,
              unsigned char r, unsigned char g,
              unsigned char b) {

    line(p, x1, y1, x2, y2, r, g, b);
    line(p, x2, y2, x3, y3, r, g, b);
    line(p, x3, y3, x1, y1, r, g, b);
}

// Drawing an Arc
void arc(Picture& p, int cx, int cy, int radius,
         unsigned char r, unsigned char g,
         unsigned char b) {

    double angle = 0;

    while (angle <= 3.14159) {

        int x = cx + radius * cos(angle);
        int y = cy - radius * sin(angle);

        if (x >= 0 && x < p.W &&
            y >= 0 && y < p.H) {

            p.pic[y][x][0] = r;
            p.pic[y][x][1] = g;
            p.pic[y][x][2] = b;
        }

        angle += 0.01;
    }
}

// STEP 3: IMAGE TRANSFORMATIONS

// Stretch image
void stretch(Picture& p, int newW, int newH) {

    if (newW <= 0 || newH <= 0 ||
        newW > 1000 || newH > 1000) return;

    static Picture temp;
    temp.W = newW;
    temp.H = newH;

    int y = 0;

    while (y < newH) {
        int x = 0;

        while (x < newW) {

            int oldX = x * p.W / newW;
            int oldY = y * p.H / newH;

            int c = 0;

            while (c < 3) {
                temp.pic[y][x][c] =
                    p.pic[oldY][oldX][c];
                c++;
            }

            x++;
        }

        y++;
    }

    p = temp;
}

// Scale image
void scale(Picture& p, double factor) {

    if (factor <= 0) return;

    int newW = (int)(p.W * factor);
    int newH = (int)(p.H * factor);

    stretch(p, newW, newH);
}

// Crop image
void crop(Picture& p, int startX, int startY,
          int newW, int newH) {

    if (startX < 0 || startY < 0 ||
        newW <= 0 || newH <= 0 ||
        startX + newW > p.W ||
        startY + newH > p.H) return;

    static Picture temp;

    temp.W = newW;
    temp.H = newH;

    int y = 0;

    while (y < newH) {
        int x = 0;

        while (x < newW) {

            int c = 0;

            while (c < 3) {
                temp.pic[y][x][c] =
                    p.pic[startY + y][startX + x][c];
                c++;
            }

            x++;
        }

        y++;
    }

    p = temp;
}

// Mirror image
void mirror(Picture& p, bool horizontal) {

    if (horizontal) {

        int y = 0;

        while (y < p.H) {

            int x = 0;

            while (x < p.W / 2) {

                int c = 0;

                while (c < 3) {

                    unsigned char temp = p.pic[y][x][c];

                    p.pic[y][x][c] =
                        p.pic[y][p.W - 1 - x][c];

                    p.pic[y][p.W - 1 - x][c] = temp;

                    c++;
                }

                x++;
            }

            y++;
        }

    } else {

        int top = 0;
        int bottom = p.H - 1;

        while (top < bottom) {

            int x = 0;

            while (x < p.W) {

                int c = 0;

                while (c < 3) {

                    unsigned char temp = p.pic[top][x][c];

                    p.pic[top][x][c] =
                        p.pic[bottom][x][c];

                    p.pic[bottom][x][c] = temp;

                    c++;
                }

                x++;
            }

            top++;
            bottom--;
        }
    }
}

// STEP 4: BORDERS AND FRAMES

// Drawing a Border
void border(Picture& p, int thickness,
            unsigned char r, unsigned char g,
            unsigned char b) {

    if (thickness <= 0) return;

    int y = 0;

    while (y < p.H) {

        int x = 0;

        while (x < p.W) {

            if (x < thickness ||
                x >= p.W - thickness ||
                y < thickness ||
                y >= p.H - thickness) {

                p.pic[y][x][0] = r;
                p.pic[y][x][1] = g;
                p.pic[y][x][2] = b;
            }

            x++;
        }

        y++;
    }
}

// Drawing a Frame
void frame(Picture& p, int thickness,
           unsigned char r, unsigned char g,
           unsigned char b) {

    if (thickness <= 0) return;

    int y = 0;

    while (y < p.H) {

        int x = 0;

        while (x < p.W) {

            bool outer = (
                x < thickness ||
                x >= p.W - thickness ||
                y < thickness ||
                y >= p.H - thickness
            );

            bool inner = (
                x >= thickness * 2 &&
                x < p.W - thickness * 2 &&
                y >= thickness * 2 &&
                y < p.H - thickness * 2
            );

            bool secondLine = (
                !outer &&
                !inner
            );

            if (outer || secondLine) {

                p.pic[y][x][0] = r;
                p.pic[y][x][1] = g;
                p.pic[y][x][2] = b;
            }

            x++;
        }

        y++;
    }
}

int main() {

    img.W = 400;
    img.H = 300;

    fill_canvas(img, 255, 255, 255);

    unsigned char brush_r = 0;
    unsigned char brush_g = 0;
    unsigned char brush_b = 0;

    // Drawing tool
    char tool = 'P';

    // Mouse starting position
    int start_x = 0;
    int start_y = 0;

    bool was_down = false;

    cout << "===== MY PAINT APPLICATION =====\n";

    cout << "1: Black | 2: Red | 3: Green\n";
    cout << "4: Blue | 5: Yellow | E: Eraser\n";

    cout << "P: Pencil | R: Rectangle | O: Circle\n";
    cout << "L: Line | T: Triangle | A: Arc\n";

    cout << "S: Scale | W: Stretch | X: Crop\n";
    cout << "M: Horizontal Mirror | V: Vertical Mirror\n";

    cout << "B: Border | F: Frame\n";

    cout << "C: Clear Canvas | Q: Quit\n";

    while (display(img, 60)) {

        // Quit
        if (is_key_pressed('Q')) {
            close_display();
        }

        // Clear canvas
        if (is_key_pressed('C')) {
            fill_canvas(img, 255, 255, 255);
        }

        // Select colours
        if (is_key_pressed('1')) {
            brush_r = 0;
            brush_g = 0;
            brush_b = 0;
        }

        if (is_key_pressed('2')) {
            brush_r = 220;
            brush_g = 30;
            brush_b = 30;
        }

        if (is_key_pressed('3')) {
            brush_r = 30;
            brush_g = 180;
            brush_b = 30;
        }

        if (is_key_pressed('4')) {
            brush_r = 30;
            brush_g = 100;
            brush_b = 220;
        }

        if (is_key_pressed('5')) {
            brush_r = 255;
            brush_g = 220;
            brush_b = 0;
        }

        if (is_key_pressed('E')) {
            brush_r = 255;
            brush_g = 255;
            brush_b = 255;
        }

        // Selection of drawing tools
        if (is_key_pressed('P')) tool = 'P';
        if (is_key_pressed('R')) tool = 'R';
        if (is_key_pressed('O')) tool = 'O';
        if (is_key_pressed('L')) tool = 'L';
        if (is_key_pressed('T')) tool = 'T';
        if (is_key_pressed('A')) tool = 'A';

        // Step 3 keyboard controls
        if (is_key_pressed('S')) scale(img, 1.5);
        if (is_key_pressed('W')) stretch(img, 300, 200);
        if (is_key_pressed('X')) crop(img, 20, 20, 200, 150);
        if (is_key_pressed('M')) mirror(img, true);
        if (is_key_pressed('V')) mirror(img, false);

        // Step 4 keyboard controls
        if (is_key_pressed('B')) {
            border(img, 10, 0, 0, 0);
        }

        if (is_key_pressed('F')) {
            frame(img, 5, 180, 30, 30);
        }

        // Mouse click for save starting position
        if (is_mouse_left_pressed()) {

            Position pos = get_mouse_pos();

            start_x = pos.x;
            start_y = pos.y;

            was_down = true;
        }

        // Pencil drawing
        if (tool == 'P' && is_mouse_left_down()) {

            Position pos = get_mouse_pos();

            int dy = -2;

            while (dy <= 2) {

                int dx = -2;

                while (dx <= 2) {

                    int px = pos.x + dx;
                    int py = pos.y + dy;

                    if (px >= 0 && px < img.W &&
                        py >= 0 && py < img.H) {

                        img.pic[py][px][0] = brush_r;
                        img.pic[py][px][1] = brush_g;
                        img.pic[py][px][2] = brush_b;
                    }

                    dx++;
                }

                dy++;
            }
        }

        // Drawing the shapes when mouse is released from the clicked position
        if (was_down && !is_mouse_left_down()) {

            Position pos = get_mouse_pos();

            int end_x = pos.x;
            int end_y = pos.y;

            if (tool == 'R') {
                rectangle(img, start_x, start_y,
                          end_x, end_y,
                          brush_r, brush_g, brush_b);
            }

            if (tool == 'O') {

                int dx = end_x - start_x;
                int dy = end_y - start_y;

                int radius = (int)sqrt(dx * dx + dy * dy);

                circle(img, start_x, start_y, radius,
                       brush_r, brush_g, brush_b);
            }

            if (tool == 'L') {
                line(img, start_x, start_y,
                     end_x, end_y,
                     brush_r, brush_g, brush_b);
            }

            if (tool == 'T') {
                triangle(img, start_x, start_y,
                         end_x, start_y,
                         (start_x + end_x) / 2, end_y,
                         brush_r, brush_g, brush_b);
            }

            if (tool == 'A') {

                int dx = end_x - start_x;
                int dy = end_y - start_y;

                int radius = (int)sqrt(dx * dx + dy * dy);

                arc(img, start_x, start_y, radius,
                    brush_r, brush_g, brush_b);
            }

            was_down = false;
        }
    }

    close_display();

    return 0;
}
