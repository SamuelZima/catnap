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

int main(int argc, char *argv[]) {
    // File vars
    char *filename = NULL;
    FILE *input_file = NULL;
    int c = 0;
    // Counters
    int char_count = 0;
    int word_count = 0;
    int line_count = 0;
    // Reading time estimate
    double min_estimate = 0.0;

    if (argc < 2) {
        usage();
        return 2;
    }

    for (int i = 1; i < argc; i++) {
        filename = argv[i];
        printf("======== %s ========\n", filename);

        input_file = fopen(filename, "r");
        if (input_file == NULL) {
            fprintf(stderr, "ERROR: Unable to open '%s' file.\n", filename);
            return 1;
        }

        while ((c = fgetc(input_file)) != EOF) {
            char_count++;
            if (c == '\n') line_count++;
            if (line_count < MAX_LINES_TO_PRINT) fputc(c, stdout);
        }

        printf("\n[rest of the file ...]\n\n");

        word_count = (int) round(char_count / C_TO_W_VAL);
        min_estimate = (double) word_count / W_TO_M_VAL;

        if (min_estimate < 1.0) {
            double sec_estimate = min_estimate * MIN_TO_SEC;
            printf("%d chars | %d words | %d lines | ~%.2f seconds read time\n", char_count, word_count, line_count, sec_estimate);
        }
        else {
            printf("%d chars | %d words | %d lines | ~%.2f minutes read time\n", char_count, word_count, line_count, min_estimate);
        }

        char_count = 0;
        word_count = 0;
        line_count = 0;
        fclose(input_file);
    }
    return 0;
}
