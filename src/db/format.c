#include "db/format.h"
#include <string.h>

static const unsigned char DB_MAGIC[DB_MAGIC_LEN] = {'M', 'C', 'H',  'T',
                                                     'D', 'B', '\r', '\n'};

static enum db_status db_header_name_len(const struct db_header *h,
                                         size_t *len) {
  if (h == NULL || len == NULL) {
    return DB_ERR_NULL_ARG;
  }
  const char *zero = memchr(h->name, '\0', sizeof h->name);
  if (zero == NULL) {
    return DB_ERR_NAME_TOO_LONG;
  }
  *len = (size_t)(zero - h->name);
  return DB_OK;
}

enum db_status db_header_encode(const struct db_header *h, unsigned char *buf,
                                size_t buf_len) {
  if (h == NULL || buf == NULL) {
    return DB_ERR_NULL_ARG;
  }
  if (buf_len < DB_HEADER_SIZE) {
    return DB_ERR_BUF_TOO_SMALL;
  }

  size_t name_len;
  enum db_status s = db_header_name_len(h, &name_len);
  if (s != DB_OK) {
    return s;
  }

  // Magic
  memcpy(buf + DB_MAGIC_OFF, DB_MAGIC, DB_MAGIC_LEN);

  // Version
  buf[DB_VERSION_OFF + 0] = h->major;
  buf[DB_VERSION_OFF + 1] = h->minor;
  buf[DB_VERSION_OFF + 2] = h->patch;

  // Name
  for (size_t i = 0; i < DB_NAME_LEN; i++) {
    if (i < name_len) {
      buf[DB_NAME_OFF + i] = h->name[i];
    } else {
      buf[DB_NAME_OFF + i] = 0u;
    }
  }
  return DB_OK;
}

enum db_status db_header_decode(struct db_header *h, const unsigned char *buf,
                                size_t buf_len) {

  if (h == NULL || buf == NULL) {
    return DB_ERR_NULL_ARG;
  }
  if (buf_len < DB_HEADER_SIZE) {
    return DB_ERR_BUF_TOO_SMALL;
  }
  if (memcmp(buf + DB_MAGIC_OFF, DB_MAGIC, DB_MAGIC_LEN) != 0) {
    return DB_ERR_BAD_MAGIC;
  }
  if (buf[DB_VERSION_OFF] != DB_FORMAT_MAJOR) {
    return DB_ERR_UNSUPPORTED_FORMAT_VERSION;
  }

  h->major = buf[DB_VERSION_OFF];
  h->minor = buf[DB_VERSION_OFF + 1];
  h->patch = buf[DB_VERSION_OFF + 2];

  const unsigned char *field = buf + DB_NAME_OFF;
  const unsigned char *zero = memchr(field, 0, DB_NAME_LEN);
  size_t name_len = (zero != NULL) ? (size_t)(zero - field) : DB_NAME_LEN;

  memcpy(h->name, buf + DB_NAME_OFF, name_len);
  h->name[name_len] = '\0';

  return DB_OK;
}
