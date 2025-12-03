#include <stdio.h>
#include <errno.h>
#include "safe_input.h"

int main(void) {
    printf("Skriv ett heltal [0..100]: ");
    long x;
    if (!si_read_long(stdin, &x, 0, 100)) {
        perror("Fel");
        return 1;
    }

    printf("Skriv ett tal (double) [-1.0..1.0]: ");
    double y;
    if (!si_read_double(stdin, &y, -1.0, 1.0)) {
        perror("Fel");
        return 1;
    }

    printf("Fortsätta? (ja/nej): ");
    char line[64];
    if (!si_read_line_stdin(line, sizeof line)) {
        perror("Fel");
        return 1;
    }
    int yn = si_parse_yesno(line);
    if (yn < 0) {
        fprintf(stderr, "Ogiltigt svar.\n");
        return 1;
    }

    printf("Du skrev: x=%ld, y=%f, fortsätt=%s\n", x, y, yn ? "ja" : "nej");
    return 0;
}
