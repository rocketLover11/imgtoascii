#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

const char ascii_chars[] = "@%#*+=:. ";
const int ascii_chars_len = sizeof(ascii_chars) / sizeof(ascii_chars[0]) - 1;

void convertToAscii(unsigned char* imageData, int width, int height, int channels, int new_width) {
    int new_height = (int)((double)height * new_width / width / 2);

    for (int y = 0; y < new_height; y++) {
        for (int x = 0; x < new_width; x++) {
            int original_x = (int)((double)x * width / new_width);
            int original_y = (int)((double)y * height / new_height);
            int index = (original_y * width + original_x) * channels;

            int r = imageData[index];
            int g = imageData[index + 1];
            int b = imageData[index + 2];

            int intensity = (0.299 * r + 0.587 * g + 0.114 * b);

            int char_index = intensity * ascii_chars_len / 256;

            printf("%c", ascii_chars[char_index]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <image_path>\n", argv[0]);
        return 1;
    }

    int width, height, channels;
    unsigned char *img = stbi_load(argv[1], &width, &height, &channels, 0);

    if (img == NULL) {
        printf("Error loading image\n");
        return 1;
    }

    convertToAscii(img, width, height, channels, 100);

    stbi_image_free(img);

    return 0;
}