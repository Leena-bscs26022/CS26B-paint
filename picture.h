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
/*
shape
rectangle
circle
triangle
arc
line
read_number
*/


#endif // PICTURE_H