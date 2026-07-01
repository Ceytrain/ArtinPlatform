#ifndef __FSMAN_H
#define __FSMAN_H

#include <stdint.h>
#include <stdbool.h>

void     fs_init(void);
int      fs_write_file(const char *path, const uint8_t *data, uint32_t size);
int      fs_read_file(const char *path, uint8_t *buf, uint32_t max_size, uint32_t *out_size);
int      fs_delete_file(const char *path);
bool     fs_file_exists(const char *path);
int32_t  fs_file_size(const char *path);
int      fs_mkdir_p(const char *path);

#endif /* __FSMAN_H */
