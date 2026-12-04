#include <math.h>
#include <stdio.h>
#include <stdlib.h>
// Hint:
// "We use the DDA line algorithm to turn two
// projected points into a sequence of terminal characters."

// My mind appear a ascii's rotating cube
// Core process:
// a perfect cube rotating animation (3D mapped to 2D)
// ->pixels-to-ascii layer
// ->ascii artworks
// designed a simple render?

// it goes vertically "|"
#define COLS 100
// it goes horizontally "--"
#define ROWS 50
// vertices counts in a cube
#define CUBE_VERTICES_CNT 8

typedef struct {
  float x;
  float y;
  float z;
} Vertices_3D;

typedef struct {
  float x;
  float y;
} Vertices_2D;

// For IdealCube, we'd like to map them form 3D->2D;
typedef struct {
  Vertices_3D cube_vertices_3d[CUBE_VERTICES_CNT];
  Vertices_2D cube_vertices_2d[CUBE_VERTICES_CNT];
  void (*rotate_3d_cube)(Vertices_3D *, float, float, float);
  void (*vertices_3d_to_2d)(Vertices_3D *, Vertices_2D *);
} IdealCube;

typedef struct {
  // a two-dimensional array stores the ascii cube's info
  char **ascii_cube;
} AsciiCube;

// rotate_x,rotate_y,rotate_z are 'radians' (angle displayed in Pi).
void rotate_3d_cube(Vertices_3D *cube_vertices_3d, float rotate_x,
                    float rotate_y, float rotate_z) {
  Vertices_3D *vertice = cube_vertices_3d;
  for (int i = 0; i < CUBE_VERTICES_CNT; i++) {
    // x rotate
    vertice->x = vertice->x;
    vertice->y = vertice->y * cosf(rotate_x) - vertice->z * sinf(rotate_x);
    vertice->z = vertice->y * sinf(rotate_x) + vertice->z * cosf(rotate_x);
    // y rotate
    vertice->x = vertice->x * cosf(rotate_y) + vertice->z * sinf(rotate_y);
    vertice->y = vertice->y;
    vertice->z = -vertice->x * sinf(rotate_y) + vertice->z * cosf(rotate_y);
    // z rotate
    vertice->x = vertice->x * cosf(rotate_z) - vertice->y * sinf(rotate_z);
    vertice->y = vertice->x * sinf(rotate_z) + vertice->y * cosf(rotate_z);
    vertice->z = vertice->z;
    // iter the vertice
    vertice++;
  }

  return;
}
void vertices_3d_to_2d(Vertices_3D *cube_vertices_3d,
                       Vertices_2D *cube_vertices_2d) {
  return;
}

void print_the_cube(char **cube) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", cube[i][j]);
    }
    printf("\n");
  }
  return;
}

// I prayed for meditation and feeling of the truth in our world
int main() {
  IdealCube original_cube = {.cube_vertices_3d = {{-1, -1, -1},
                                                  {-1, +1, -1},
                                                  {+1, +1, -1},
                                                  {+1, -1, -1},
                                                  {-1, -1, +1},
                                                  {-1, +1, +1},
                                                  {+1, +1, +1},
                                                  {+1, -1, +1}},
                             .rotate_3d_cube = rotate_3d_cube,
                             .vertices_3d_to_2d = vertices_3d_to_2d,
                             .cube_vertices_2d = {
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                                 {0, 0},
                             }};

  AsciiCube rendered_cube;
  // init the rendered 2D array
  rendered_cube.ascii_cube = (char **)malloc(ROWS * sizeof(char *));
  if (rendered_cube.ascii_cube == NULL) {
    return -1;
  }
  for (int i = 0; i < ROWS; i++) {
    rendered_cube.ascii_cube[i] = (char *)malloc(COLS * sizeof(char));
    if (rendered_cube.ascii_cube[i] == NULL) {
      return -1;
    }
  }
  // filling the rendered 2D array with "."
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      rendered_cube.ascii_cube[i][j] = '.';
    }
  }

  // print the cube
  print_the_cube(rendered_cube.ascii_cube);

  return 0;
}
