#include "db/error.h"

const char *db_strerror(enum db_status status) {
  switch (status) {
  case DB_OK:
    return "Ok";
  case DB_ERR_NULL_ARG:
    return "Null pointer not valid input";
  case DB_ERR_BUF_TOO_SMALL:
    return "Input buffer too small";
  case DB_ERR_NAME_TOO_LONG:
    return "DB name too long";
  case DB_ERR_BAD_MAGIC:
    return "DB signature not recognized";
  case DB_ERR_UNSUPPORTED_FORMAT_VERSION:
    return "DB major version not supported";
  case DB_ERR_UNKNOWN:
  default:
    return "Unknown error";
  }
}
