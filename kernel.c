// kernel.c

#include "io.h"

void kernel_main(void);

void _start(void) {
    kernel_main();
    while (1) {
    }
}

void kernel_main(void) {
    char line[64];

    print("Hello, Dunya!\n");
    print("Klavye girisi hazir.\n\n");

    while (1) {
        print("Yaz: ");
        read_input(line, sizeof(line));
        print(line);
        print("\n");
    }
}