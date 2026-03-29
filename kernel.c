// kernel.c

#include "io.h"
#include "fs.h"

void kernel_main(void);

void _start(void) {
    kernel_main();
    while (1) {
    }
}

void kernel_main(void) {
    char line[64];
    char file_buf[128];

    fs_init();

    print("Hello, Dunya!\n");
    print("Klavye girisi hazir.\n");
    print("Dosya kutuphanesi hazir (RAM tabanli).\n\n");

    while (1) {
        print("Yaz: ");
        read_input(line, sizeof(line));
        fs_write_file("not.txt", line);

        print("Kaydedildi -> not.txt\n");
        print("Okundu    -> ");
        if (fs_read_file("not.txt", file_buf, sizeof(file_buf)) >= 0) {
            print(file_buf);
        } else {
            print("(okunamadi)");
        }
        print("\n");
    }
}