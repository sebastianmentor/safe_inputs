/* safe_input.c */

#include "safe_input.h"

#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

static inline int u_isspace(unsigned char c) { return isspace(c); }

bool si_read_line(char *buf, size_t size, FILE *stream) {
    if (!buf || size == 0 || !stream) {
        errno = EINVAL;
        return false;
    }

    if (ferror(stream)) {
        return false;
    }

    if (fgets(buf, (int)size, stream) == NULL) {
        /* EOF eller läsfel */
        return false;
    }

    /* Hittades newline? */
    size_t len = strnlen(buf, size);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return true;
    }

    /* Ingen newline => raden var ev. längre än bufferten.
       Släng resten av raden. */
    int ch;
    bool truncated = false;
    while ((ch = fgetc(stream)) != '\n' && ch != EOF) {
        truncated = true;
    }
    if (truncated) {
        errno = ENOBUFS;
        return false;
    }

    /* Exakt på buffertgräns men utan newline och inget mer i strömmen (EOF):
       betraktas som lyckad läsning. */
    return true;
}

bool si_read_line_stdin(char *buf, size_t size) {
    return si_read_line(buf, size, stdin);
}

void si_chomp(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') s[len - 1] = '\0';
}

void si_trim(char *s) {
    if (!s) return;

    char *start = s;
    while (*start && u_isspace((unsigned char)*start)) start++;

    if (start != s) memmove(s, start, strlen(start) + 1);

    size_t len = strlen(s);
    while (len > 0 && u_isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

void si_discard_line(FILE *stream) {
    if (!stream) return;
    int ch;
    while ((ch = fgetc(stream)) != '\n' && ch != EOF) {
        /* släng */
    }
}

bool si_parse_long_base(const char *s, long *out, long min_val, long max_val, int base) {
    if (!s || !out) {
        errno = EINVAL;
        return false;
    }

    /* Kopiera och trimma för att tillåta whitespace */
    size_t n = strlen(s);
    char *tmp = (char *)malloc(n + 1);
    if (!tmp) return false;
    memcpy(tmp, s, n + 1);
    si_trim(tmp);

    if (tmp[0] == '\0') {
        free(tmp);
        errno = EINVAL;
        return false;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(tmp, &end, base);

    if (end == tmp) { /* inget konsumerat */
        free(tmp);
        errno = EINVAL;
        return false;
    }

    /* Hoppa över eventuell trailing whitespace */
    while (*end && u_isspace((unsigned char)*end)) end++;

    if (*end != '\0') { /* skräp kvar */
        free(tmp);
        errno = EINVAL;
        return false;
    }

    if ((errno == ERANGE) || val < min_val || val > max_val) {
        free(tmp);
        errno = ERANGE;
        return false;
    }

    *out = val;
    free(tmp);
    return true;
}

bool si_parse_long(const char *s, long *out, long min_val, long max_val) {
    return si_parse_long_base(s, out, min_val, max_val, 10);
}

bool si_parse_double(const char *s, double *out, double min_val, double max_val) {
    if (!s || !out) {
        errno = EINVAL;
        return false;
    }

    size_t n = strlen(s);
    char *tmp = (char *)malloc(n + 1);
    if (!tmp) return false;
    memcpy(tmp, s, n + 1);
    si_trim(tmp);

    if (tmp[0] == '\0') {
        free(tmp);
        errno = EINVAL;
        return false;
    }

    errno = 0;
    char *end = NULL;
    double val = strtod(tmp, &end);

    if (end == tmp) { /* inget konsumerat */
        free(tmp);
        errno = EINVAL;
        return false;
    }

    while (*end && u_isspace((unsigned char)*end)) end++;

    if (*end != '\0') { /* skräp kvar */
        free(tmp);
        errno = EINVAL;
        return false;
    }

    if (!isfinite(val) || val < min_val || val > max_val) {
        free(tmp);
        errno = ERANGE;
        return false;
    }

    *out = val;
    free(tmp);
    return true;
}

int si_parse_yesno(const char *s) {
    if (!s) return -1;

    size_t n = strlen(s);
    char *tmp = (char *)malloc(n + 1);
    if (!tmp) return -1;
    memcpy(tmp, s, n + 1);
    si_trim(tmp);

    /* Gör gemener */
    for (char *p = tmp; *p; ++p) *p = (char)tolower((unsigned char)*p);

    int res = -1;
    if (strcmp(tmp, "j") == 0 || strcmp(tmp, "ja") == 0 ||
        strcmp(tmp, "y") == 0 || strcmp(tmp, "yes") == 0) {
        res = 1;
    } else if (strcmp(tmp, "n") == 0 || strcmp(tmp, "nej") == 0 ||
               strcmp(tmp, "no") == 0) {
        res = 0;
    }

    free(tmp);
    return res;
}

bool si_read_long(FILE *stream, long *out, long min_val, long max_val) {
    char buf[256];
    if (!si_read_line(buf, sizeof buf, stream)) {
        /* errno kan vara ENOBUFS om trunkering skedde */
        if (errno == 0) errno = EINVAL;
        return false;
    }
    return si_parse_long(buf, out, min_val, max_val);
}

bool si_read_double(FILE *stream, double *out, double min_val, double max_val) {
    char buf[256];
    if (!si_read_line(buf, sizeof buf, stream)) {
        if (errno == 0) errno = EINVAL;
        return false;
    }
    return si_parse_double(buf, out, min_val, max_val);
}
