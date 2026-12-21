
//Leena - BSCS26022

#include "picture.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
using namespace std;


// GREY

void grey(Picture& image) {

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            int avg = (image.pic[y][x][0] +
                image.pic[y][x][1] +
                image.pic[y][x][2]) / 3;

            image.pic[y][x][0] = avg;
            image.pic[y][x][1] = avg;
            image.pic[y][x][2] = avg;

            x = x + 1;
        }

        y = y + 1;
    }
}


// RED

void red(Picture& image) {

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            image.pic[y][x][1] = 0;
            image.pic[y][x][2] = 0;

            x = x + 1;
        }

        y = y + 1;
    }
}


// TINT

void tint(Picture& image, int r, int g, int b) {

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            int nr = image.pic[y][x][0] + r;
            int ng = image.pic[y][x][1] + g;
            int nb = image.pic[y][x][2] + b;

            if (nr > 255) nr = 255;
            if (ng > 255) ng = 255;
            if (nb > 255) nb = 255;

            if (nr < 0) nr = 0;
            if (ng < 0) ng = 0;
            if (nb < 0) nb = 0;

            image.pic[y][x][0] = nr;
            image.pic[y][x][1] = ng;
            image.pic[y][x][2] = nb;

            x = x + 1;
        }

        y = y + 1;
    }
}


// MIRROR

void mirror(Picture& image, int direction) {

    int y = 0;

    if (direction == 1) {

        while (y < image.H) {

            int x = 0;

            while (x < image.W / 2) {

                int c = image.pic[y][x][0];
                image.pic[y][x][0] = image.pic[y][image.W - 1 - x][0];
                image.pic[y][image.W - 1 - x][0] = c;

                c = image.pic[y][x][1];
                image.pic[y][x][1] = image.pic[y][image.W - 1 - x][1];
                image.pic[y][image.W - 1 - x][1] = c;

                c = image.pic[y][x][2];
                image.pic[y][x][2] = image.pic[y][image.W - 1 - x][2];
                image.pic[y][image.W - 1 - x][2] = c;

                x = x + 1;
            }

            y = y + 1;
        }
    }

    else if (direction == 2) {

        while (y < image.H / 2) {

            int x = 0;

            while (x < image.W) {

                int c = image.pic[y][x][0];
                image.pic[y][x][0] = image.pic[image.H - 1 - y][x][0];
                image.pic[image.H - 1 - y][x][0] = c;

                c = image.pic[y][x][1];
                image.pic[y][x][1] = image.pic[image.H - 1 - y][x][1];
                image.pic[image.H - 1 - y][x][1] = c;

                c = image.pic[y][x][2];
                image.pic[y][x][2] = image.pic[image.H - 1 - y][x][2];
                image.pic[image.H - 1 - y][x][2] = c;

                x = x + 1;
            }

            y = y + 1;
        }
    }
}


// BORDER

void border(Picture& image, int thickness, int r, int g, int b) {

    if (thickness < 0) return;

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            if (x < thickness ||
                x >= image.W - thickness ||
                y < thickness ||
                y >= image.H - thickness) {

                image.pic[y][x][0] = r;
                image.pic[y][x][1] = g;
                image.pic[y][x][2] = b;
            }

            x = x + 1;
        }

        y = y + 1;
    }
}


// FRAME

void frame(Picture& image, int design) {

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            if (x < 15 || x >= image.W - 15 ||
                y < 15 || y >= image.H - 15) {

                if (design == 1) {
                    image.pic[y][x][0] = 30;
                    image.pic[y][x][1] = 30;
                    image.pic[y][x][2] = 30;
                }

                else {
                    image.pic[y][x][0] = 230;
                    image.pic[y][x][1] = 230;
                    image.pic[y][x][2] = 230;
                }
            }

            else if (x < 25 || x >= image.W - 25 ||
                y < 25 || y >= image.H - 25) {

                if (design == 1) {
                    image.pic[y][x][0] = 220;
                    image.pic[y][x][1] = 220;
                    image.pic[y][x][2] = 220;
                }

                else {
                    image.pic[y][x][0] = 40;
                    image.pic[y][x][1] = 40;
                    image.pic[y][x][2] = 40;
                }
            }

            x = x + 1;
        }

        y = y + 1;
    }
}


// STRETCH

void stretch(Picture& image, int newW, int newH) {

    if (newW <= 0 || newH <= 0 ||
        newW > 1000 || newH > 1000) {
        return;
    }

    static unsigned char temp[1000][1000][3];

    int y = 0;

    while (y < newH) {

        int x = 0;

        while (x < newW) {

            int oldX = x * image.W / newW;
            int oldY = y * image.H / newH;

            int c = 0;

            while (c < 3) {

                temp[y][x][c] = image.pic[oldY][oldX][c];

                c = c + 1;
            }

            x = x + 1;
        }

        y = y + 1;
    }

    image.W = newW;
    image.H = newH;

    y = 0;

    while (y < newH) {

        int x = 0;

        while (x < newW) {

            int c = 0;

            while (c < 3) {

                image.pic[y][x][c] = temp[y][x][c];

                c = c + 1;
            }

            x = x + 1;
        }

        y = y + 1;
    }
}


// LOAD BMP

bool load_bmp(Picture& image, const char filename[]) {

    ifstream inFile(filename, ios::binary);

    if (!inFile) {
        return false;
    }

    unsigned char header[54];

    inFile.read((char*)header, 54);

    if (!inFile || header[0] != 'B' || header[1] != 'M') {
        return false;
    }

    int offset = header[10] |
        (header[11] << 8) |
        (header[12] << 16) |
        (header[13] << 24);

    int width = header[18] |
        (header[19] << 8) |
        (header[20] << 16) |
        (header[21] << 24);

    int height = header[22] |
        (header[23] << 8) |
        (header[24] << 16) |
        (header[25] << 24);

    int bits = header[28] | (header[29] << 8);

    int compression = header[30] |
        (header[31] << 8) |
        (header[32] << 16) |
        (header[33] << 24);

    if (width <= 0 || height == 0 ||
        width > 1000 || abs(height) > 1000 ||
        bits != 24 || compression != 0) {
        return false;
    }

    bool bottomUp = true;

    if (height < 0) {
        bottomUp = false;
        height = -height;
    }

    image.W = width;
    image.H = height;

    int padding = (4 - (width * 3) % 4) % 4;

    inFile.seekg(offset, ios::beg);

    unsigned char row[3000];

    int fileY = 0;

    while (fileY < height) {

        inFile.read((char*)row, width * 3 + padding);

        if (!inFile) {
            return false;
        }

        int y = fileY;

        if (bottomUp) {
            y = height - 1 - fileY;
        }

        int x = 0;

        while (x < width) {

            image.pic[y][x][0] = row[x * 3 + 2];
            image.pic[y][x][1] = row[x * 3 + 1];
            image.pic[y][x][2] = row[x * 3];

            x = x + 1;
        }

        fileY = fileY + 1;
    }

    return true;
}


// SCALE

void scale(Picture& image, int newW) {

    if (newW <= 0 || newW > 1000 || image.W <= 0) {
        return;
    }

    int newH = image.H * newW / image.W;

    if (newH <= 0 || newH > 1000) {
        return;
    }

    stretch(image, newW, newH);
}


// CROP

void crop(Picture& image, int x, int y, int newW, int newH) {

    if (newW <= 0 || newH <= 0) {
        return;
    }

    if (x < 0 || y < 0 ||
        x + newW > image.W || y + newH > image.H) {
        return;
    }

    static unsigned char temp[1000][1000][3];

    int j = 0;

    while (j < newH) {

        int i = 0;

        while (i < newW) {

            int c = 0;

            while (c < 3) {

                temp[j][i][c] = image.pic[y + j][x + i][c];

                c = c + 1;
            }

            i = i + 1;
        }

        j = j + 1;
    }

    image.W = newW;
    image.H = newH;

    j = 0;

    while (j < newH) {

        int i = 0;

        while (i < newW) {

            int c = 0;

            while (c < 3) {

                image.pic[j][i][c] = temp[j][i][c];

                c = c + 1;
            }

            i = i + 1;
        }

        j = j + 1;
    }
}


// TEXT

void text(Picture& image, int x, int y, char message[]) {

    const char* letters[26][7] = {

        {"01110","10001","10001","11111","10001","10001","10001"},
        {"11110","10001","10001","11110","10001","10001","11110"},
        {"01111","10000","10000","10000","10000","10000","01111"},
        {"11110","10001","10001","10001","10001","10001","11110"},
        {"11111","10000","10000","11110","10000","10000","11111"},
        {"11111","10000","10000","11110","10000","10000","10000"},
        {"01111","10000","10000","10111","10001","10001","01111"},
        {"10001","10001","10001","11111","10001","10001","10001"},
        {"11111","00100","00100","00100","00100","00100","11111"},
        {"00111","00010","00010","00010","10010","10010","01100"},
        {"10001","10010","10100","11000","10100","10010","10001"},
        {"10000","10000","10000","10000","10000","10000","11111"},
        {"10001","11011","10101","10101","10001","10001","10001"},
        {"10001","11001","10101","10011","10001","10001","10001"},
        {"01110","10001","10001","10001","10001","10001","01110"},
        {"11110","10001","10001","11110","10000","10000","10000"},
        {"01110","10001","10001","10001","10101","10010","01101"},
        {"11110","10001","10001","11110","10100","10010","10001"},
        {"01111","10000","10000","01110","00001","00001","11110"},
        {"11111","00100","00100","00100","00100","00100","00100"},
        {"10001","10001","10001","10001","10001","10001","01110"},
        {"10001","10001","10001","10001","10001","01010","00100"},
        {"10001","10001","10001","10101","10101","10101","01010"},
        {"10001","10001","01010","00100","01010","10001","10001"},
        {"10001","10001","01010","00100","00100","00100","00100"},
        {"11111","00001","00010","00100","01000","10000","11111"}
    };

    const char* numbers[10][7] = {

        {"01110","10001","10011","10101","11001","10001","01110"},
        {"00100","01100","00100","00100","00100","00100","01110"},
        {"01110","10001","00001","00010","00100","01000","11111"},
        {"11110","00001","00001","01110","00001","00001","11110"},
        {"00010","00110","01010","10010","11111","00010","00010"},
        {"11111","10000","10000","11110","00001","00001","11110"},
        {"01110","10000","10000","11110","10001","10001","01110"},
        {"11111","00001","00010","00100","01000","01000","01000"},
        {"01110","10001","10001","01110","10001","10001","01110"},
        {"01110","10001","10001","01111","00001","00001","01110"}
    };

    int pos = 0;

    while (message[pos] != '\0') {

        char ch = message[pos];

        if (ch >= 'a' && ch <= 'z') {
            ch = ch - 32;
        }

        const char** glyph = nullptr;

        if (ch >= 'A' && ch <= 'Z') {
            glyph = letters[ch - 'A'];
        }
        else if (ch >= '0' && ch <= '9') {
            glyph = numbers[ch - '0'];
        }

        else {

            static const char* blank[7] = {
                "00000","00000","00000","00000",
                "00000","00000","00000"
            };

            static const char* symbols[32][7] = {

                {"00000","00000","00000","00000","00000","00100","00100"}, // !
                {"01010","01010","01010","00000","00000","00000","00000"}, // "
                {"01010","11111","01010","01010","11111","01010","00000"}, // #
                {"00100","01111","10100","01110","00101","11110","00100"}, // $
                {"11000","11001","00010","00100","01000","10011","00011"}, // %
                {"01100","10010","10100","01000","10101","10010","01101"}, // &
                {"00100","00100","01000","00000","00000","00000","00000"}, // '
                {"00010","00100","01000","01000","01000","00100","00010"}, // (
                {"01000","00100","00010","00010","00010","00100","01000"}, // )
                {"00000","10101","01110","11111","01110","10101","00000"}, // *
                {"00000","00100","00100","11111","00100","00100","00000"}, // +
                {"00000","00000","00000","00000","00100","00100","01000"}, // ,
                {"00000","00000","00000","11111","00000","00000","00000"}, // -
                {"00000","00000","00000","00000","00000","00110","00110"}, // .
                {"00001","00010","00100","01000","10000","00000","00000"}, // /
                {"00000","00000","11111","00000","11111","00000","00000"}, // =
                {"00100","01000","10000","01000","00100","00000","00100"}, // ?
                {"01110","10001","10111","10101","10111","10000","01111"}, // @
                {"00000","00000","00100","00000","00100","00000","00000"}, // :
                {"00000","00100","00000","00000","00100","00100","01000"}, // ;
                {"00010","00100","01000","10000","01000","00100","00010"}, // [
                {"10000","01000","00100","00010","00100","01000","10000"}, // backslash
                {"01000","00100","00010","00010","00010","00100","01000"}, // ]
                {"00100","01010","10001","00000","00000","00000","00000"}, // ^
                {"00000","00000","00000","00000","00000","00000","11111"}, // _
                {"01000","00100","00100","00010","00000","00000","00000"}, // `
                {"00000","01110","00001","01111","10001","10011","01101"}, // {
                {"00100","00100","00100","00100","00100","00100","00100"}, // |
                {"11000","00100","00100","11110","00100","00100","11000"}, // }
                {"00000","00000","00000","01001","10110","00000","00000"}, // ~
                {"00000","00000","00000","00000","00000","00000","00000"}, // unused
                {"00000","00000","00000","00000","00000","00000","00000"}  // unused
            };

            int index = -1;

            if (ch == '!') index = 0;
            else if (ch == '"') index = 1;
            else if (ch == '#') index = 2;
            else if (ch == '$') index = 3;
            else if (ch == '%') index = 4;
            else if (ch == '&') index = 5;
            else if (ch == '\'') index = 6;
            else if (ch == '(') index = 7;
            else if (ch == ')') index = 8;
            else if (ch == '*') index = 9;
            else if (ch == '+') index = 10;
            else if (ch == ',') index = 11;
            else if (ch == '-') index = 12;
            else if (ch == '.') index = 13;
            else if (ch == '/') index = 14;
            else if (ch == '=') index = 15;
            else if (ch == '?') index = 16;
            else if (ch == '@') index = 17;
            else if (ch == ':') index = 18;
            else if (ch == ';') index = 19;
            else if (ch == '[') index = 20;
            else if (ch == '\\') index = 21;
            else if (ch == ']') index = 22;
            else if (ch == '^') index = 23;
            else if (ch == '_') index = 24;
            else if (ch == '`') index = 25;
            else if (ch == '{') index = 26;
            else if (ch == '|') index = 27;
            else if (ch == '}') index = 28;
            else if (ch == '~') index = 29;

            if (ch == ' ') {
                glyph = blank;
            }
            else if (index >= 0) {
                glyph = symbols[index];
            }
            else {
                glyph = blank;
            }
        }

        int row = 0;

        while (row < 7) {

            int col = 0;

            while (col < 5) {

                if (glyph[row][col] == '1') {

                    int px = x + pos * 6 + col;
                    int py = y + row;

                    if (px >= 0 && px < image.W &&
                        py >= 0 && py < image.H) {

                        image.pic[py][px][0] = 0;
                        image.pic[py][px][1] = 0;
                        image.pic[py][px][2] = 0;
                    }
                }

                col = col + 1;
            }

            row = row + 1;
        }

        pos = pos + 1;
    }
}


// LINE

void line(Picture& image, int x1, int y1, int x2, int y2,
    int r, int g, int b) {

    int dx = abs(x2 - x1);
    int dy = -abs(y2 - y1);

    int sx = 1;
    int sy = 1;

    if (x1 > x2) sx = -1;
    if (y1 > y2) sy = -1;

    int error = dx + dy;

    while (true) {

        if (x1 >= 0 && x1 < image.W &&
            y1 >= 0 && y1 < image.H) {

            image.pic[y1][x1][0] = r;
            image.pic[y1][x1][1] = g;
            image.pic[y1][x1][2] = b;
        }

        if (x1 == x2 && y1 == y2) {
            break;
        }

        int e2 = 2 * error;

        if (e2 >= dy) {
            error = error + dy;
            x1 = x1 + sx;
        }

        if (e2 <= dx) {
            error = error + dx;
            y1 = y1 + sy;
        }
    }
}


// RECTANGLE

void rectangle(Picture& image, int x1, int y1, int x2, int y2,
    int r, int g, int b) {

    line(image, x1, y1, x2, y1, r, g, b);
    line(image, x2, y1, x2, y2, r, g, b);
    line(image, x2, y2, x1, y2, r, g, b);
    line(image, x1, y2, x1, y1, r, g, b);
}


// CIRCLE

void circle(Picture& image, int x, int y, int radius,
    int r, int g, int b) {

    if (radius <= 0) {
        return;
    }

    const double pi = 3.141593;

    double angle = 0;
    double step = 1.0 / radius;

    int oldX = x + radius;
    int oldY = y;

    while (angle <= 2 * pi) {

        int newX = x + radius * cos(angle);
        int newY = y + radius * sin(angle);

        line(image, oldX, oldY, newX, newY, r, g, b);

        oldX = newX;
        oldY = newY;

        angle = angle + step;
    }
}


// TRIANGLE

void triangle(Picture& image,
    int x1, int y1,
    int x2, int y2,
    int x3, int y3,
    int r, int g, int b) {

    line(image, x1, y1, x2, y2, r, g, b);
    line(image, x2, y2, x3, y3, r, g, b);
    line(image, x3, y3, x1, y1, r, g, b);
}


// ARC

void arc(Picture& image, int x, int y, int radius,
    int startAngle, int endAngle, int r, int g, int b) {

    if (radius <= 0 || startAngle > endAngle) {
        return;
    }

    const double pi = 3.141593;

    double angle = startAngle * pi / 180.0;
    double end = endAngle * pi / 180.0;
    double step = 1.0 / radius;

    int oldX = x + radius * cos(angle);
    int oldY = y + radius * sin(angle);

    while (angle <= end) {

        int newX = x + radius * cos(angle);
        int newY = y + radius * sin(angle);

        line(image, oldX, oldY, newX, newY, r, g, b);

        oldX = newX;
        oldY = newY;

        angle = angle + step;
    }
}


// SHAPE

void shape(Picture& image, int type,
    int x1, int y1, int x2, int y2,
    int r, int g, int b) {

    if (type == 1) {

        rectangle(image, x1, y1, x2, y2, r, g, b);
    }

    else if (type == 2) {

        int dx = x2 - x1;
        int dy = y2 - y1;

        int radius = (int)sqrt(
            (double)(dx * dx + dy * dy)
        );

        circle(image, x1, y1, radius, r, g, b);
    }

    else if (type == 3) {

        int midX = (x1 + x2) / 2;

        triangle(image, x1, y2, x2, y2,
            midX, y1, r, g, b);
    }

    else if (type == 4) {

        line(image, x1, y1, x2, y2, r, g, b);
    }

    else if (type == 5) {

        int dx = x2 - x1;
        int dy = y2 - y1;

        int radius = (int)sqrt(
            (double)(dx * dx + dy * dy)
        );

        int angle = (int)(
            atan2((double)dy, (double)dx) * 180.0 / 3.141593
            );

        arc(image, x1, y1, radius,
            angle - 90, angle + 90, r, g, b);
    }
}


// READ NUMBER

int read_number(const char prompt[]) {

    int number;

    cout << prompt;
    cin >> number;

    return number;
}
