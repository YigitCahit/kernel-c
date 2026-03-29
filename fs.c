#include "fs.h"

typedef struct {
    int used;
    int size;
    char name[FS_MAX_FILE_NAME];
    char data[FS_MAX_FILE_SIZE];
} fs_file_t;

static fs_file_t g_files[FS_MAX_FILES];
static int g_initialized = 0;

static int str_len(const char* s) {
    int len = 0;
    if (!s) {
        return 0;
    }
    while (s[len]) {
        len++;
    }
    return len;
}

static int str_eq(const char* a, const char* b) {
    int i = 0;
    if (!a || !b) {
        return 0;
    }
    while (a[i] && b[i]) {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

static void str_copy(char* dst, const char* src, int max_len) {
    int i = 0;
    if (!dst || max_len <= 0) {
        return;
    }
    if (!src) {
        dst[0] = '\0';
        return;
    }

    while (src[i] && i < (max_len - 1)) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static void ensure_init(void) {
    if (!g_initialized) {
        fs_init();
    }
}

static int find_file_index(const char* name) {
    int i;
    for (i = 0; i < FS_MAX_FILES; i++) {
        if (g_files[i].used && str_eq(g_files[i].name, name)) {
            return i;
        }
    }
    return -1;
}

static int alloc_file_index(void) {
    int i;
    for (i = 0; i < FS_MAX_FILES; i++) {
        if (!g_files[i].used) {
            return i;
        }
    }
    return -1;
}

void fs_init(void) {
    int i;
    int j;

    for (i = 0; i < FS_MAX_FILES; i++) {
        g_files[i].used = 0;
        g_files[i].size = 0;
        for (j = 0; j < FS_MAX_FILE_NAME; j++) {
            g_files[i].name[j] = '\0';
        }
        for (j = 0; j < FS_MAX_FILE_SIZE; j++) {
            g_files[i].data[j] = '\0';
        }
    }

    g_initialized = 1;
}

int fs_write_file(const char* name, const char* data) {
    int index;
    int data_len;

    if (!name || !data || str_len(name) == 0) {
        return -1;
    }

    ensure_init();

    index = find_file_index(name);
    if (index < 0) {
        index = alloc_file_index();
        if (index < 0) {
            return -1;
        }
        g_files[index].used = 1;
        str_copy(g_files[index].name, name, FS_MAX_FILE_NAME);
    }

    str_copy(g_files[index].data, data, FS_MAX_FILE_SIZE);
    data_len = str_len(g_files[index].data);
    g_files[index].size = data_len;
    return data_len;
}

int fs_read_file(const char* name, char* out, int out_size) {
    int index;
    int i;
    int n;

    if (!name || !out || out_size <= 0) {
        return -1;
    }

    ensure_init();

    index = find_file_index(name);
    if (index < 0) {
        out[0] = '\0';
        return -1;
    }

    n = g_files[index].size;
    if (n > (out_size - 1)) {
        n = out_size - 1;
    }

    for (i = 0; i < n; i++) {
        out[i] = g_files[index].data[i];
    }
    out[n] = '\0';

    return n;
}

int fs_delete_file(const char* name) {
    int index;
    int j;

    if (!name) {
        return -1;
    }

    ensure_init();

    index = find_file_index(name);
    if (index < 0) {
        return -1;
    }

    g_files[index].used = 0;
    g_files[index].size = 0;

    for (j = 0; j < FS_MAX_FILE_NAME; j++) {
        g_files[index].name[j] = '\0';
    }
    for (j = 0; j < FS_MAX_FILE_SIZE; j++) {
        g_files[index].data[j] = '\0';
    }

    return 0;
}
