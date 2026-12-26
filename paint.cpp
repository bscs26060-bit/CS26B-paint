// Roll number: 26060
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

Picture img;
Picture temp;

void set_pixel(Picture &p, int x, int y, int r, int g, int b) {
    if (x >= 0 && x < p.W && y >= 0 && y < p.H) {
        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;
        p.pic[y][x][0] = r;
        p.pic[y][x][1] = g;
        p.pic[y][x][2] = b;
    }
}

void clear_canvas(Picture &p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][0] = 255;
            p.pic[y][x][1] = 255;
            p.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }
}

int read_number(const char prompt[]) {
    int num;
    cout << prompt;
    while (!(cin >> num)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Try again: ";
    }
    return num;
}

void grey(Picture &p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int avg = (p.pic[y][x][0] + p.pic[y][x][1] + p.pic[y][x][2]) / 3;
            p.pic[y][x][0] = avg;
            p.pic[y][x][1] = avg;
            p.pic[y][x][2] = avg;
            x++;
        }
        y++;
    }
}

void red(Picture &p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][1] = 0;
            p.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

void tint(Picture &p, int tr, int tg, int tb) 
{
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int nr = (p.pic[y][x][0] + tr) / 2;
            int ng = (p.pic[y][x][1] + tg) / 2;
            int nb = (p.pic[y][x][2] + tb) / 2;
            set_pixel(p, x, y, nr, ng, nb);
            x++;
        }
        y++;
    }
}
    void line(Picture &p, int x1, int y1, int x2, int y2, int r, int g, int b) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx);
    if (abs(dy) > steps) steps = abs(dy);
    if (steps == 0) {
        set_pixel(p, x1, y1, r, g, b);
        return;
    }
    float xInc = dx / (float)steps;
    float yInc = dy / (float)steps;
    float x = x1;
    float y = y1;
    int i = 0;
    while (i <= steps) {
        set_pixel(p, (int)(x + 0.5f), (int)(y + 0.5f), r, g, b);
        x = x + xInc;
        y = y + yInc;
        i++;
    }
    }

    void rectangle(Picture &p, int x1, int y1, int x2, int y2, int r, int g, int b)
    {
    line(p, x1, y1, x2, y1, r, g, b);
    line(p, x2, y1, x2, y2, r, g, b);
    line(p, x2, y2, x1, y2, r, g, b);
    line(p, x1, y2, x1, y1, r, g, b);
    }

    void circle(Picture &p, int cx, int cy, int rad, int r, int g, int b)
    {
    float angle = 0;
    while (angle < 6.28318f) {
        int x = cx + (int)(rad * cos(angle));
        int y = cy + (int)(rad * sin(angle));
        set_pixel(p, x, y, r, g, b);
        angle = angle + 0.01f;
    }
    }

int main() {
    img.W = 400;
    img.H = 300;

    int red = 0;
    int green = 0;
    int blue = 0;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] =255;
            img.pic[y][x][1] =255;
            img.pic[y][x][2] =255;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    cout << "Press 1 for Black" << endl;
    cout << "Press 2 for Red" << endl;
    cout << "Press 3 for Blue" << endl;
    cout << "Press C to clear canvas" << endl;

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

         if (is_key_pressed('1')) {
            red = 0;
            green = 0;
            blue = 0;
        }
         if (is_key_pressed('2')) {
            red = 255;
            green = 0;
            blue = 0;
        }
         if (is_key_pressed('3')) {
            red = 0;
            green = 0;
            blue = 255;
        }
         if (is_key_pressed('C')) {
            int y = 0;
            while (y < img.H) {
                int x = 0;
                while (x < img.W) {
                    img.pic[y][x][0] = 255;
                    img.pic[y][x][1] = 255;
                    img.pic[y][x][2] = 255;
                    x++;
                }
                y++;
            }
        }
        if (is_key_pressed('G')) {
            grey(img);
            cout << "Applied grey filter" << endl;
        }
        if (is_key_pressed('R')) 
       {
         ::red(img);
         cout << "Applied red filter" << endl;
       }
        if (is_key_pressed('T')) {
            int tr = read_number("Enter tint Red (0-255): ");
            int tg = read_number("Enter tint Green (0-255): ");
            int tb = read_number("Enter tint Blue (0-255): ");
            tint(img, tr, tg, tb);
            cout << "Applied tint" << endl;
        }
        if (is_key_pressed('L')) {
            int x1 = read_number("Line x1: ");
            int y1 = read_number("Line y1: ");
            int x2 = read_number("Line x2: ");
            int y2 = read_number("Line y2: ");
            line(img, x1, y1, x2, y2, red, green, blue);
        }
        if (is_key_pressed('E'))
        {
            int x1 = read_number("Rect x1: ");
            int y1 = read_number("Rect y1: ");
            int x2 = read_number("Rect x2: ");
            int y2 = read_number("Rect y2: ");
            rectangle(img, x1, y1, x2, y2, red, green, blue);
        }
        if (is_key_pressed('O')) 
        {
            int cx = read_number("Circle cx: ");
            int cy = read_number("Circle cy: ");
            int rad = read_number("Circle radius: ");
            circle(img, cx, cy, rad, red, green, blue);
        }
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) 
        {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y<< " after " << get_time() << " seconds"<<endl;
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) 
        {
            Position pos = get_mouse_pos();
            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) 
                    {
                        img.pic[py][px][0] = red;
                        img.pic[py][px][1] = green;
                        img.pic[py][px][2] = blue;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/