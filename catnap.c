#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WORDS_TO_MINS 238
#define HEAD 5
#define TAIL 5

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

void print_file_preview(FILE *file, long lines) {
    long current_line = 0;
    char line[2048] = {0};
    bool printed_mark = false;

    // Rewind file to start
    rewind(file);

    while (fgets(line, sizeof(line), file) != NULL) {
        // Preview: Only print the first few lines (HEAD), and last few lines (TAIL)
        if ((current_line < HEAD) || (current_line >= lines - TAIL)) {
            printf("%s", line);
        }
        else if (!printed_mark) {
            printf("[... other %ld lines ...]\n", lines - HEAD - TAIL);
            printed_mark = true;
        }
        current_line++;
    }
}

int process_file(char *filename) {
    // File vars
    FILE *input_file = NULL;
    int c = 0;
    bool in_word = false;
    FILE *temp_file = tmpfile();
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

        fputc(c, temp_file);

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

    print_file_preview(temp_file, line_count);

    min_estimate = (double) word_count / WORDS_TO_MINS;

    printf("%ld chars | %ld words | %ld lines | ", char_count, word_count, line_count);
    print_time(min_estimate);

    fclose(temp_file);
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
