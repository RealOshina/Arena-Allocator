#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#define countof(a) (sizeof(a) / sizeof(a[0]))

typedef struct {
    char buffer[100];
    size_t size;
    size_t offset;
} Arena;

void allocate(Arena *a, int size);
void reset(Arena *a);
void show_memory(Arena *a);

int main() {
    Arena a;

    a.size = countof(a.buffer);
    a.offset = 0;

    char input[32];

    printf("Options:\n");
    printf("[1] Allocate\n[2] Reset\n[3] Exit\n");
    printf("> ");

    while (fgets(input, sizeof(input), stdin)) {
        char choice;
        if (sscanf(input, "%c", &choice) == 1) {
            if (choice == '1') {
                int size;

                printf("\nEnter a size: ");
                while (fgets(input, sizeof(input), stdin)) {
                    if (sscanf(input, "%d", &size) == 1) {
                        allocate(&a, size);
                        
                        printf("\n");

                        printf("Memory:\n");
                        show_memory(&a);
                        printf("\n");

                        break;
                    } else {
                        printf("Invalid Input.\n\n");
                        printf("Enter a size: ");
                    }
                }
            } else if (choice == '2') {
                reset(&a);
            } else if (choice == '3') {
                exit(0);
            } else {
                printf("Invalid Input.\n\n");
                printf("> ");
            }
        } else {
            printf("Invalid Input.\n\n");
            printf("> ");
        }

        printf("> ");
    }

    return 0;
}

void allocate(Arena *a, int size) {
    if (a->offset + size > a->size)  {
        printf("Not enough space.\n\n");
        return;
    }

    a->offset += size;

    printf("Size: %zu\n", a->size);
    printf("Offset: %zu\n", a->offset);
}

void reset(Arena *a) {
    a->offset = 0;
}

void show_memory(Arena *a) {
    int bar = 10;
    char character = '#';
    
    int percent = (a->offset * 100) / a->size;
    int character_counts = (a->offset * 10) / bar;
    int blank_counts = bar - character_counts;

    int i;

    printf("[");

    for (i = 0; i < character_counts; i++){
        printf("%c", character);
    }

    for (i = 0; i < blank_counts; i++) {
        printf(".");
    }

    printf("]\n");
    printf("Size: %zu / 100 bytes\nUsed: %d%%\n", a->offset, percent);
}