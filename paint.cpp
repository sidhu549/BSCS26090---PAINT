#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; 
void fill_canvas(Picture& p, unsigned char r, unsigned char g, unsigned char b) {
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

int main() {
    img.W = 400;
    img.H = 300;

    
  fill_canvas(img, 255, 255, 255);

    
  unsigned char brush_r = 0;
unsigned char brush_g = 0;
unsigned char brush_b = 0;

    cout << "Hold left mouse: paint | Click: print position\n";
    cout << "Colors -> 1: Black | 2: Red | 3: Green | 4: Blue | 5: Yellow | E: Eraser\n";
    cout << "C: Clear canvas | Q: Quit\n";

    while (display(img, 60)) {
       
        if (is_key_pressed('Q')) {
            close_display();  
        }

        
        if (is_key_pressed('C')) {
            fill_canvas(img, 255, 255, 255);
            cout << "Canvas cleared\n";
        }

    
        if (is_key_pressed('1')) {
            brush_r = 0; brush_g = 0; brush_b = 0;
            cout << "Brush color: Black\n";
        }
        if (is_key_pressed('2')) {
            brush_r = 220; brush_g = 30; brush_b = 30;
            cout << "Brush color: Red\n";
        }
        if (is_key_pressed('3')) {
            brush_r = 30; brush_g = 180; brush_b = 30;
            cout << "Brush color: Green\n";
        }
        if (is_key_pressed('4')) {
            brush_r = 30; brush_g = 100; brush_b = 220;
            cout << "Brush color: Blue\n";
        }
        if (is_key_pressed('5')) {
            brush_r = 255; brush_g = 220; brush_b = 0;
            cout << "Brush color: Yellow\n";
        }
        if (is_key_pressed('E')) {
            brush_r = 255; brush_g = 255; brush_b = 255;
            cout << "Brush color: Eraser (White)\n";
        }

       
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                 << " after " << get_time() << " seconds\n";
        }

        
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

           
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = brush_r;
                        img.pic[py][px][1] = brush_g;
                        img.pic[py][px][2] = brush_b;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}
