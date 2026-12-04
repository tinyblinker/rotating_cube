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
// it goes horizentally "--"
#define ROWS 100

// i need a render to render a perfect cube from 2D to ascii
typedef struct {
  // a two-dimensional array stores the ideal cube's info
  unsigned char **ideal_cube;
} IdealCube;

typedef struct {
  // a two-dimensional array stores the ascii cube's info
  char **ascii_cube;
} AsciiCube;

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
  IdealCube original_cube;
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

  // filling the rendered 2D array with "#"
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      rendered_cube.ascii_cube[i][j] = '#';
    }
  }

  // print the cube
  print_the_cube(rendered_cube.ascii_cube);

  return 0;
}
