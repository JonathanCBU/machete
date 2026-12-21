#ifndef DB_FORMAT_H
#define DB_FORMAT_H

#include "error.h"
#include <stddef.h>
#include <stdint.h>

// Format version
#define DB_FORMAT_MAJOR 0u
#define DB_FORMAT_MINOR 1u
#define DB_FORMAT_PATCH 0u

// Database header format
#define DB_MAGIC_LEN 8u
#define DB_MAGIC_OFF 0u

#define DB_VERSION_LEN 3u
#define DB_VERSION_OFF (DB_MAGIC_OFF + DB_MAGIC_LEN)

#define DB_NAME_LEN 32u
#define DB_NAME_OFF (DB_VERSION_OFF + DB_VERSION_LEN)

// Total header size
#define DB_HEADER_SIZE (DB_MAGIC_LEN + DB_VERSION_LEN + DB_NAME_LEN)

// Header struct
struct db_header {
  uint8_t major;
  uint8_t minor;
  uint8_t patch;
  char name[DB_NAME_LEN + 1];
};

/**
 * @brief encodes a header buffer from a db_header struct
 */
enum db_status db_header_encode(const struct db_header *h, unsigned char *buf,
                                size_t buf_len);

/**
 * @brief decodes a header buffer into a db_header struct
 */
enum db_status db_header_decode(struct db_header *h, const unsigned char *buf,
                                size_t buf_len);

#endif
