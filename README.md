# 2D Graphics Editor in C

A menu-driven 2D Graphics Editor written in C that utilizes a 2D character array as a drawing canvas. 

## Features

- **Drawing Canvas**: A $25 \times 50$ viewport initially filled with the background character `_` (underscore). Drawn shapes are represented using `*` (asterisk).
- **Supported Shapes**:
  - **Line**: Drawn using Bresenham's Line Algorithm.
  - **Rectangle**: Draws outline borders.
  - **Circle**: Drawn using the Midpoint Circle Algorithm.
  - **Triangle**: Drawn using vertices connected by three line segments.
- **Operations**:
  - **Add Objects**: Add a line, rectangle, circle, or triangle by specifying coordinates.
  - **Delete Objects**: List all active objects and selectively delete any object by its index.
  - **Modify Objects**: Select any active object by its index and update its dimensions/coordinates.
  - **Display Canvas**: Renders the scene from scratch and outputs the picture inside coordinate borders to stdout.
  - **List Objects**: Inspect all active graphical shapes and their coordinates.

## Coordinate System

The canvas has the following bounds:
- **X-axis**: Runs horizontally from `0` (Left) to `49` (Right).
- **Y-axis**: Runs vertically from `0` (Top) to `24` (Bottom).

Points drawn outside the boundaries of the canvas are safely clipped to prevent buffer overflows.

## Compilation and Execution

To compile the program, use any standard C compiler (such as `gcc`, `clang`, or MSVC):

### Using GCC / Clang
```bash
gcc -o graphics_editor main.c
./graphics_editor
```

### Using MSVC (cl)
```cmd
cl main.c
main.exe
```

## How It Works Under the Hood

To allow object deletion and modification, the program does not store the canvas pixels permanently. Instead, it maintains a dynamic array of shape structures (representing the "scene graph"). Whenever you choose to display the picture, the canvas is cleared to `_` and all active shapes are redrawn on top of it. This prevents pixel degradation/loss and makes modifying or deleting overlapping shapes extremely simple and clean.
