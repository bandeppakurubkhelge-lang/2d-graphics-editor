#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"

/* Helper to clear the terminal screen in a cross-platform way */
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Safe integer input reader with range validation to prevent infinite loops */
int get_int_input(const char* prompt, int min_val, int max_val) {
    int val;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        // Remove trailing newline character if present
        buffer[strcspn(buffer, "\n")] = '\0';
        
        char* endptr;
        long parsed = strtol(buffer, &endptr, 10);
        // Verify we parsed a number and read the whole string
        if (endptr != buffer && *endptr == '\0') {
            if (parsed >= min_val && parsed <= max_val) {
                val = (int)parsed;
                break;
            } else {
                printf("Input out of range! Please enter a value between %d and %d.\n", min_val, max_val);
            }
        } else {
            printf("Invalid input! Please enter a valid integer.\n");
        }
    }
    return val;
}

/* Safe Point (x, y) input reader */
Point get_point_input(const char* label) {
    Point p;
    char buffer[100];
    while (1) {
        printf("Enter %s coordinates (X [0-%d] and Y [0-%d], separated by space): ", label, WIDTH - 1, HEIGHT - 1);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        if (sscanf(buffer, "%d %d", &p.x, &p.y) == 2) {
            if (p.x < 0 || p.x >= WIDTH || p.y < 0 || p.y >= HEIGHT) {
                printf("Note: (%d, %d) is outside canvas bounds. Part of the shape may be clipped/invisible.\n", p.x, p.y);
            }
            break;
        } else {
            printf("Invalid input! Please enter two integers separated by a space (e.g. 15 10).\n");
        }
    }
    return p;
}

/* List details of all currently active shapes */
void list_shapes(Shape shapes[], int shape_count) {
    if (shape_count == 0) {
        printf("  (No shapes added yet)\n");
        return;
    }
    for (int i = 0; i < shape_count; i++) {
        Shape s = shapes[i];
        printf("  %d. ", i + 1);
        switch (s.type) {
            case SHAPE_LINE:
                printf("Line from (%d, %d) to (%d, %d)\n", 
                       s.data.line.start.x, s.data.line.start.y, 
                       s.data.line.end.x, s.data.line.end.y);
                break;
            case SHAPE_RECTANGLE:
                printf("Rectangle: Top-Left (%d, %d), Width: %d, Height: %d\n", 
                       s.data.rect.topLeft.x, s.data.rect.topLeft.y, 
                       s.data.rect.width, s.data.rect.height);
                break;
            case SHAPE_CIRCLE:
                printf("Circle: Center (%d, %d), Radius: %d\n", 
                       s.data.circle.center.x, s.data.circle.center.y, 
                       s.data.circle.radius);
                break;
            case SHAPE_TRIANGLE:
                printf("Triangle: P1(%d, %d), P2(%d, %d), P3(%d, %d)\n", 
                       s.data.triangle.p1.x, s.data.triangle.p1.y, 
                       s.data.triangle.p2.x, s.data.triangle.p2.y, 
                       s.data.triangle.p3.x, s.data.triangle.p3.y);
                break;
        }
    }
}

/* Prompt for shape input details and construct the shape */
Shape prompt_shape_data(ShapeType type, int id) {
    Shape s;
    s.id = id;
    s.type = type;
    
    switch (type) {
        case SHAPE_LINE:
            printf("\n--- Add Line ---\n");
            s.data.line.start = get_point_input("Start");
            s.data.line.end = get_point_input("End");
            break;
            
        case SHAPE_RECTANGLE:
            printf("\n--- Add Rectangle ---\n");
            s.data.rect.topLeft = get_point_input("Top-Left vertex");
            s.data.rect.width = get_int_input("Enter Width: ", 1, WIDTH);
            s.data.rect.height = get_int_input("Enter Height: ", 1, HEIGHT);
            break;
            
        case SHAPE_CIRCLE:
            printf("\n--- Add Circle ---\n");
            s.data.circle.center = get_point_input("Center");
            s.data.circle.radius = get_int_input("Enter Radius: ", 0, WIDTH);
            break;
            
        case SHAPE_TRIANGLE:
            printf("\n--- Add Triangle ---\n");
            s.data.triangle.p1 = get_point_input("Point 1");
            s.data.triangle.p2 = get_point_input("Point 2");
            s.data.triangle.p3 = get_point_input("Point 3");
            break;
    }
    return s;
}

int main() {
    char canvas[HEIGHT][WIDTH];
    Shape shapes[MAX_SHAPES];
    int shape_count = 0;
    int next_id = 1;
    
    init_canvas(canvas);
    
    while (1) {
        clear_screen();
        printf("=========================================================\n");
        printf("              2D ASCII GRAPHICS EDITOR (C)\n");
        printf("=========================================================\n\n");
        
        // Render and display canvas
        render_canvas(canvas, shapes, shape_count);
        display_canvas(canvas);
        
        printf("\nActive Objects:\n");
        list_shapes(shapes, shape_count);
        printf("---------------------------------------------------------\n");
        printf("Menu Options:\n");
        printf("1. Add a Graphic Object\n");
        printf("2. Delete a Graphic Object\n");
        printf("3. Modify a Graphic Object\n");
        printf("4. Clear Canvas\n");
        printf("5. Help / Instructions\n");
        printf("6. Exit\n");
        printf("---------------------------------------------------------\n");
        
        int choice = get_int_input("Enter your choice (1-6): ", 1, 6);
        
        if (choice == 6) {
            printf("\nThank you for using 2D ASCII Graphics Editor! Goodbye.\n");
            break;
        }
        
        switch (choice) {
            case 1: { // Add Object
                if (shape_count >= MAX_SHAPES) {
                    printf("\nError: Maximum shape limit (%d) reached! Delete some shapes first.\n", MAX_SHAPES);
                    printf("Press Enter to continue...");
                    getchar();
                    break;
                }
                printf("\nSelect Shape Type:\n");
                printf("1. Line\n");
                printf("2. Rectangle\n");
                printf("3. Circle\n");
                printf("4. Triangle\n");
                int type_choice = get_int_input("Enter choice (1-4): ", 1, 4);
                
                Shape new_shape = prompt_shape_data((ShapeType)type_choice, next_id++);
                shapes[shape_count++] = new_shape;
                break;
            }
            case 2: { // Delete Object
                if (shape_count == 0) {
                    printf("\nNo objects to delete!\n");
                    printf("Press Enter to continue...");
                    getchar();
                    break;
                }
                printf("\n--- Delete Graphic Object ---\n");
                list_shapes(shapes, shape_count);
                int del_idx = get_int_input("Enter shape number to delete (1 to cancel): ", 1, shape_count);
                
                // Shift subsequent shapes left
                for (int i = del_idx - 1; i < shape_count - 1; i++) {
                    shapes[i] = shapes[i + 1];
                }
                shape_count--;
                printf("\nObject deleted successfully.\n");
                printf("Press Enter to continue...");
                getchar();
                break;
            }
            case 3: { // Modify Object
                if (shape_count == 0) {
                    printf("\nNo objects to modify!\n");
                    printf("Press Enter to continue...");
                    getchar();
                    break;
                }
                printf("\n--- Modify Graphic Object ---\n");
                list_shapes(shapes, shape_count);
                int mod_idx = get_int_input("Enter shape number to modify: ", 1, shape_count);
                
                // Keep the same ID but get new shape data
                Shape current = shapes[mod_idx - 1];
                Shape modified = prompt_shape_data(current.type, current.id);
                shapes[mod_idx - 1] = modified;
                
                printf("\nObject modified successfully.\n");
                printf("Press Enter to continue...");
                getchar();
                break;
            }
            case 4: { // Clear Canvas
                if (shape_count == 0) {
                    printf("\nCanvas is already clear!\n");
                    printf("Press Enter to continue...");
                    getchar();
                    break;
                }
                printf("\nAre you sure you want to clear the canvas and delete all objects?\n");
                printf("1. Yes, delete all\n");
                printf("2. No, cancel\n");
                int clear_choice = get_int_input("Enter choice (1-2): ", 1, 2);
                if (clear_choice == 1) {
                    shape_count = 0;
                    next_id = 1;
                    printf("\nCanvas cleared.\n");
                } else {
                    printf("\nCancelled.\n");
                }
                printf("Press Enter to continue...");
                getchar();
                break;
            }
            case 5: { // Help / Instructions
                clear_screen();
                printf("=========================================================\n");
                printf("                    HELP / INSTRUCTIONS\n");
                printf("=========================================================\n\n");
                printf("Canvas Coordinates:\n");
                printf("- Width: %d units (columns, X coordinates run from 0 to %d)\n", WIDTH, WIDTH - 1);
                printf("- Height: %d units (rows, Y coordinates run from 0 to %d)\n\n", HEIGHT, HEIGHT - 1);
                printf("Coordinate System Origin (0,0):\n");
                printf("- The top-left corner of the canvas is (X=0, Y=0).\n");
                printf("- X coordinates increase to the right.\n");
                printf("- Y coordinates increase downwards.\n\n");
                printf("Drawing Characters:\n");
                printf("- '_' represents empty canvas space.\n");
                printf("- '*' represents pixels drawn by shapes.\n\n");
                printf("Shapes support clipping: drawing shapes with coordinates outside\n");
                printf("the canvas boundaries will draw whatever segments fall within bounds\n");
                printf("without causing application crashes.\n\n");
                printf("Press Enter to return to main menu...");
                getchar();
                break;
            }
        }
    }
    return 0;
}
