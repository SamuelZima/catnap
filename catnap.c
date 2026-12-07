#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define VERSION "v0.4.0"
#define HEAD 5
#define TAIL 5

void usage(void) {
    printf("catnap - a lazy cat that can count\n\n");
    printf("Usage: catnap [-hv] [file ...]\n\n");
    printf("Options:\n");
    printf("\t-h\tShow this help message\n");
    printf("\t-v\tShow version\n");
}

void print_version(void) {
    printf("catnap %s\n", VERSION);
}

void print_footer_rule(char *filename) {
    printf("─────────");
    for (unsigned long i = 0; i < strlen(filename); i++) {
        printf("─");
    }
    printf("─────────\n");
}

void print_file_preview(FILE *file, char *filename, long lines) {
    long current_line = 1;
    char line[2048] = {0};
    bool printed_mark = false;

    // Rewind file to start
    rewind(file);

    // Print header with filename
    printf("──────── %s ────────\n", filename);

    while (fgets(line, sizeof(line), file) != NULL) {
        // Preview: Only print the first few lines (HEAD), and last few lines (TAIL)
        if ((current_line <= HEAD) || (current_line > lines - TAIL)) {
            printf("%4ld │ %s", current_line, line);
        }
        else if (!printed_mark) {
            printf("     ⋮ ... %ld lines hidden ...\n", lines - HEAD - TAIL);
            printed_mark = true;
        }
        current_line++;
    }

    // If the file doesn't end with a newline, print it with newline for pretty formatted output (empty-file safe)
    if (line[0] && line[strlen(line) - 1] != '\n') putchar('\n');

    print_footer_rule(filename);
}

int process_file(char *filename) {
    // File vars
    FILE *input_file = NULL;
    int c = 0;
    int last_c = '\n';
    bool in_word = false;
    // Counters
    long char_count = 0;
    long word_count = 0;
    long line_count = 0;

    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "ERROR: Unable to open '%s' file.\n", filename);
        return 1;
    }

    // Count chars, words and lines in the file
    while ((c = fgetc(input_file)) != EOF) {
        char_count++;
        last_c = c;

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

    // If a file that isn't empty doesn't end with a newline, increment lines.
    if (last_c != '\n') {
        line_count++;
    }

    print_file_preview(input_file, filename, line_count);

    printf("%ld chars · %ld words · %ld lines\n", char_count, word_count, line_count);

    fclose(input_file);
    return 0;
}

int main(int argc, char *argv[]) {
    // Arg parsing vars
    bool help = false;
    bool version = false;
    int opt = 0;
    // Program logic vars
    char *filename = NULL;
    int status = 0;

    // Parse args
    while ((opt = getopt(argc, argv, ":hv")) != -1) {
        switch (opt) {
        case 'h':
            help = true;
            break;
        case 'v':
            version = true;
            break;
        case '?':
            fprintf(stderr, "ERROR: Unknown option -%c\n", optopt);
            usage();
            return 2;
        }
    }

    if (help) {
        usage();
        return 0;
    }
    if (version) {
        print_version();
        return 0;
    }

    // Process every file from positional args
    for (int i = optind; i < argc; i++) {
        filename = argv[i];
        if (process_file(filename) != 0) status = 1;
    }

    return status;
}
