// keyboard.h
#ifndef KEYBOARD_H
#define KEYBOARD_H
#include "utils.h"

const char scancode_to_ascii[] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
};

char get_key() {
    uint8_t status;
    uint8_t scancode;
    
    do {
        status = inb(0x64);
    } while ((status & 1) == 0);
    
    scancode = inb(0x60);
    
    if (scancode & 0x80) {
        return 0; // Key released
    }
    
    return scancode_to_ascii[scancode];
}
#endif