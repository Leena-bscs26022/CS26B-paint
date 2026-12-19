
//Leena - BSCS26022

#include "picture.h"
#include "helper.h"
#include "raylib.h"
#include <iostream>
#include <cmath>
using namespace std;

Picture image;

Texture2D canvasTexture;

bool textureReady = false;
bool imageLoaded = false;

bool darkMode = true;
bool showShapes = false;
bool drawing = false;

Font appFont;
Font boldFont;

bool customFont = false;
bool customBoldFont = false;

int tool = 0;
int shapeType = 0;

int drawR = 0;
int drawG = 0;
int drawB = 0;

int startX = 0;
int startY = 0;
int endX = 0;
int endY = 0;

struct Button {
    Rectangle area;
    const char* label;
    int id;
};

void drawText(const char message[], int x, int y,
    int size, Color color) {

    DrawTextEx(
        appFont,
        message,
        { (float)x, (float)y },
        (float)size,
        1,
        color
    );
}

void drawBoldText(const char message[], int x, int y,
    int size, Color color) {

    DrawTextEx(
        boldFont,
        message,
        { (float)x, (float)y },
        (float)size,
        1,
        color
    );
}

bool inside(Rectangle area, Vector2 mouse) {

    if (mouse.x >= area.x &&
        mouse.x <= area.x + area.width &&
        mouse.y >= area.y &&
        mouse.y <= area.y + area.height) {

        return true;
    }

    return false;
}

void drawButton(Button b, bool selected,
    Color buttonColor, Color textColor,
    Vector2 mouse) {

    Color color = buttonColor;

    if (selected) {
        color = { 45, 125, 180, 255 };
    }
    else if (inside(b.area, mouse)) {
        color = { 95, 115, 140, 255 };
    }

    DrawRectangleRec(b.area, color);

    DrawRectangleLinesEx(
        b.area,
        1,
        { 160, 170, 185, 255 }
    );

    drawBoldText(
        b.label,
        (int)b.area.x + 10,
        (int)b.area.y + 9,
        17,
        textColor
    );
}

void refreshTexture() {

    if (!imageLoaded) {
        return;
    }

    if (textureReady) {
        UnloadTexture(canvasTexture);
        textureReady = false;
    }

    Color* pixels = new Color[image.W * image.H];

    int y = 0;

    while (y < image.H) {

        int x = 0;

        while (x < image.W) {

            pixels[y * image.W + x].r = image.pic[y][x][0];
            pixels[y * image.W + x].g = image.pic[y][x][1];
            pixels[y * image.W + x].b = image.pic[y][x][2];
            pixels[y * image.W + x].a = 255;

            x = x + 1;
        }

        y = y + 1;
    }

    Image rayImage = {
        pixels,
        image.W,
        image.H,
        1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    canvasTexture = LoadTextureFromImage(rayImage);

    delete[] pixels;

    textureReady = true;
}

void loadImage() {

    if (load_bmp(image, "input.bmp")) {

        imageLoaded = true;

        refreshTexture();

        cout << "Image loaded successfully!" << endl;
    }
    else {

        cout << "Could not load input.bmp!" << endl;
        cout << "Make sure input.bmp is in the project folder."
            << endl;
    }
}

void applyEffect(int id) {

    if (id == 17) {

        int a = read_number("Enter a number: ");

        cout << "You entered: " << a << endl;

        return;
    }

    if (!imageLoaded) {

        cout << "Please load an image first!" << endl;

        return;
    }

    int a;
    int b;
    int c;
    int d;

    if (id == 7) {

        grey(image);
    }

    else if (id == 8) {

        red(image);
    }

    else if (id == 9) {

        a = read_number("Enter red value: ");
        b = read_number("Enter green value: ");
        c = read_number("Enter blue value: ");

        tint(image, a, b, c);
    }

    else if (id == 10) {

        a = read_number(
            "1. Horizontal mirror\n"
            "2. Vertical mirror\n"
            "Choice: "
        );

        mirror(image, a);
    }

    else if (id == 11) {

        a = read_number("Enter border thickness: ");
        b = read_number("Enter red value: ");
        c = read_number("Enter green value: ");
        d = read_number("Enter blue value: ");

        border(image, a, b, c, d);
    }

    else if (id == 12) {

        a = read_number(
            "1. Frame design 1\n"
            "2. Frame design 2\n"
            "Choice: "
        );

        frame(image, a);
    }

    else if (id == 13) {

        a = read_number("Enter new width: ");
        b = read_number("Enter new height: ");

        stretch(image, a, b);
    }

    else if (id == 14) {

        a = read_number("Enter new width: ");

        scale(image, a);
    }

    else if (id == 15) {

        a = read_number("Enter starting x: ");
        b = read_number("Enter starting y: ");
        c = read_number("Enter new width: ");
        d = read_number("Enter new height: ");

        crop(image, a, b, c, d);
    }

    else if (id == 16) {

        a = read_number("Enter text starting x: ");
        b = read_number("Enter text starting y: ");

        char message[100];

        cout << "Enter text (letters only): ";
        cin >> message;

        text(image, a, b, message);
    }

    refreshTexture();
}

void selectTool(int id) {

    if (id >= 1 && id <= 5) {

        tool = id;
        showShapes = false;
    }

    else if (id == 6) {

        showShapes = !showShapes;
    }

    else if (id >= 7 && id <= 17) {

        showShapes = false;

        applyEffect(id);
    }
}

void selectShape(int type) {

    if (type >= 1 && type <= 5) {

        shapeType = type;
        tool = 6;

        showShapes = false;

        cout << "Shape selected: " << type << endl;
    }
}

void drawOnCanvas(int x1, int y1, int x2, int y2) {

    if (tool == 1) {

        line(
            image, x1, y1, x2, y2,
            drawR, drawG, drawB
        );
    }

    else if (tool == 2) {

        rectangle(
            image, x1, y1, x2, y2,
            drawR, drawG, drawB
        );
    }

    else if (tool == 3) {

        int dx = x2 - x1;
        int dy = y2 - y1;

        int radius = (int)sqrt(
            (double)(dx * dx + dy * dy)
        );

        circle(
            image, x1, y1, radius,
            drawR, drawG, drawB
        );
    }

    else if (tool == 4) {

        triangle(
            image,
            x1, y1,
            x2, y2,
            x1, y2,
            drawR, drawG, drawB
        );
    }

    else if (tool == 5) {

        int dx = x2 - x1;
        int dy = y2 - y1;

        int radius = (int)sqrt(
            (double)(dx * dx + dy * dy)
        );

        arc(
            image, x1, y1,
            radius, 0, 180,
            drawR, drawG, drawB
        );
    }

    else if (tool == 6) {

        shape(
            image,
            shapeType,
            x1, y1,
            x2, y2,
            drawR, drawG, drawB
        );
    }

    refreshTexture();
}

bool convertMousePosition(Vector2 mouse,
    Rectangle imageArea,
    int& x, int& y) {

    if (!inside(imageArea, mouse)) {
        return false;
    }

    float scaleX = image.W / imageArea.width;
    float scaleY = image.H / imageArea.height;

    x = (int)((mouse.x - imageArea.x) * scaleX);
    y = (int)((mouse.y - imageArea.y) * scaleY);

    if (x >= image.W) {
        x = image.W - 1;
    }

    if (y >= image.H) {
        y = image.H - 1;
    }

    if (x < 0) {
        x = 0;
    }

    if (y < 0) {
        y = 0;
    }

    return true;
}

int main() {

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(
        1200,
        760,
        "MY PIXEL STUDIO"
    );

    SetWindowMinSize(1000, 650);

    SetTargetFPS(60);


    if (FileExists("C:/Windows/Fonts/times.ttf")) {

        appFont = LoadFontEx(
            "C:/Windows/Fonts/times.ttf",
            40,
            0,
            0
        );

        customFont = true;
    }
    else {

        appFont = GetFontDefault();
    }

    if (FileExists("C:/Windows/Fonts/timesbd.ttf")) {

        boldFont = LoadFontEx(
            "C:/Windows/Fonts/timesbd.ttf",
            40,
            0,
            0
        );

        customBoldFont = true;
    }
    else {

        boldFont = appFont;
    }

    loadImage();

    while (!WindowShouldClose()) {

        Vector2 mouse = GetMousePosition();

        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();

   
        Color background;
        Color panel;
        Color buttonColor;
        Color textColor;
        Color canvasBackground;

        if (darkMode) {

            background = { 24, 29, 40, 255 };
            panel = { 35, 43, 58, 255 };
            buttonColor = { 55, 67, 86, 255 };
            textColor = WHITE;
            canvasBackground = { 75, 80, 90, 255 };
        }
        else {

            background = { 235, 238, 243, 255 };
            panel = { 215, 221, 230, 255 };
            buttonColor = { 190, 201, 215, 255 };
            textColor = { 25, 30, 40, 255 };
            canvasBackground = { 245, 245, 245, 255 };
        }

        Rectangle leftPanel = {
            5, 85,
            170,
            (float)screenH - 150
        };

        Rectangle rightPanel = {
            (float)screenW - 280,
            85,
            275,
            (float)screenH - 150
        };

        Rectangle canvasArea = {
            190,
            95,
            (float)screenW - 480,
            (float)screenH - 155
        };

        Rectangle loadButton = {
            (float)screenW - 340,
            17,
            150,
            42
        };

        Rectangle themeButton = {
            (float)screenW - 175,
            17,
            155,
            42
        };

        Rectangle imageArea = canvasArea;

        if (imageLoaded) {

            float scaleX = canvasArea.width / image.W;
            float scaleY = canvasArea.height / image.H;

            float scale = scaleX;

            if (scaleY < scale) {
                scale = scaleY;
            }

            imageArea.width = image.W * scale;
            imageArea.height = image.H * scale;

            imageArea.x = canvasArea.x +
                (canvasArea.width - imageArea.width) / 2;

            imageArea.y = canvasArea.y +
                (canvasArea.height - imageArea.height) / 2;
        }

        if (IsKeyPressed(KEY_ONE)) selectTool(1);
        if (IsKeyPressed(KEY_TWO)) selectTool(2);
        if (IsKeyPressed(KEY_THREE)) selectTool(3);
        if (IsKeyPressed(KEY_FOUR)) selectTool(4);
        if (IsKeyPressed(KEY_FIVE)) selectTool(5);
        if (IsKeyPressed(KEY_SIX)) selectTool(6);

        if (IsKeyPressed(KEY_G)) applyEffect(7);
        if (IsKeyPressed(KEY_R)) applyEffect(8);
        if (IsKeyPressed(KEY_T)) applyEffect(9);
        if (IsKeyPressed(KEY_M)) applyEffect(10);
        if (IsKeyPressed(KEY_B)) applyEffect(11);
        if (IsKeyPressed(KEY_F)) applyEffect(12);
        if (IsKeyPressed(KEY_X)) applyEffect(13);
        if (IsKeyPressed(KEY_S)) applyEffect(14);
        if (IsKeyPressed(KEY_C)) applyEffect(15);
        if (IsKeyPressed(KEY_Y)) applyEffect(16);
        if (IsKeyPressed(KEY_N)) applyEffect(17);

        if (IsKeyPressed(KEY_L)) {
            loadImage();
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

            bool clickedUI = false;


            if (inside(loadButton, mouse)) {

                loadImage();

                clickedUI = true;
            }


            else if (inside(themeButton, mouse)) {

                darkMode = !darkMode;

                clickedUI = true;
            }


            if (!clickedUI && showShapes) {

                Rectangle shapeAreas[5] = {
                    {205, 120, 145, 34},
                    {205, 160, 145, 34},
                    {205, 200, 145, 34},
                    {205, 240, 145, 34},
                    {205, 280, 145, 34}
                };

                int i = 0;

                while (i < 5) {

                    if (inside(shapeAreas[i], mouse)) {

                        selectShape(i + 1);

                        clickedUI = true;
                        break;
                    }

                    i = i + 1;
                }

                if (!clickedUI) {
                    showShapes = false;
                }
            }


            if (!clickedUI) {

                int i = 0;

                while (i < 6) {

                    Rectangle area = {
                        15,
                        (float)(115 + i * 48),
                        150,
                        40
                    };

                    if (inside(area, mouse)) {

                        selectTool(i + 1);

                        clickedUI = true;
                        break;
                    }

                    i = i + 1;
                }
            }


            if (!clickedUI) {

                int i = 0;

                while (i < 11) {

                    Rectangle area = {
                        (float)screenW - 265,
                        (float)(115 + i * 43),
                        245,
                        37
                    };

                    if (inside(area, mouse)) {

                        selectTool(i + 7);

                        clickedUI = true;
                        break;
                    }

                    i = i + 1;
                }
            }


            if (!clickedUI &&
                imageLoaded &&
                !showShapes &&
                (tool >= 1 && tool <= 6)) {

                if (convertMousePosition(
                    mouse,
                    imageArea,
                    startX,
                    startY
                )) {

                    drawing = true;
                }
            }
        }

       
        if (drawing &&
            IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {

            if (imageLoaded) {

                if (convertMousePosition(
                    mouse,
                    imageArea,
                    endX,
                    endY
                )) {

                    drawOnCanvas(
                        startX,
                        startY,
                        endX,
                        endY
                    );
                }
            }

            drawing = false;
        }

        BeginDrawing();

        ClearBackground(background);

      
        DrawRectangle(
            0, 0,
            screenW, 75,
            panel
        );

        drawBoldText(
            "MY PIXEL STUDIO",
            25, 8,
            32,
            textColor
        );

        drawText(
            "Your creative image workspace",
            27, 47,
            17,
            textColor
        );

     

        Button load = {
            loadButton,
            "LOAD IMAGE",
            0
        };

        drawButton(
            load,
            false,
            { 40, 130, 90, 255 },
            WHITE,
            mouse
        );

        // Theme button

        Button theme = {
            themeButton,
            darkMode ? "LIGHT MODE" : "DARK MODE",
            0
        };

        drawButton(
            theme,
            false,
            { 90, 105, 130, 255 },
            WHITE,
            mouse
        );

      
        DrawRectangleRec(leftPanel, panel);

        drawBoldText(
            "DRAWING TOOLS",
            18, 90,
            19,
            textColor
        );

        const char* toolNames[6] = {
            "Line       [1]",
            "Rectangle  [2]",
            "Circle     [3]",
            "Triangle   [4]",
            "Arc        [5]",
            "Shape      [6]"
        };

        int i = 0;

        while (i < 6) {

            Rectangle area = {
                15,
                (float)(115 + i * 48),
                150,
                40
            };

            Button b = {
                area,
                toolNames[i],
                i + 1
            };

            drawButton(
                b,
                tool == i + 1,
                buttonColor,
                textColor,
                mouse
            );

            i = i + 1;
        }


        drawBoldText(
            "Drawing colour:",
            20, 430,
            17,
            textColor
        );

        DrawRectangle(
            20, 455,
            35, 35,
            {
                (unsigned char)drawR,
                (unsigned char)drawG,
                (unsigned char)drawB,
                255
            }
        );

        drawText(
            "Black",
            65, 465,
            16,
            textColor
        );

      
        if (showShapes) {

            DrawRectangle(
                195, 105,
                165, 225,
                panel
            );

            DrawRectangleLines(
                195, 105,
                165, 225,
                GRAY
            );

            drawBoldText(
                "CHOOSE SHAPE",
                205, 110,
                17,
                textColor
            );

            const char* shapeNames[5] = {
                "Rectangle",
                "Circle",
                "Triangle",
                "Line",
                "Arc"
            };

            i = 0;

            while (i < 5) {

                Rectangle area = {
                    205,
                    (float)(145 + i * 40),
                    145,
                    34
                };

                Button b = {
                    area,
                    shapeNames[i],
                    i + 1
                };

                drawButton(
                    b,
                    tool == 6 && shapeType == i + 1,
                    buttonColor,
                    textColor,
                    mouse
                );

                i = i + 1;
            }
        }

      
        DrawRectangleRec(rightPanel, panel);

        drawBoldText(
            "IMAGE EDITING",
            screenW - 265,
            90,
            19,
            textColor
        );

        const char* effectNames[11] = {
            "Grey              [G]",
            "Red               [R]",
            "Tint              [T]",
            "Mirror            [M]",
            "Border            [B]",
            "Frame             [F]",
            "Stretch           [X]",
            "Scale             [S]",
            "Crop              [C]",
            "Text              [Y]",
            "Read Number       [N]"
        };

        i = 0;

        while (i < 11) {

            Rectangle area = {
                (float)screenW - 265,
                (float)(115 + i * 43),
                245,
                37
            };

            Button b = {
                area,
                effectNames[i],
                i + 7
            };

            drawButton(
                b,
                false,
                buttonColor,
                textColor,
                mouse
            );

            i = i + 1;
        }

        
        DrawRectangleRec(
            canvasArea,
            canvasBackground
        );

        DrawRectangleLinesEx(
            canvasArea,
            2,
            GRAY
        );

        if (imageLoaded && textureReady) {

            Rectangle source = {
                0, 0,
                (float)image.W,
                (float)image.H
            };

            DrawTexturePro(
                canvasTexture,
                source,
                imageArea,
                { 0, 0 },
                0,
                WHITE
            );
        }
        else {

            drawText(
                "Click LOAD IMAGE to load input.bmp",
                (int)canvasArea.x + 60,
                (int)canvasArea.y + 200,
                20,
                textColor
            );
        }

    
        DrawRectangle(
            0,
            screenH - 55,
            screenW,
            55,
            panel
        );

        if (imageLoaded) {

            drawBoldText(
                "Image loaded",
                20,
                screenH - 38,
                17,
                GREEN
            );

            drawText(
                TextFormat(
                    "Width: %d   Height: %d",
                    image.W,
                    image.H
                ),
                200,
                screenH - 38,
                17,
                textColor
            );
        }
        else {

            drawBoldText(
                "No image loaded",
                20,
                screenH - 38,
                17,
                RED
            );
        }

        drawText(
            "ESC: Exit",
            screenW - 130,
            screenH - 38,
            16,
            textColor
        );

        EndDrawing();
    }

 
    if (textureReady) {
        UnloadTexture(canvasTexture);
    }

    if (customFont) {
        UnloadFont(appFont);
    }

    if (customBoldFont) {
        UnloadFont(boldFont);
    }

    CloseWindow();

    return 0;
}
