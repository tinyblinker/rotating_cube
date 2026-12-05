#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>
#include <unistd.h>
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
#define COLS 120
// it goes horizontally "--"
#define ROWS 40
// vertices counts in a cube
#define CUBE_VERTICES_CNT 8
#define CUBE_SIDES_CNT 12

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
  Vertices_2D *vertices_2d = cube_vertices_2d;
  Vertices_3D *vertices_3d = cube_vertices_3d;
  for (int i = 0; i < CUBE_VERTICES_CNT; i++) {
    vertices_2d->x = vertices_3d->x;
    vertices_2d->y = vertices_3d->y;
    // iter the 2d and the 3d vertices
    vertices_2d++;
    vertices_3d++;
  }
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

void make_side(float ver_x1, float ver_x2, float ver_y1, float ver_y2,
               char **ascii_cube) {
  float row_scale = ROWS / 2.0f;
  float col_scale = COLS / 2.0f;
  // origin point's x offset in ascii cube
  int origin_x_offset = ceilf(COLS * 1.0f / 2.0f);
  // origin point's y offset in ascii cube
  int origin_y_offset = ceilf(ROWS * 1.0f / 2.0f);
  float k = (ver_y2 - ver_y1) / (ver_x2 - ver_x1);
  float b = ver_y1 - k * ver_x1;
  // "y = kx + b" is the side's expression
  int x_1 = ceilf(ver_x1 * col_scale);
  int x_2 = ceilf(ver_x2 * col_scale);
  for (int x_border = x_1; x_border <= x_2; x_border++) {
    int y_border = ceilf(k * x_border + b);
    ascii_cube[x_border][y_border] = '*';
  }
  return;
}

void from_vertices_2d_to_ascii(Vertices_2D *vertices_2d, char **ascii_cube) {
  int sider_pairs[CUBE_SIDES_CNT][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 0},
                                        {4, 5}, {5, 6}, {6, 7}, {7, 4},
                                        {0, 4}, {1, 5}, {2, 6}, {3, 7}};
  for (int i = 0; i < CUBE_SIDES_CNT; i++) {
    make_side(vertices_2d[0].x, vertices_2d[1].x, vertices_2d[0].y,
              vertices_2d[1].y, ascii_cube);
  }
  return;
}

// I prayed for meditation and feeling of the truth in our world
int main() {
  // init original cube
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
  // init rendered cube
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

  // render them frame by frame
  while (1) {
    // clear the terminal and move the cursot to "col 1,row 1"
    printf("\033[2J\033[H");

    // rotate the cube and get the cube's rendered result in 2D
    original_cube.rotate_3d_cube(original_cube.cube_vertices_3d, 0.1, 0.1, 0.1);
    original_cube.vertices_3d_to_2d(original_cube.cube_vertices_3d,
                                    original_cube.cube_vertices_2d);

    // transfer the cube from 2d vertices to ascii
    from_vertices_2d_to_ascii(original_cube.cube_vertices_2d,
                              rendered_cube.ascii_cube);

    // print the cube
    print_the_cube(rendered_cube.ascii_cube);
    fflush(stdout);
    usleep(500000); // 500ms
  }

  return 0;
}
