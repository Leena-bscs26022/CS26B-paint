//Leena - BSCS26022

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture image; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main() {
    if (!load_bmp(image, "input.bmp")) {
        cout << "Could not load BMP image!" << endl;
        return 0;
    }

    cout << "BMP loaded successfully!" << endl;
    cout << endl;
    cout << "-------------------------" << endl;
    cout << "MY PAINT APPLICATION" << endl;
    cout << "-------------------------" << endl;
    cout << endl;
    cout << "IMAGE EDITING OPTIONS" << endl;
    cout << endl;
    cout << "G - Grey" << endl;
    cout << "R - Red Effect" << endl;
    cout << "T - Tint" << endl;
    cout << "M - Mirror" << endl;
    cout << "B - Add Border" << endl;
    cout << "F - Add Frame" << endl;
    cout << "S - Stretch Image" << endl;
    cout << "K - Scale Image" << endl;
    cout << "C - Crop Image" << endl;
    cout << "X - Add Text" << endl;
    cout << endl;
    cout << "Q - Quit Application" << endl;
    cout << endl;




    int choice;
    while (display(image, 60)) {

        if (is_key_pressed('M')) {
            cout << "Mirror: Press 1 for horizontal, 2 for vertical: ";
            cin >> choice;

            if (choice == 1 || choice == 2) {
                mirror(image, choice);
            }
            else {
                cout << "Invalid choice!!";
            }
        }

        if (is_key_pressed('F')) {
            cout << "Frame: Press 1 for design 1, 2 for design 2: ";
            cin >> choice;

            if (choice == 1 || choice == 2) {
                frame(image, choice);
            }
            else {
                cout << "Invalid choice!!";
            }
        }

        if (is_key_pressed('G')) {
            grey(image);
        }

        if (is_key_pressed('R')) {
            red(image);
        }

        if (is_key_pressed('T')) {
            int r, g, b;

            cout << "Enter red value: ";
            cin >> r;

            cout << "Enter green value: ";
            cin >> g;

            cout << "Enter blue value: ";
            cin >> b;

            tint(image, r, g, b);
        }

        if (is_key_pressed('B')) {
            int thickness, r, g, b;

            cout << "Enter border thickness: ";
            cin >> thickness;

            cout << "Enter red value: ";
            cin >> r;

            cout << "Enter green value: ";
            cin >> g;

            cout << "Enter blue value: ";
            cin >> b;

            border(image, thickness, r, g, b);
        }

        if (is_key_pressed('S')) {
            int newW, newH;

            cout << "Enter new width: ";
            cin >> newW;

            cout << "Enter new height: ";
            cin >> newH;

            stretch(image, newW, newH);
        }

        if (is_key_pressed('K')) {
            int newW;

            cout << "Enter new width: ";
            cin >> newW;

            scale(image, newW);
        }

        if (is_key_pressed('C')) {
            int newW, newH;
            int x, y;

            cout << "Enter new starting x: ";
            cin >> x;

            cout << "Enter new starting y: ";
            cin >> y;

            cout << "Enter new width: ";
            cin >> newW;

            cout << "Enter new height: ";
            cin >> newH;

            crop(image, x, y, newW, newH);
        }
        
        if (is_key_pressed('X')) {
            char msg[100];
            int x, y;

            cout << "Enter text: ";
            cin >> msg;

            cout << "Enter new starting x: ";
            cin >> x;

            cout << "Enter new starting : ";
            cin >> y;

            text(image, x, y, msg);
        }





        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < image.W && py >= 0 && py < image.H) {
                        image.pic[py][px][0] = 255;
                        image.pic[py][px][1] = 255;
                        image.pic[py][px][2] = 0;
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
g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

cd ~/Downloads/CS26B-paint

./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/