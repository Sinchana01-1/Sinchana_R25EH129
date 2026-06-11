#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEIGHT 25
#define WIDTH 50
#define MAX_OBJECTS 100

// Object types enumeration
typedef enum {
    OBJ_LINE,
    OBJ_RECTANGLE,
    OBJ_CIRCLE,
    OBJ_TRIANGLE
} ObjectType;

// Structured data for shapes
typedef struct {
    int x1, y1;
    int x2, y2;
} Line;

typedef struct {
    int x, y;
    int w, h;
} Rectangle;

typedef struct {
    int cx, cy;
    int r;
} Circle;

typedef struct {
    int x1, y1;
    int x2, y2;
    int x3, y3;
} Triangle;

// Generic Graphic Object
typedef struct {
    ObjectType type;
    union {
        Line line;
        Rectangle rect;
        Circle circle;
        Triangle tri;
    } data;
} GraphicObject;

// State management
GraphicObject objects[MAX_OBJECTS];
int object_count = 0;

// Helper to check and plot a single point on the canvas
void plot_point(char canvas[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '*';
    }
}

// Bresenham's Line Algorithm
void draw_line(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = -abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    
    while (1) {
        plot_point(canvas, x1, y1);
        if (x1 == x2 && y1 == y2) break;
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

// Rectangle drawing (outline)
void draw_rectangle(char canvas[HEIGHT][WIDTH], int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    // Draw horizontal borders
    for (int i = 0; i < w; i++) {
        plot_point(canvas, x + i, y);          // Top edge
        plot_point(canvas, x + i, y + h - 1);  // Bottom edge
    }
    // Draw vertical borders
    for (int i = 0; i < h; i++) {
        plot_point(canvas, x, y + i);          // Left edge
        plot_point(canvas, x + w - 1, y + i);  // Right edge
    }
}

// Helper for Circle symmetry points plotting
void plot_circle_points(char canvas[HEIGHT][WIDTH], int cx, int cy, int x, int y) {
    plot_point(canvas, cx + x, cy + y);
    plot_point(canvas, cx - x, cy + y);
    plot_point(canvas, cx + x, cy - y);
    plot_point(canvas, cx - x, cy - y);
    plot_point(canvas, cx + y, cy + x);
    plot_point(canvas, cx - y, cy + x);
    plot_point(canvas, cx + y, cy - x);
    plot_point(canvas, cx - y, cy - x);
}

// Midpoint Circle Drawing Algorithm
void draw_circle(char canvas[HEIGHT][WIDTH], int cx, int cy, int r) {
    if (r < 0) return;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;
    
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

// Triangle Drawing
void draw_triangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(canvas, x1, y1, x2, y2);
    draw_line(canvas, x2, y2, x3, y3);
    draw_line(canvas, x3, y3, x1, y1);
}

// Clear canvas to default background character '_'
void clear_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            canvas[r][c] = '_';
        }
    }
}

// Renders all current objects onto the canvas
void render_scene(char canvas[HEIGHT][WIDTH]) {
    clear_canvas(canvas);
    for (int i = 0; i < object_count; i++) {
        GraphicObject obj = objects[i];
        switch (obj.type) {
            case OBJ_LINE:
                draw_line(canvas, obj.data.line.x1, obj.data.line.y1, obj.data.line.x2, obj.data.line.y2);
                break;
            case OBJ_RECTANGLE:
                draw_rectangle(canvas, obj.data.rect.x, obj.data.rect.y, obj.data.rect.w, obj.data.rect.h);
                break;
            case OBJ_CIRCLE:
                draw_circle(canvas, obj.data.circle.cx, obj.data.circle.cy, obj.data.circle.r);
                break;
            case OBJ_TRIANGLE:
                draw_triangle(canvas, obj.data.tri.x1, obj.data.tri.y1, obj.data.tri.x2, obj.data.tri.y2, obj.data.tri.x3, obj.data.tri.y3);
                break;
        }
    }
}

// Displays canvas with surrounding borders and grid coordinates
void display_canvas(char canvas[HEIGHT][WIDTH]) {
    printf("\nCanvas Coordinate System Info:\n");
    printf("- X runs from 0 (Left) to %d (Right)\n", WIDTH - 1);
    printf("- Y runs from 0 (Top) to %d (Bottom)\n\n", HEIGHT - 1);
    
    // Top border
    printf("   +");
    for (int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");
    
    // Grid display
    for (int r = 0; r < HEIGHT; r++) {
        printf("%2d |", r);
        for (int c = 0; c < WIDTH; c++) {
            printf("%c", canvas[r][c]);
        }
        printf("|\n");
    }
    
    // Bottom border
    printf("   +");
    for (int i = 0; i < WIDTH; i++) printf("-");
    printf("+\n");
}

// Helper to print description of a stored object
void print_object_description(int index, GraphicObject obj) {
    switch (obj.type) {
        case OBJ_LINE:
            printf("[%d] Line: (%d, %d) to (%d, %d)\n", 
                   index + 1, obj.data.line.x1, obj.data.line.y1, obj.data.line.x2, obj.data.line.y2);
            break;
        case OBJ_RECTANGLE:
            printf("[%d] Rectangle: Top-Left (%d, %d), Width %d, Height %d\n", 
                   index + 1, obj.data.rect.x, obj.data.rect.y, obj.data.rect.w, obj.data.rect.h);
            break;
        case OBJ_CIRCLE:
            printf("[%d] Circle: Center (%d, %d), Radius %d\n", 
                   index + 1, obj.data.circle.cx, obj.data.circle.cy, obj.data.circle.r);
            break;
        case OBJ_TRIANGLE:
            printf("[%d] Triangle: Vertices (%d, %d), (%d, %d), (%d, %d)\n", 
                   index + 1, obj.data.tri.x1, obj.data.tri.y1, obj.data.tri.x2, 
                   obj.data.tri.y2, obj.data.tri.x3, obj.data.tri.y3);
            break;
    }
}

// User interface sub-menu to create a shape
void add_object_menu() {
    if (object_count >= MAX_OBJECTS) {
        printf("\nError: Object storage is full (maximum %d objects).\n", MAX_OBJECTS);
        return;
    }
    
    printf("\n--- Add Object ---\n");
    printf("1. Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    printf("5. Back to Main Menu\n");
    printf("Enter choice (1-5): ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice input.\n");
        while (getchar() != '\n');
        return;
    }
    
    switch (choice) {
        case 1: {
            int x1, y1, x2, y2;
            printf("Enter X1 Y1 (Start) and X2 Y2 (End): ");
            if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) == 4) {
                objects[object_count].type = OBJ_LINE;
                objects[object_count].data.line.x1 = x1;
                objects[object_count].data.line.y1 = y1;
                objects[object_count].data.line.x2 = x2;
                objects[object_count].data.line.y2 = y2;
                object_count++;
                printf("Line successfully added.\n");
            } else {
                printf("Invalid input coordinate values.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case 2: {
            int x, y, w, h;
            printf("Enter Top-Left X Y, Width, and Height: ");
            if (scanf("%d %d %d %d", &x, &y, &w, &h) == 4) {
                if (w <= 0 || h <= 0) {
                    printf("Error: Width and Height must be positive integers.\n");
                } else {
                    objects[object_count].type = OBJ_RECTANGLE;
                    objects[object_count].data.rect.x = x;
                    objects[object_count].data.rect.y = y;
                    objects[object_count].data.rect.w = w;
                    objects[object_count].data.rect.h = h;
                    object_count++;
                    printf("Rectangle successfully added.\n");
                }
            } else {
                printf("Invalid input shape values.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case 3: {
            int cx, cy, r;
            printf("Enter Center CX CY, and Radius R: ");
            if (scanf("%d %d %d", &cx, &cy, &r) == 3) {
                if (r < 0) {
                    printf("Error: Radius cannot be negative.\n");
                } else {
                    objects[object_count].type = OBJ_CIRCLE;
                    objects[object_count].data.circle.cx = cx;
                    objects[object_count].data.circle.cy = cy;
                    objects[object_count].data.circle.r = r;
                    object_count++;
                    printf("Circle successfully added.\n");
                }
            } else {
                printf("Invalid input shape values.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case 4: {
            int x1, y1, x2, y2, x3, y3;
            printf("Enter Vertex 1 (X1 Y1), Vertex 2 (X2 Y2), and Vertex 3 (X3 Y3): ");
            if (scanf("%d %d %d %d %d %d", &x1, &y1, &x2, &y2, &x3, &y3) == 6) {
                objects[object_count].type = OBJ_TRIANGLE;
                objects[object_count].data.tri.x1 = x1;
                objects[object_count].data.tri.y1 = y1;
                objects[object_count].data.tri.x2 = x2;
                objects[object_count].data.tri.y2 = y2;
                objects[object_count].data.tri.x3 = x3;
                objects[object_count].data.tri.y3 = y3;
                object_count++;
                printf("Triangle successfully added.\n");
            } else {
                printf("Invalid input coordinate values.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case 5:
            break;
        default:
            printf("Invalid selection.\n");
    }
}

// User interface to modify attributes of a shape
void modify_object(GraphicObject *obj) {
    switch (obj->type) {
        case OBJ_LINE: {
            int x1, y1, x2, y2;
            printf("Current: Line from (%d, %d) to (%d, %d)\n", 
                   obj->data.line.x1, obj->data.line.y1, obj->data.line.x2, obj->data.line.y2);
            printf("Enter new X1 Y1 (Start) and X2 Y2 (End): ");
            if (scanf("%d %d %d %d", &x1, &y1, &x2, &y2) == 4) {
                obj->data.line.x1 = x1;
                obj->data.line.y1 = y1;
                obj->data.line.x2 = x2;
                obj->data.line.y2 = y2;
                printf("Line successfully modified.\n");
            } else {
                printf("Invalid input coordinate values. Modification cancelled.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case OBJ_RECTANGLE: {
            int x, y, w, h;
            printf("Current: Rectangle Top-Left (%d, %d), Width %d, Height %d\n", 
                   obj->data.rect.x, obj->data.rect.y, obj->data.rect.w, obj->data.rect.h);
            printf("Enter new Top-Left X Y, Width, and Height: ");
            if (scanf("%d %d %d %d", &x, &y, &w, &h) == 4) {
                if (w <= 0 || h <= 0) {
                    printf("Error: Width and Height must be positive. Modification cancelled.\n");
                } else {
                    obj->data.rect.x = x;
                    obj->data.rect.y = y;
                    obj->data.rect.w = w;
                    obj->data.rect.h = h;
                    printf("Rectangle successfully modified.\n");
                }
            } else {
                printf("Invalid input shape values. Modification cancelled.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case OBJ_CIRCLE: {
            int cx, cy, r;
            printf("Current: Circle Center (%d, %d), Radius %d\n", 
                   obj->data.circle.cx, obj->data.circle.cy, obj->data.circle.r);
            printf("Enter new Center CX CY, and Radius R: ");
            if (scanf("%d %d %d", &cx, &cy, &r) == 3) {
                if (r < 0) {
                    printf("Error: Radius cannot be negative. Modification cancelled.\n");
                } else {
                    obj->data.circle.cx = cx;
                    obj->data.circle.cy = cy;
                    obj->data.circle.r = r;
                    printf("Circle successfully modified.\n");
                }
            } else {
                printf("Invalid input shape values. Modification cancelled.\n");
                while (getchar() != '\n');
            }
            break;
        }
        case OBJ_TRIANGLE: {
            int x1, y1, x2, y2, x3, y3;
            printf("Current: Triangle Vertices (%d, %d), (%d, %d), (%d, %d)\n", 
                   obj->data.tri.x1, obj->data.tri.y1, obj->data.tri.x2, 
                   obj->data.tri.y2, obj->data.tri.x3, obj->data.tri.y3);
            printf("Enter new Vertex 1 (X1 Y1), Vertex 2 (X2 Y2), and Vertex 3 (X3 Y3): ");
            if (scanf("%d %d %d %d %d %d", &x1, &y1, &x2, &y2, &x3, &y3) == 6) {
                obj->data.tri.x1 = x1;
                obj->data.tri.y1 = y1;
                obj->data.tri.x2 = x2;
                obj->data.tri.y2 = y2;
                obj->data.tri.x3 = x3;
                obj->data.tri.y3 = y3;
                printf("Triangle successfully modified.\n");
            } else {
                printf("Invalid input coordinate values. Modification cancelled.\n");
                while (getchar() != '\n');
            }
            break;
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    int choice;
    
    printf("===========================================\n");
    printf("Welcome to the 2D Graphics Editor (C Program)\n");
    printf("===========================================\n");
    
    while (1) {
        printf("\n=== Main Menu ===\n");
        printf("1. Add Object\n");
        printf("2. Delete Object\n");
        printf("3. Modify Object\n");
        printf("4. Display Picture (Canvas)\n");
        printf("5. List Stored Objects\n");
        printf("6. Exit\n");
        printf("Enter your choice (1-6): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input choice. Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }
        
        if (choice == 6) {
            printf("\nExiting the 2D Graphics Editor. Goodbye!\n");
            break;
        }
        
        switch (choice) {
            case 1:
                add_object_menu();
                break;
                
            case 2: {
                if (object_count == 0) {
                    printf("\nNo objects in the scene to delete.\n");
                    break;
                }
                printf("\n--- Delete Object ---\n");
                for (int i = 0; i < object_count; i++) {
                    print_object_description(i, objects[i]);
                }
                printf("Enter index to delete (1-%d) or 0 to cancel: ", object_count);
                int idx;
                if (scanf("%d", &idx) == 1) {
                    if (idx > 0 && idx <= object_count) {
                        for (int i = idx - 1; i < object_count - 1; i++) {
                            objects[i] = objects[i + 1];
                        }
                        object_count--;
                        printf("Object successfully deleted.\n");
                    } else if (idx == 0) {
                        printf("Deletion cancelled.\n");
                    } else {
                        printf("Invalid index range.\n");
                    }
                } else {
                    printf("Invalid input choice.\n");
                    while (getchar() != '\n');
                }
                break;
            }
            
            case 3: {
                if (object_count == 0) {
                    printf("\nNo objects in the scene to modify.\n");
                    break;
                }
                printf("\n--- Modify Object ---\n");
                for (int i = 0; i < object_count; i++) {
                    print_object_description(i, objects[i]);
                }
                printf("Enter index to modify (1-%d) or 0 to cancel: ", object_count);
                int idx;
                if (scanf("%d", &idx) == 1) {
                    if (idx > 0 && idx <= object_count) {
                        modify_object(&objects[idx - 1]);
                    } else if (idx == 0) {
                        printf("Modification cancelled.\n");
                    } else {
                        printf("Invalid index range.\n");
                    }
                } else {
                    printf("Invalid input choice.\n");
                    while (getchar() != '\n');
                }
                break;
            }
            
            case 4:
                render_scene(canvas);
                display_canvas(canvas);
                break;
                
            case 5:
                if (object_count == 0) {
                    printf("\nNo objects currently stored in the scene.\n");
                } else {
                    printf("\n--- Stored Objects ---\n");
                    for (int i = 0; i < object_count; i++) {
                        print_object_description(i, objects[i]);
                    }
                }
                break;
                
            default:
                printf("Invalid selection. Please choose an option from 1 to 6.\n");
        }
    }
    
    return 0;
}
