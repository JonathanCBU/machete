#include <stdlib.h>

#include "console_write.h"

int main(void) {
  if (console_write("Hello") != 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
