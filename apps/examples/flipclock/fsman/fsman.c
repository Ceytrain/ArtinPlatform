#include "fsman.h"
#include <nuttx/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "segger_rtt.h"

#define FSMAN_MOUNT_POINT  "/tmp/lfs"
#define FSMAN_PATH_MAX     256

static char g_full_path[FSMAN_PATH_MAX];

static const char *make_full_path(const char *path)
{
    snprintf(g_full_path, FSMAN_PATH_MAX, "%s%s", FSMAN_MOUNT_POINT, path);
    return g_full_path;
}

void fs_init(void)
{
    mkdir(FSMAN_MOUNT_POINT, 0755);
    Segger_RTT_printf(0, "[FSMAN] Initialized, mount=%s\n", FSMAN_MOUNT_POINT);
}

int fs_write_file(const char *path, const uint8_t *data, uint32_t size)
{
    const char *fpath = make_full_path(path);
    FILE *fp = fopen(fpath, "wb");
    if (!fp) {
        Segger_RTT_printf(0, "[FSMAN] Write failed: %s\n", fpath);
        return -1;
    }

    uint32_t written = fwrite(data, 1, size, fp);
    fclose(fp);

    if (written != size) {
        Segger_RTT_printf(0, "[FSMAN] Short write: %lu/%lu\n",
                          (unsigned long)written, (unsigned long)size);
        return -1;
    }

    Segger_RTT_printf(0, "[FSMAN] Wrote %lu bytes to %s\n",
                      (unsigned long)size, fpath);
    return 0;
}

int fs_read_file(const char *path, uint8_t *buf, uint32_t max_size,
                 uint32_t *out_size)
{
    const char *fpath = make_full_path(path);
    FILE *fp = fopen(fpath, "rb");
    if (!fp) {
        Segger_RTT_printf(0, "[FSMAN] Read failed: %s\n", fpath);
        return -1;
    }

    uint32_t bytes_read = fread(buf, 1, max_size, fp);
    fclose(fp);

    if (out_size) {
        *out_size = bytes_read;
    }

    Segger_RTT_printf(0, "[FSMAN] Read %lu bytes from %s\n",
                      (unsigned long)bytes_read, fpath);
    return 0;
}

int fs_delete_file(const char *path)
{
    const char *fpath = make_full_path(path);
    int ret = remove(fpath);
    if (ret != 0) {
        Segger_RTT_printf(0, "[FSMAN] Delete failed: %s\n", fpath);
        return -1;
    }

    Segger_RTT_printf(0, "[FSMAN] Deleted %s\n", fpath);
    return 0;
}

bool fs_file_exists(const char *path)
{
    const char *fpath = make_full_path(path);
    struct stat st;
    return (stat(fpath, &st) == 0);
}

int32_t fs_file_size(const char *path)
{
    const char *fpath = make_full_path(path);
    struct stat st;
    if (stat(fpath, &st) != 0) {
        return -1;
    }
    return (int32_t)st.st_size;
}

int fs_mkdir_p(const char *path)
{
    char tmp[FSMAN_PATH_MAX];
    snprintf(tmp, FSMAN_PATH_MAX, "%s%s", FSMAN_MOUNT_POINT, path);

    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            mkdir(tmp, 0755);
            *p = '/';
        }
    }

    int ret = mkdir(tmp, 0755);
    Segger_RTT_printf(0, "[FSMAN] mkdir_p %s => %d\n", tmp, ret);
    return ret;
}
