// kernel.c
#include "vga.h"
#include "keyboard.h"
#include "utils.h"

// Creates a realistic loading delay
void sleep(uint32_ t count) {
    volatile uint32_t i = count;
    while (i > 0) {
        i--;
    }
}


void print_splash_screen() {
    clear_screen();
    // Sierra Leone National Color Theme Logo
    print_str("   _____ _        ____   _____ \n", COLOR_GREEN);
    print_str("  / ____| |      / __ \\ / ____|\n", COLOR_GREEN);
    print_str(" | (___ | |     | |  | | (___  \n", COLOR_WHITE);
    print_str("  \\___ \\| |     | |  | |\\___ \\ \n", COLOR_WHITE);
    print_str("  ____) | |____ | |__| |____) |\n", COLOR_LIGHT_BLUE);
    print_str(" |_____/|______| \\____/|_____/ \n\n", COLOR_LIGHT_BLUE);
    
    print_str("============================================================\n", COLOR_WHITE);
    print_str("  SIERRA LEONE OPERATING SYSTEM (SLeOS) v1.0\n", COLOR_GREEN);
    print_str("  Built by Limkokwing University Students - ICT Faculty\n", COLOR_LIGHT_BLUE);
    print_str("============================================================\n\n", COLOR_WHITE);
}

void show_help() {
    print_str("\n--- AVAILABLE COMMANDS ---\n", COLOR_GREEN);
    print_str("  help      - Display this information menu\n", COLOR_WHITE);
    print_str("  sdg       - Local Computing Challenges & SDG Impact\n", COLOR_WHITE);
    print_str("  mem       - View RAM Resource Allocation Status\n", COLOR_WHITE);
    print_str("  clear     - Refresh and clear terminal interface\n", COLOR_WHITE);
    print_str("  halt      - Safely power down system operations\n\n", COLOR_WHITE);
}

void show_sdg() {
    print_str("\n--- SLeOS & SUSTAINABLE DEVELOPMENT GOALS ---\n", COLOR_GREEN);
    print_str("[SDG 4 - Quality Education]: High accessibility for low-spec labs.\n", COLOR_WHITE);
    print_str("[SDG 9 - Innovation]: Proof-of-concept local software ecosystem.\n", COLOR_WHITE);
    print_str("[SDG 10 - Reduced Inequality]: Free open-source local OS alternative.\n\n", COLOR_WHITE);
}

void show_mem() {
    print_str("\n--- SYSTEM MEMORY MAP (Active RAM Frames) ---\n", COLOR_GREEN);
    // Visual Simulator Output Layout
    print_str("  [KERNEL]: [X][X][X][X] \n", COLOR_RED);
    print_str("  [FREE]  : [ ][ ][ ][ ][ ][ ][ ][ ][ ][ ][ ][ ] \n\n", COLOR_GREEN);
    print_str("  Summary: 4 Frames Occupied | 12 Frames Free for Allocation.\n\n", COLOR_WHITE);
}

void kernel_main() {
    print_splash_screen();
    
    // Simulating boot checklist items sequentially
    print_str("[BOOT] Initializing core RAM registers... ", COLOR_WHITE);
    sleep(40000000);
    print_str("SUCCESS\n", COLOR_GREEN);
    
    print_str("[BOOT] Mounting localized mini-file system... ", COLOR_WHITE);
    sleep(40000000);
    print_str("SUCCESS\n", COLOR_GREEN);
    
    print_str("[BOOT] Binding standard I/O driver streams... ", COLOR_WHITE);
    sleep(40000000);
    print_str("SUCCESS\n\n", COLOR_GREEN);
    
    print_str("Initialization complete. Enter 'help' inside terminal prompt.\n\n", COLOR_LIGHT_BLUE);

    char command_buffer[256];
    int buffer_index = 0;

    while (1) {
        print_str("sleos> ", COLOR_GREEN);
        buffer_index = 0;

        while (1) {
            char key = get_key();
            
            if (key == '\n') {
                print_char('\n', COLOR_WHITE);
                command_buffer[buffer_index] = '\0';
                break;
            } else if (key == '\b' && buffer_index > 0) {
                buffer_index--;
                vga_col--;
                print_char(' ', COLOR_WHITE);
                vga_col--; 
            } else if (key > 0 && key != '\b') {
                if (buffer_index < 255) {
                    command_buffer[buffer_index] = key;
                    buffer_index++;
                    print_char(key, COLOR_WHITE);
                }
            }
        }

        if (buffer_index > 0) {
            if (strcmp(command_buffer, "help") == 0) {
                show_help();
            } else if (strcmp(command_buffer, "sdg") == 0) {
                show_sdg();
            } else if (strcmp(command_buffer, "mem") == 0) {
                show_mem();
            } else if (strcmp(command_buffer, "clear") == 0) {
                print_splash_screen();
            } else if (strcmp(command_buffer, "halt") == 0) {
                print_str("\nSystem halted safely.", COLOR_RED);
                while(1) { __asm__ volatile("hlt"); }
            } else {
                print_str("\nCommand reference unknown. Try 'help'.\n\n", COLOR_RED);
            }
        }
    }
}