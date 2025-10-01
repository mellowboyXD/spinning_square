/*
 * Spinning Rectangle
 *
 * by mellowboy
 */

#include <math.h>
#include <stdio.h>
#include <unistd.h>

const float A = 0.087266; // angle of rotation in radians. 5 degrees

typedef struct point {
	float x;
	float y;
} point;

void clear()
{
	printf("\033[H\033[2J");
}

void sleep_ms(int ms)
{
	usleep(ms * 1000);
}

void move(int x, int y)
{
	printf("\033[%d;%df", y, x);
}

float calcX(float i, float j, int x, int y)
{
	return (i - x) * cos(A) - (j - y) * sin(A) + x;
}

float calcY(float i, float j, int x, int y)
{
	return (i - x) * sin(A) + (j - y) * cos(A) + y;
}

void drawpoint(point p)
{
	move(round(p.x), round(p.y));
	printf("%2c", '#');
	fflush(stdout);
}

int main(void)
{
	int cx = 6;
	int cy = 5;
	float w = 3;
	float h = 2;
	point rect[4] = { { .x = cx - w / 2, .y = cy - h / 2 },
			  { .x = cx + w / 2, .y = cy - h / 2 },
			  { .x = cx - w / 2, .y = cy + h / 2 },
			  { .x = cx + w / 2, .y = cy + h / 2 } };

	while (1) {
		clear();
		for (int i = 0; i < 4; ++i) {
			drawpoint(rect[i]);
		}
		move(1, 1);
		printf("Spinning rectangle:");
		fflush(stdout);
		sleep_ms(10);

		for (int i = 0; i < 4; ++i) {
			float new_x = calcX(rect[i].x, rect[i].y, cx, cy);
			float new_y = calcY(rect[i].x, rect[i].y, cx, cy);
			rect[i].x = new_x;
			rect[i].y = new_y;
		}
	}
	return 0;
}
