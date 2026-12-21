#ifndef DB_ERROR_H
#define DB_ERROR_H

enum db_status {
  DB_OK = 0,
  DB_ERR_UNKNOWN = 1,
  DB_ERR_NULL_ARG = 2,
  DB_ERR_BUF_TOO_SMALL = 3,
  DB_ERR_NAME_TOO_LONG = 4,
  DB_ERR_BAD_MAGIC = 5,
  DB_ERR_UNSUPPORTED_FORMAT_VERSION = 6,
};

/**
 * @brief translates db status codes into strings
 */
const char *db_strerror(enum db_status status);

#endif
