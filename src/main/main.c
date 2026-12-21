#include "db/error.h"
#include "db/format.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  unsigned char h_buf[DB_HEADER_SIZE] = {0};

  struct db_header h0 = {
      .name = "This is a struct",
      .patch = DB_FORMAT_PATCH,
      .minor = DB_FORMAT_MINOR,
      .major = DB_FORMAT_MAJOR,
  };

  enum db_status encode_stat = db_header_encode(&h0, h_buf, sizeof h_buf);

  if (encode_stat != DB_OK) {
    fprintf(stderr, "%s\n", db_strerror(encode_stat));
    return EXIT_FAILURE;
  }

  struct db_header h1;
  enum db_status decode_stat = db_header_decode(&h1, h_buf, sizeof h_buf);
  if (decode_stat != DB_OK) {
    fprintf(stderr, "%s\n", db_strerror(decode_stat));
    return EXIT_FAILURE;
  }

  fprintf(stdout, "H1 header: %s\n", h1.name);

  return EXIT_SUCCESS;
}
