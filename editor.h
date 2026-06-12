#ifndef EDITOR_H
#define EDITOR_H

#define WIDTH 50
#define HEIGHT 20
#define MAX_SHAPES 100

/* A coordinate point on the canvas */
typedef struct {
    int x; /* Column index: 0 to WIDTH - 1 */
    int y; /* Row index: 0 to HEIGHT - 1 */
} Point;

/* Supported shape types */
typedef enum {
    SHAPE_LINE = 1,
    SHAPE_RECTANGLE,
    SHAPE_CIRCLE,
    SHAPE_TRIANGLE
} ShapeType;

/* Data for a Line */
typedef struct {
    Point start;
    Point end;
} LineData;

/* Data for a Rectangle */
typedef struct {
    Point topLeft;
    int width;
    int height;
} RectData;

/* Data for a Circle */
typedef struct {
    Point center;
    int radius;
} CircleData;

/* Data for a Triangle */
typedef struct {
    Point p1;
    Point p2;
    Point p3;
} TriangleData;

/* Unified structure representing a shape */
typedef struct {
    int id;             /* Unique identifier */
    ShapeType type;     /* Type of the shape */
    union {
        LineData line;
        RectData rect;
        CircleData circle;
        TriangleData triangle;
    } data;
} Shape;

/* Canvas manipulation and rendering functions */
void init_canvas(char canvas[HEIGHT][WIDTH]);
void render_canvas(char canvas[HEIGHT][WIDTH], Shape shapes[], int shape_count);
void display_canvas(char canvas[HEIGHT][WIDTH]);

/* Shape-specific drawing algorithms (modifies the canvas array directly) */
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2);
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height);
void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int radius);
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3);

#endif /* EDITOR_H */
