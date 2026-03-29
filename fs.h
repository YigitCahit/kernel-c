#ifndef FS_H
#define FS_H

#define FS_MAX_FILES 16
#define FS_MAX_FILE_NAME 32
#define FS_MAX_FILE_SIZE 256

void fs_init(void);
int fs_write_file(const char* name, const char* data);
int fs_read_file(const char* name, char* out, int out_size);
int fs_delete_file(const char* name);

#endif
