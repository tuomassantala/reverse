#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void free_lines(char **lines, size_t count) {
    if (!lines) return;
    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
}

int main(int argc, char *argv[]) {
    FILE *in = NULL;
    FILE *out = NULL;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc == 1) {
        in = stdin;
        out = stdout;
    } else if (argc == 2) {
        in = fopen(argv[1], "r");
        if (in == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
        out = stdout;
    } else {
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        in = fopen(argv[1], "r");
        if (in == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }

        out = fopen(argv[2], "w");
        if (out == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(in);
            exit(1);
        }
    }

    size_t capacity = 16;
    size_t count = 0;
    char **lines = malloc(capacity * sizeof(char *));
    if (lines == NULL) {
        fprintf(stderr, "malloc failed\n");
        if (in && in != stdin) fclose(in);
        if (out && out != stdout) fclose(out);
        exit(1);
    }

    char *line = NULL;
    size_t buf_len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &buf_len, in)) != -1) {
        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            char **tmp = realloc(lines, new_capacity * sizeof(char *));
            if (tmp == NULL) {
                fprintf(stderr, "malloc failed\n");
                free(line);
                free_lines(lines, count);
                if (in && in != stdin) fclose(in);
                if (out && out != stdout) fclose(out);
                exit(1);
            }
            lines = tmp;
            capacity = new_capacity;
        }

        char *copy = malloc((size_t)nread + 1);
        if (copy == NULL) {
            fprintf(stderr, "malloc failed\n");
            free(line);
            free_lines(lines, count);
            if (in && in != stdin) fclose(in);
            if (out && out != stdout) fclose(out);
            exit(1);
        }

        memcpy(copy, line, (size_t)nread + 1);
        lines[count++] = copy;
    }

    free(line);

    for (ssize_t i = (ssize_t)count - 1; i >= 0; i--) {
        fprintf(out, "%s", lines[i]);
    }

    free_lines(lines, count);
    if (in && in != stdin) fclose(in);
    if (out && out != stdout) fclose(out);

    return 0;
}
