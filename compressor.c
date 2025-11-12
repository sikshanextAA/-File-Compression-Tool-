#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compressFile(const char* inputFile, const char* outputFile);
void decompressFile(const char* inputFile, const char* outputFile);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  To compress:   %s -c <input_file> <output_file>\n", argv[0]);
        fprintf(stderr, "  To decompress: %s -d <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-c") == 0) {
        printf("Compressing '%s' to '%s'...\n", argv[2], argv[3]);
        compressFile(argv[2], argv[3]);
        printf("Compression complete.\n");
    } else if (strcmp(argv[1], "-d") == 0) {
        printf("Decompressing '%s' to '%s'...\n", argv[2], argv[3]);
        decompressFile(argv[2], argv[3]);
        printf("Decompression complete.\n");
    } else {
        fprintf(stderr, "Error: Invalid option '%s'. Use '-c' or '-d'.\n", argv[1]);
        return 1;
    }

    return 0;
}

// Compresses a file using Run-Length Encoding
void compressFile(const char* inputFile, const char* outputFile) {
    FILE *in = fopen(inputFile, "rb"); // Read in binary mode
    if (!in) {
        perror("Error opening input file");
        exit(1);
    }

    FILE *out = fopen(outputFile, "wb"); // Write in binary mode
    if (!out) {
        perror("Error opening output file");
        fclose(in);
        exit(1);
    }

    int currentChar;
    int lastChar = -1;
    unsigned char count = 0;

    while ((currentChar = fgetc(in)) != EOF) {
        if (lastChar == -1) { // First character
            lastChar = currentChar;
            count = 1;
        } else if (currentChar == lastChar && count < 255) {
            count++;
        } else {
            // Write the run to the output file
            fputc(count, out);
            fputc(lastChar, out);
            // Start a new run
            lastChar = currentChar;
            count = 1;
        }
    }

    // Write the last run
    if (lastChar != -1) {
        fputc(count, out);
        fputc(lastChar, out);
    }

    fclose(in);
    fclose(out);
}

// Decompresses a file compressed with RLE
void decompressFile(const char* inputFile, const char* outputFile) {
    FILE *in = fopen(inputFile, "rb");
    if (!in) {
        perror("Error opening input file");
        exit(1);
    }

    FILE *out = fopen(outputFile, "wb");
    if (!out) {
        perror("Error opening output file");
        fclose(in);
        exit(1);
    }

    int count;
    int dataChar;

    // Read pairs of (count, character)
    while ((count = fgetc(in)) != EOF) {
        dataChar = fgetc(in);
        if (dataChar == EOF) {
            break; // Should not happen in a valid file, but good practice
        }

        for (int i = 0; i < count; i++) {
            fputc(dataChar, out);
        }
    }

    fclose(in);
    fclose(out);
}