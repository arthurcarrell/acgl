#include "matrix.h"
#include "stdio.h"

void mat4_display(Mat4 matrix) {
  for (int r = 0; r < 4; r++) {
    printf("%f %f %f %f\n", matrix.values[(r * 4)], matrix.values[(r * 4) + 1],
           matrix.values[(r * 4) + 2], matrix.values[(r * 4) + 3]);
  }
}
