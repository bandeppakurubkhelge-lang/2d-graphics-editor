#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "editor.h"

/* Helper macro to safely write to the canvas with coordinate boundary checks (clipping) */
#define PLOT_PIXEL(canvas, x, y) do { \
    if ((x) >= 0 && (x) < WIDTH && (y) >= 0 && (y) < HEIGHT) { \
        canvas[(y)][(x)] = '*'; \
    } \
} while(0)

/* Initialize canvas with the underscore character '_' */
void init_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            canvas[r][c] = '_';
        }
    }
}

/* Clear the canvas and render all active shapes sequentially */
void render_canvas(char canvas[HEIGHT][WIDTH], Shape shapes[], int shape_count) {
    init_canvas(canvas);
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        switch (s.type) {
            case SHAPE_LINE:
                draw_line(canvas, s.data.line.start.x, s.data.line.start.y,
                          s.data.line.end.x, s.data.line.end.y);
                break;
            case SHAPE_RECTANGLE:
                draw_rectangle(canvas, s.data.rect.topLeft.x, s.data.rect.topLeft.y,
                               s.data.rect.width, s.data.rect.height);
                break;
            case SHAPE_CIRCLE:
                draw_circle(canvas, s.data.circle.center.x, s.data.circle.center.y,
                            s.data.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                draw_triangle(canvas, s.data.triangle.p1.x, s.data.triangle.p1.y,
                              s.data.triangle.p2.x, s.data.triangle.p2.y,
                              s.data.triangle.p3.x, s.data.triangle.p3.y);
                break;
        }
    }
}

/* Print the canvas with horizontal and vertical index headers for user convenience */
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    // Print column coordinate headers (tens digit)
    printf("   ");
    for (int col = 0; col < WIDTH; col++) {
        if (col % 10 == 0) {
            printf("%d", col / 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");

    // Print column coordinate headers (ones digit)
    printf("   ");
    for (int col = 0; col < WIDTH; col++) {
        printf("%d", col % 10);
    }
    printf("\n");

    // Print top border line
    printf("  +");
    for (int col = 0; col < WIDTH; col++) {
        printf("-");
    }
    printf("+\n");

    // Print each row with row number (y-coordinate)
    for (int row = 0; row < HEIGHT; row++) {
        printf("%2d|", row);
        for (int col = 0; col < WIDTH; col++) {
            printf("%c", canvas[row][col]);
        }
        printf("|\n");
    }

    // Print bottom border line
    printf("  +");
    for (int col = 0; col < WIDTH; col++) {
        printf("-");
    }
    printf("+\n");
}

/* Bresenham's Line Algorithm: draws a line from (x1, y1) to (x2, y2) */
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1);
    int sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;

    while (1) {
        PLOT_PIXEL(canvas, x1, y1);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}

/* Draws the perimeter of a rectangle */
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height) {
    if (width <= 0 || height <= 0) return;
    
    // Draw top and bottom sides
    for (int i = 0; i < width; i++) {
        PLOT_PIXEL(canvas, x + i, y);
        PLOT_PIXEL(canvas, x + i, y + height - 1);
    }
    // Draw left and right sides
    for (int i = 0; i < height; i++) {
        PLOT_PIXEL(canvas, x, y + i);
        PLOT_PIXEL(canvas, x + width - 1, y + i);
    }
}

/* Plot 8 symmetric points of a circle */
static void plot_circle_points(char canvas[HEIGHT][WIDTH], int cx, int cy, int x, int y) {
    PLOT_PIXEL(canvas, cx + x, cy + y);
    PLOT_PIXEL(canvas, cx - x, cy + y);
    PLOT_PIXEL(canvas, cx + x, cy - y);
    PLOT_PIXEL(canvas, cx - x, cy - y);
    PLOT_PIXEL(canvas, cx + y, cy + x);
    PLOT_PIXEL(canvas, cx - y, cy + x);
    PLOT_PIXEL(canvas, cx + y, cy - x);
    PLOT_PIXEL(canvas, cx - y, cy - x);
}

/* Midpoint/Bresenham's Circle Algorithm */
void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int radius) {
    if (radius < 0) return;
    if (radius == 0) {
        PLOT_PIXEL(canvas, cx, cy);
        return;
    }
    
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    plot_circle_points(canvas, cx, cy, x, y);
    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        plot_circle_points(canvas, cx, cy, x, y);
    }
}

/* Draws a triangle by drawing lines between its three vertices */
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(canvas, x1, y1, x2, y2);
    draw_line(canvas, x2, y2, x3, y3);
    draw_line(canvas, x3, y3, x1, y1);
}
