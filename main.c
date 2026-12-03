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

// i need a render to render a perfect cube from 2D to ascii
typedef struct {
  // a two-dimensional array stores the ideal cube's info
  unsigned char **ideal_cube;
} IdealCube;

typedef struct {
  // a two-dimensional array stores the ascii cube's info
  char **ascii_cube;
} AsciiCube;

int main() {
  IdealCube original_cube;
  AsciiCube rendered_cube;
  char **temp = malloc(sizeof(char)); // wrong!!! init two-dimension array
  printf("hello world!");
  return 0;
}
