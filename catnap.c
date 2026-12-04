#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WORDS_TO_MINS 238
#define MAX_LINES_TO_PRINT 5

void usage() {
    printf("catnap\n\n");
    printf("Usage: catnap <file> [file ...]\n");
}

void print_time(double mins) {
    long rounded_mins = (long) round(mins);

    if (rounded_mins <= 1) {
        printf("< 1m read time\n");
    }
    else {
        printf("~%ldm read time\n", rounded_mins);
    }
}

int process_file(char *filename) {
    // File vars
    FILE *input_file = NULL;
    int c = 0;
    bool in_word = false;
    // Counters
    long char_count = 0;
    long word_count = 0;
    long line_count = 0;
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

        // Preview: print only the first few lines
        if (line_count < MAX_LINES_TO_PRINT) {
            fputc(c, stdout);
        }

        if (c == '\n') {
            line_count++;
        }

        // A word starts at the first non-space char after whitespace
        if (isspace(c)) {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            word_count++;
        }
    }

    printf("[rest of the file ...]\n\n");

    min_estimate = (double) word_count / WORDS_TO_MINS;

    printf("%ld chars | %ld words | %ld lines | ", char_count, word_count, line_count);
    print_time(min_estimate);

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
