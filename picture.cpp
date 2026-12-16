//Leena - BSCS26022

#include "picture.h"
#include <iostream>
#include <fstream>
using namespace std;

void grey(Picture& image) {

int y = 0;
while (y < image.H) {

	int x = 0;
	while (x < image.W) {
		int avg = (image.pic[y][x][0] + image.pic[y][x][1] + image.pic[y][x][2]) / 3;

		image.pic[y][x][0] = avg;
		image.pic[y][x][1] = avg;
		image.pic[y][x][2] = avg;

		x = x + 1;
	}
	y = y + 1;
}
}

void red(Picture& image) {

int y = 0;
while (y < image.H) {

	int x = 0;
	while (x < image.W) {
		int redn = (image.pic[y][x][0] + image.pic[y][x][1] + image.pic[y][x][2])/ 3;
		int greenn = 0;
		int bluen = 0;

		image.pic[y][x][0] = redn;
		image.pic[y][x][1] = greenn;
		image.pic[y][x][2] = bluen;

		x = x + 1;
	}

	y = y + 1;
}
}

void tint(Picture& image, int r, int g, int b) {

	if (r < 0 || r>255 || g < 0 || g>255 || b < 0 || b>255) {
		return;
	}

	int y = 0;
	while (y < image.H) {

		int x = 0;
		while (x < image.W) {

			image.pic[y][x][0] = (image.pic[y][x][0] + r) / 2;
			image.pic[y][x][1] = (image.pic[y][x][1] + g) / 2;
			image.pic[y][x][2] = (image.pic[y][x][2] + b) / 2;

			x = x + 1;
		}
		y = y + 1;
	}
}

void mirror(Picture& image, int direction) {

	if (direction != 1 && direction != 2) {
		return;
	}

	if (direction == 1) {
		int y = 0;
		while (y < image.H) {

			int x = 0;
			while (x < image.W/2) {

				int c = 0;
				while (c < 3) {
					int temp = image.pic[y][x][c];
					image.pic[y][x][c] = image.pic[y][image.W - 1 - x][c];
					image.pic[y][image.W - 1 - x][c] = temp;

					c = c + 1;

				}

				x = x + 1;
			}
			y = y + 1;
		}
	}

	else if (direction == 2) {
		int y = 0;
		while (y < image.H / 2) {

			int x = 0;
			while (x < image.W) {

				int c = 0;
				while (c < 3) {
					int temp = image.pic[y][x][c];
					image.pic[y][x][c] = image.pic[image.H - 1 - y][x][c];
					image.pic[image.H - 1 - y][x][c] = temp;

					c = c + 1;

				}

				x = x + 1;
			}
			y = y + 1;
		}
	}
}

void border(Picture& image, int thickness, int r, int g, int b) {

	if (thickness <= 0 || thickness > image.H / 2 || thickness > image.W / 2) {
		return;
	}

	if (r < 0 || r>255 || g < 0 || g>255 || b < 0 || b>255) {
		return;
	}

	int y = 0;
	while (y < image.H) {

		int x = 0;
		while (x < image.W) {

			if (y < thickness || y >= image.H - thickness || x < thickness || x >= image.W - thickness) {
				image.pic[y][x][0] = r;
				image.pic[y][x][1] = g;
				image.pic[y][x][2] = b;
			}
			x = x + 1;
		}
		y = y + 1;
	}	
}

void frame(Picture& image, int design) {

	if (design != 1 && design != 2) {
		return;
	}

	if (image.W <= 24 || image.H <= 24) {
		return;
	}

	if (design == 1) {
		int y = 0;
		while (y < image.H) {

			int x = 0;
			while (x < image.W) {

				if (y < 8 || y >= image.H - 8 || x < 8 || x >= image.W - 8) {
					image.pic[y][x][0] = 40;
					image.pic[y][x][1] = 40;
					image.pic[y][x][2] = 40;
				}

				else if (y < 12 || y >= image.H - 12 || x < 12 || x >= image.W - 12) {
					image.pic[y][x][0] = 230;
					image.pic[y][x][1] = 220;
					image.pic[y][x][2] = 200;
				}
				x = x + 1;
			}
			y = y + 1;
		}
	}

	else if (design == 2) {
		int y = 0;
		while (y < image.H) {

			int x = 0;
			while (x < image.W) {

				if (y < 8 || y >= image.H - 8 || x < 8 || x >= image.W - 8) {
					image.pic[y][x][0] = 75;
					image.pic[y][x][1] = 45;
					image.pic[y][x][2] = 25;
				}

				else if (y < 12 || y >= image.H - 12 || x < 12 || x >= image.W - 12) {
					image.pic[y][x][0] = 210;
					image.pic[y][x][1] = 170;
					image.pic[y][x][2] = 90;
				}
				x = x + 1;
			}
			y = y + 1;
		}
	}
}


void stretch(Picture& image, int newW, int newH) {
	if (newH <= 0 || newH > 1000 || newW <= 0 || newW > 1000) {
		return;
	}

	if (image.H <= 0 || image.H > 1000 || image.W <= 0 || image.W > 1000) {
		return;
	}

	int size = image.W * image.H * 3;

	unsigned char* temp = new unsigned char[size];

	int i = 0;
	int y = 0;

	while (y < image.H) {
		int x = 0;
		while (x < image.W) {
			int c = 0;
			while (c < 3) {
				temp[i] = image.pic[y][x][c];
				i = i + 1;
				c = c + 1;
			}
			x = x + 1;
		}
		y = y + 1;
	}
		
	y = 0;

	while (y < newH) {

		int x = 0;
		while (x < newW) {

			int oldY = y * image.H / newH;
			int oldX = x * image.W / newW;

			int c = 0;
			while (c < 3) {
				int index = (oldY * image.W + oldX) * 3 + c;
				image.pic[y][x][c] = temp[index];
				c = c + 1;
			}

			x = x + 1;
		}

		y = y + 1;

	}

	image.W = newW;
	image.H = newH;

	delete[] temp;

}

bool load_bmp(Picture& image, const char filename[]) {

	ifstream inFile(filename, ios::binary);
	if (!inFile) {
		return false;
	}

	unsigned char header[54];
	inFile.read((char*)header, 54);
	if (!inFile) {
		cout << "Error: File could not open";
		return false;
	}

	if (header[0] != 'B' || header[1] != 'M') {
		cout << "Error: Header could not be read";
		return false;
	}

	int width = header[18] + (header[19] << 8) + (header[20] << 16) + (header[21] << 24);
	int height = header[22] + (header[23] << 8) + (header[24] << 16) + (header[25] << 24);

	int bits = header[28] + (header[29] << 8);

	if (width <= 0 || width > 1000 || height <= 0 || height > 1000 || bits != 24) {
		return false;
	}

	int padding = (4 - (width * 3) % 4) % 4;

	int y = height - 1;

	while (y >= 0) {
		int x = 0;

		while (x < width) {
			unsigned char bgr[3];

			inFile.read((char*)bgr, 3);

			if (!inFile) {
				return false;
			}

			image.pic[y][x][0] = bgr[2];
			image.pic[y][x][1] = bgr[1];
			image.pic[y][x][2] = bgr[0];

			x = x + 1;
		}

		inFile.ignore(padding);
		if (!inFile) {
			return false;
		}
		y = y - 1;
	}

	image.W = width;
	image.H = height;

	return true;

}


void scale(Picture& image, int newW) {

	if (newW <= 0 || newW > 1000) {
		return;
	}

	if (image.H <= 0 || image.H > 1000 || image.W <= 0 || image.W > 1000) {
		return;
	}

	int newH = (image.H * newW) / image.W;
	if (newH <= 0 || newH > 1000) {
		return;
	}

	int size = image.W * image.H * 3;

	unsigned char* temp = new unsigned char[size];

	int i = 0;
	int y = 0;

	while (y < image.H) {
		int x = 0;
		while (x < image.W) {
			int c = 0;
			while (c < 3) {
				temp[i] = image.pic[y][x][c];
				i = i + 1;
				c = c + 1;
			}
			x = x + 1;
		}
		y = y + 1;
	}

	y = 0;

	while (y < newH) {

		int x = 0;
		while (x < newW) {

			int oldY = y * image.H / newH;
			int oldX = x * image.W / newW;

			int c = 0;
			while (c < 3) {
				int index = (oldY * image.W + oldX) * 3 + c;
				image.pic[y][x][c] = temp[index];
				c = c + 1;
			}

			x = x + 1;
		}

		y = y + 1;

	}

	image.W = newW;
	image.H = newH;

	delete[] temp;
}


void crop(Picture& image, int x, int y, int newW, int newH) {

	if (x < 0 || y < 0 || newW <= 0 || newH <= 0) {
		return;
	}

	if (image.W <= 0 || image.H <= 0) {
		return;
	}

	if (x + newW > image.W || y + newH > image.H) {
		return;
	}

	int i = 0;
	while (i < newH) {

		int j = 0;
		while (j < newW) {
			image.pic[i][j][0] = image.pic[y + i][x + j][0];
			image.pic[i][j][1] = image.pic[y + i][x + j][1];
			image.pic[i][j][2] = image.pic[y + i][x + j][2];

			j = j + 1;
		}
		i = i + 1;
	}
	image.W = newW;
	image.H = newH;
}

void text(Picture& image, int x, int y, char message[]) {
	
	char letters[26][7][6] = {
		{"01110","10001","10001","11111","10001","10001","10001"}, // A
		{"11110","10001","10001","11110","10001","10001","11110"}, // B
		{"01111","10000","10000","10000","10000","10000","01111"}, // C
		{"11110","10001","10001","10001","10001","10001","11110"}, // D
		{"11111","10000","10000","11110","10000","10000","11111"}, // E
		{"11111","10000","10000","11110","10000","10000","10000"}, // F
		{"01111","10000","10000","10111","10001","10001","01111"}, // G
		{"10001","10001","10001","11111","10001","10001","10001"}, // H
		{"11111","00100","00100","00100","00100","00100","11111"}, // I
		{"00111","00010","00010","00010","10010","10010","01100"}, // J
		{"10001","10010","10100","11000","10100","10010","10001"}, // K
		{"10000","10000","10000","10000","10000","10000","11111"}, // L
		{"10001","11011","10101","10101","10001","10001","10001"}, // M
		{"10001","11001","10101","10011","10001","10001","10001"}, // N
		{"01110","10001","10001","10001","10001","10001","01110"}, // O
		{"11110","10001","10001","11110","10000","10000","10000"}, // P
		{"01110","10001","10001","10001","10101","10010","01101"}, // Q
		{"11110","10001","10001","11110","10100","10010","10001"}, // R
		{"01111","10000","10000","01110","00001","00001","11110"}, // S
		{"11111","00100","00100","00100","00100","00100","00100"}, // T
		{"10001","10001","10001","10001","10001","10001","01110"}, // U
		{"10001","10001","10001","10001","10001","01010","00100"}, // V
		{"10001","10001","10001","10101","10101","11011","10001"}, // W
		{"10001","10001","01010","00100","01010","10001","10001"}, // X
		{"10001","10001","01010","00100","00100","00100","00100"}, // Y
		{"11111","00001","00010","00100","01000","10000","11111"}  // Z
	};

	int i = 0;
	while (message[i] != '\0') {
		char ch = message[i];
		if (ch >= 'a' && ch <= 'z') {
			ch = ch - 32;
		}

		if (ch >= 'A' && ch <= 'Z') {
			int index = ch - 'A';

			int row = 0;

			while (row < 7) {
				int col = 0;

				while (col < 5) {
					if (letters[index][row][col] == '1') {
						int px = x + i * 6 + col;
						int py = y + row;

						if (px >= 0 && px < image.W && py >= 0 && py < image.H) {
							image.pic[py][px][0] = 0;
							image.pic[py][px][1] = 0;
							image.pic[py][px][2] = 0;
						}
					}
					col = col + 1;
				}
				row = row + 1;
			}
		}
		i = i + 1;
	}
}

