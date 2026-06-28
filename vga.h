// vga.h
#ifndef VGA_H
#define VGA_H
#include "utils.h"

#define VGA_ADDRESS 0xB8000
#define VGA_COLS 80
#define VGA_ROWS 25

// Hardware Color Codes
#define COLOR_GREEN       0x0A
#define COLOR_LIGHT_BLUE  0x09
#define COLOR_WHITE       0x0F
#define COLOR_GREY        0x07
#define COLOR_RED         0x0C

uint16_t* vga_buffer = (uint16_t*)VGA_ADDRESS;
int vga_col = 0;
int vga_row = 0;

void clear_screen() {
    for (int y = 0; y < VGA_ROWS; y++) {
        for (int x = 0; x < VGA_COLS; x++) {
            vga_buffer[y * VGA_COLS + x] = (COLOR_GREY << 8) | ' ';
        }
    }
    vga_col = 0;
    vga_row = 0;
}

void print_char(char c, uint8_t color) {
    if (c == '\n') {
        vga_col = 0;
        vga_row++;
        if (vga_row >= VGA_ROWS) {
            clear_screen(); // Prevents crashing when text reaches bottom
        }
        return;
    }
    
    vga_buffer[vga_row * VGA_COLS + vga_col] = (color << 8) | c;
    vga_col++;
    
    if (vga_col >= VGA_COLS) {
        vga_col = 0;
        vga_row++;
        if (vga_row >= VGA_ROWS) {
            clear_screen();
        }
    }
}

void print_str(const char* str, uint8_t color) {
    for (int i = 0; str[i] != '\0'; i++) {
        print_char(str[i], color);
    }
}
#endif