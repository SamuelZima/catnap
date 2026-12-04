#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define C_TO_W_VAL 5.75
#define W_TO_M_VAL 238
#define MIN_TO_SEC 60
#define MAX_LINES_TO_PRINT 5

void usage() {
    printf("catnap\n\n");
    printf("Usage: catnap <file> [file ...]\n");
}

int process_file(char *filename) {
    // File vars
    FILE *input_file = NULL;
    int c = 0;
    // Counters
    int char_count = 0;
    int word_count = 0;
    int line_count = 0;
    // Reading time estimate
    double min_estimate = 0.0;

    printf("======== %s ========\n", filename);

    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "ERROR: Unable to open '%s' file.\n", filename);
        return 1;
    }

    while ((c = fgetc(input_file)) != EOF) {
        char_count++;
        if (line_count <= MAX_LINES_TO_PRINT) fputc(c, stdout);
        if (c == '\n') line_count++;
    }

    printf("[rest of the file ...]\n\n");

    word_count = (int) round(char_count / C_TO_W_VAL);
    min_estimate = (double) word_count / W_TO_M_VAL;

    printf("%d chars | %d words | %d lines | ~%.2f minutes read time\n", char_count, word_count, line_count, min_estimate);

    fclose(input_file);
    return 0;
}

int main(int argc, char *argv[]) {
    char *filename = NULL;
    int success = 0;

    if (argc < 2) {
        usage();
        return 2;
    }

    for (int i = 1; i < argc; i++) {
        filename = argv[i];
        success = process_file(filename);
        if (success != 0) continue;
    }
    return 0;
}
