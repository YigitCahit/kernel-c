#include "io.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

static unsigned short* const VGA_MEMORY = (unsigned short*)0xB8000;
static unsigned char g_color = 0x0F;
static int g_row = 0;
static int g_col = 0;
static int g_print_initialized = 0;

static unsigned short vga_entry(char c, unsigned char color) {
    return (unsigned short)c | ((unsigned short)color << 8);
}

static void clear_screen(void) {
    int y;
    int x;
    for (y = 0; y < VGA_HEIGHT; y++) {
        for (x = 0; x < VGA_WIDTH; x++) {
            VGA_MEMORY[y * VGA_WIDTH + x] = vga_entry(' ', g_color);
        }
    }
    g_row = 0;
    g_col = 0;
}

static void ensure_console_initialized(void) {
    if (!g_print_initialized) {
        clear_screen();
        g_print_initialized = 1;
    }
}

static void put_char(char c) {
    ensure_console_initialized();

    if (c == '\n') {
        g_col = 0;
        g_row++;
        if (g_row >= VGA_HEIGHT) {
            g_row = 0;
        }
        return;
    }

    if (c == '\b') {
        if (g_col > 0) {
            g_col--;
        } else if (g_row > 0) {
            g_row--;
            g_col = VGA_WIDTH - 1;
        }
        VGA_MEMORY[g_row * VGA_WIDTH + g_col] = vga_entry(' ', g_color);
        return;
    }

    VGA_MEMORY[g_row * VGA_WIDTH + g_col] = vga_entry(c, g_color);
    g_col++;
    if (g_col >= VGA_WIDTH) {
        g_col = 0;
        g_row++;
        if (g_row >= VGA_HEIGHT) {
            g_row = 0;
        }
    }
}

void print(const char* text) {
    while (*text) {
        put_char(*text);
        text++;
    }
}

static unsigned char inb(unsigned short port) {
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static char scancode_to_ascii(unsigned char scancode) {
    switch (scancode) {
        case 0x02: return '1';
        case 0x03: return '2';
        case 0x04: return '3';
        case 0x05: return '4';
        case 0x06: return '5';
        case 0x07: return '6';
        case 0x08: return '7';
        case 0x09: return '8';
        case 0x0A: return '9';
        case 0x0B: return '0';
        case 0x0C: return '-';
        case 0x0D: return '=';
        case 0x0E: return '\b';
        case 0x10: return 'q';
        case 0x11: return 'w';
        case 0x12: return 'e';
        case 0x13: return 'r';
        case 0x14: return 't';
        case 0x15: return 'y';
        case 0x16: return 'u';
        case 0x17: return 'i';
        case 0x18: return 'o';
        case 0x19: return 'p';
        case 0x1A: return '[';
        case 0x1B: return ']';
        case 0x1C: return '\n';
        case 0x1E: return 'a';
        case 0x1F: return 's';
        case 0x20: return 'd';
        case 0x21: return 'f';
        case 0x22: return 'g';
        case 0x23: return 'h';
        case 0x24: return 'j';
        case 0x25: return 'k';
        case 0x26: return 'l';
        case 0x27: return ';';
        case 0x28: return '\'';
        case 0x29: return '`';
        case 0x2B: return '\\';
        case 0x2C: return 'z';
        case 0x2D: return 'x';
        case 0x2E: return 'c';
        case 0x2F: return 'v';
        case 0x30: return 'b';
        case 0x31: return 'n';
        case 0x32: return 'm';
        case 0x33: return ',';
        case 0x34: return '.';
        case 0x35: return '/';
        case 0x39: return ' ';
        default: return 0;
    }
}

static char keyboard_read_char(void) {
    for (;;) {
        if (inb(0x64) & 1) {
            unsigned char scancode = inb(0x60);

            if (scancode & 0x80) {
                continue;
            }

            {
                char c = scancode_to_ascii(scancode);
                if (c) {
                    return c;
                }
            }
        }
    }
}

void read_input(char* buffer, int max_len) {
    int i = 0;

    if (max_len <= 0) {
        return;
    }

    for (;;) {
        char c = keyboard_read_char();

        if (c == '\n') {
            put_char('\n');
            buffer[i] = '\0';
            return;
        }

        if (c == '\b') {
            if (i > 0) {
                i--;
                put_char('\b');
            }
            continue;
        }

        if (i < (max_len - 1)) {
            buffer[i] = c;
            i++;
            put_char(c);
        }
    }
}
