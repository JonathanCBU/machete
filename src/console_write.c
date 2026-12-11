#include <stdio.h>

#include "console_write.h"

int console_write(const char *msg) {
  if (msg == NULL) {
    return -1;
  }
  if (puts(msg) == EOF) {
    return -1;
  }
  return 0;
}
