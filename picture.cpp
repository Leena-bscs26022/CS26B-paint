	#include "picture.h"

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