//Leena - BSCS26022

#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Required function names (students choose parameters)


// Must implement the following functions. Use your own judgement for deciding arguments and or return type 

void grey(Picture& image);
void red(Picture& image);
void tint(Picture& image, int r, int g, int b);
void mirror(Picture& image, int direction);
void border(Picture& image, int thickness, int r, int g, int b);
void frame(Picture& image, int design);
void stretch(Picture& image, int newW, int newH);
bool load_bmp(Picture& image, const char filename[]);
void scale(Picture& image, int newW);
void crop(Picture& image, int x, int y, int newW, int newH);
void text(Picture& image, int x, int y, char message[]);
void line(Picture& image, int x1, int y1, int x2, int y2, int r, int g, int b);
void rectangle(Picture& image, int x1, int y1, int x2, int y2, int r, int g, int b);
void circle(Picture& image, int x, int y, int radius, int r, int g, int b);
void triangle(Picture& image, int x1, int y1, int x2, int y2, int x3, int y3, int r, int g, int b);
void arc(Picture& image, int x, int y, int radius, int startAngle, int endAngle, int r, int g, int b);
void shape(Picture& image, int type, int x1, int y1, int x2, int y2, int r, int g, int b);
int read_number(const char prompt[]);

#endif // PICTURE_H



/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm

cd ~/Downloads/CS26B-paint
./paint_app.exe
*/
