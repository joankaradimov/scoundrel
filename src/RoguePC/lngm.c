#include "rs3d_decls.h"

/* lngm: the game's translation table, read from "lngm.dat" (lines of KEY<tab>text), and the lookup of
   "\KEY\default" texts in it. */

/* The runtime's <ctype.h> classification bits and tests, which the code expands inline
   (MB_CUR_MAX is __mb_cur_max).
   note: c is a signed char here, so one from 0x80 up indexes _pctype below its first entries. */
#ifndef _DIGIT
#define _DIGIT 0x4
#endif
#ifndef _HEX
#define _HEX 0x80
#endif
#ifndef isdigit
#define isdigit(c) (__mb_cur_max > 1 ? _isctype((c), _DIGIT) : _pctype[(int)(c)] & _DIGIT)
#endif
#ifndef isxdigit
#define isxdigit(c) (__mb_cur_max > 1 ? _isctype((c), _HEX) : _pctype[(int)(c)] & _HEX)
#endif

/* fseek's origins */
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Reads a translation file into lngm_text and builds the sorted line table lngm_lines. The file has lines of KEY<tab>text; behind an "RCNE" header each of its bytes is XORed with 0xdd. Returns 1, or 0 when the file does not open. */
int __cdecl lngm_Load(char *file)
{
    FILE *stream;
    int i;
    char *tab;
    char *end;
    int magic;
    long size;
    char *line;
    int index;

    lngm_num_lines = 0;
    stream = fopen(file, "rb");
    if (stream == NULL) {
        return 0;
    }
    fread(&magic, sizeof(magic), 1, stream);
    fseek(stream, 0, SEEK_END);
    size = ftell(stream);
    fseek(stream, 0, SEEK_SET);
    lngm_text = malloc(size + 1); /* the original leaves no room for an end mark */
    fread(lngm_text, size, 1, stream);
    fclose(stream);
    if (magic == 0x454e4352) { /* "RCNE": the text after it is XORed with 0xdd */
        size -= 4;
        for (i = 0; i < size; i++) {
            lngm_text[i] = lngm_text[i + 4] ^ 0xdd;
        }
    }

    lngm_text[size] = '\0'; /* not in the original */

    /* Count the lines: each ends at a run of '\r' and '\n'. */
    line = lngm_text;
    do {
        while (line < lngm_text + size && *line != '\r' && *line != '\n') {
            line++;
        }
        if (line < lngm_text + size) {
            while (line < lngm_text + size && (*line == '\r' || *line == '\n')) {
                line++;
            }
        }
        lngm_num_lines++;
    } while (line < lngm_text + size - 1);

    /* Cut the text into its lines in place, the same way: each line is unescaped, the tab after
       its key ends the key (its text follows the key's terminator), and the key is upper-cased. */
    lngm_lines = malloc(lngm_num_lines * sizeof(char *));
    line = lngm_text;
    index = 0;
    do {
        end = line;
        while (end < lngm_text + size && *end != '\r' && *end != '\n') {
            end++;
        }
        if (end < lngm_text + size) {
            while (end < lngm_text + size && (*end == '\r' || *end == '\n')) {
                *end = '\0';
                end++;
            }
        }
        /* note: a last line with no line break after it has no terminator inside the buffer, and
           lngm_UnescapeString goes on past its end, up to the next zero byte */
        lngm_UnescapeString(line, line);
        tab = strchr(line, '\t');
        if (tab != NULL) {
            *tab = '\0';
        }
        _strupr(line);
        lngm_lines[index] = line;
        index++;
        line = end;
    } while (line < lngm_text + size - 1);
    qsort(lngm_lines, lngm_num_lines, sizeof(char *), lngm_CompareKeys);
    return 1;
}

/* qsort/bsearch comparator of lngm_lines: strcmp of the two keys. */
int __cdecl lngm_CompareKeys(void *a, void *b)
{
    return strcmp(*(char **)a, *(char **)b);
}

/* Frees lngm_text and lngm_lines. */
void __cdecl lngm_Free(void)
{
    /* note: neither pointer is reset to NULL, so a second call frees them again */
    if (lngm_text != NULL) {
        free(lngm_text);
    }
    if (lngm_lines != NULL) {
        free(lngm_lines);
    }
}

/* Translates a "\KEY\default" text through the loaded language table: returns the key's translation, the default text when the table or the key is missing (the whole text when the translation is empty), and other texts unchanged. */
char * __cdecl lngm_Translate(char *text)
{
    char *translation;
    char *key;
    char key_buf[256];
    char **found;
    char *slash;
    char *default_text;

    key = key_buf;
    if (text == NULL) {
        return text;
    }
    if (*text == '\0') {
        return text;
    }
    if (*text != '\\') {
        return text;
    }
    /* note: with no second '\\' strchr returns NULL, and default_text is (char *)1 */
    default_text = strchr(text + 1, '\\') + 1;
    if (lngm_text == NULL) {
        return default_text;
    }
    /* note: a key of 254 characters or more leaves key_buf with no terminator */
    strncpy(key_buf, text + 1, 254);
    slash = strchr(key_buf, '\\');
    if (slash != NULL) {
        *slash = '\0';
    }
    _strupr(key_buf);
    found = bsearch(&key, lngm_lines, lngm_num_lines, sizeof(char *), lngm_CompareKeys);
    if (found == NULL) {
        return default_text;
    }
    /* the line's text follows its key's terminator */
    translation = *found + strlen(*found) + 1;
    if (*translation == '\0') {
        /* note: an empty translation returns the whole text, its "\KEY\" included, not default_text */
        return text;
    }
    return translation;
}

/* Copies src to dst, decoding C escape sequences (\a \b \f \n \r \t \v \\ \? \' \", \x with hex digits, three octal digits), and returns the decoded length; lngm_Load runs it in place on each line of the translation file. */
int __cdecl lngm_UnescapeString(char *dst, char *src)
{
    char *start;
    uchar octal;
    int i;
    uchar hex;

    start = dst;
    while (*src != '\0') {
        switch (*src) {
        case '\\':
            if (isdigit(src[1])) {
                /* note: a decimal digit starts three octal digits, and only the first is tested */
                for (i = 1, octal = 0; i < 4; i++) {
                    octal <<= 3;
                    octal |= src[i] - '0';
                }
                *dst++ = octal;
                src += 4;
            } else {
                switch (src[1]) {
                case 'x':
                case 'X':
                    hex = 0;
                    if (isxdigit(src[2]) && isxdigit(src[3])) {
                        hex = (uchar)((isdigit(src[2]) ? src[2] - '0' : tolower(src[2]) - 'a' + 10) << 4);
                        hex |= isdigit(src[3]) ? src[3] - '0' : tolower(src[3]) - 'a' + 10;
                        *dst++ = hex;
                        src += 4;
                    } else if (isdigit(src[2])) {
                        /* note: one digit after \x is decoded only when it is decimal (isdigit, not
                           isxdigit), so the letter branch here is never taken */
                        hex = (uchar)(isdigit(src[2]) ? src[2] - '0' : tolower(src[2]) - 'a' + 10);
                        *dst++ = hex;
                        src += 3;
                    } else {
                        src++;
                    }
                    break;
                case 'a':
                    *dst++ = '\a';
                    src += 2;
                    break;
                case 'b':
                    *dst++ = '\b';
                    src += 2;
                    break;
                case 'f':
                    *dst++ = '\f';
                    src += 2;
                    break;
                case 'n':
                    *dst++ = '\n';
                    src += 2;
                    break;
                case 'r':
                    *dst++ = '\r';
                    src += 2;
                    break;
                case 't':
                    *dst++ = '\t';
                    src += 2;
                    break;
                case 'v':
                    *dst++ = '\v';
                    src += 2;
                    break;
                case '\\':
                    *dst++ = '\\';
                    src += 2;
                    break;
                case '?':
                    *dst++ = '?';
                    src += 2;
                    break;
                case '\'':
                    *dst++ = '\'';
                    src += 2;
                    break;
                case '"':
                    *dst++ = '"';
                    src += 2;
                    break;
                default:
                    /* an unknown escape: the backslash is dropped, the character after it is copied next */
                    src++;
                    break;
                }
            }
            break;
        default:
            *dst++ = *src++;
            break;
        }
    }
    *dst = '\0';
    return dst - start;
}
