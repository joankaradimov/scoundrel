/* cut.c: makes one object of the parts that are not written again, out of your own copy of the original program file.

     cut PROGRAM LIST OUT

   PROGRAM is "Rogue Squadron.EXE", version 1.2; LIST is one of the lists beside this file, which say where a part stands
   and what is named in it; OUT is the object, or the resource file, that the linker takes. The program file is only read.
   CMakeLists.txt builds this and runs it once for each list. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

enum { SYM_EXTERNAL = 2, SYM_STATIC = 3, TYPE_FUNCTION = 0x20, REL_ADDRESS = 6, REL_DISTANCE = 20, NAME = 512 };

typedef struct { char name[9]; u32 flags, start, size; u8 *data; u32 nrefs, raw_at, refs_at; } section;
typedef struct { char *name; u32 value; int section, type; } symbol;      /* section: from 1; 0 = another object's */
typedef struct { u32 at, type; int section; char *name; } ref;
typedef struct { u8 *p; size_t n, room; } bytes;

static const char *list_name;
static int line_no;
static bytes program;
static section *sections;
static symbol *symbols;
static ref *refs;
static int nsections, nsymbols, nrefs;

static _Noreturn void fail(const char *format, ...)
{
    va_list a;
    fprintf(stderr, "%s(%d): error: ", list_name, line_no);
    va_start(a, format);
    vfprintf(stderr, format, a);
    va_end(a);
    fputc('\n', stderr);
    exit(1);
}

static void *grown(void *p, int n, size_t each)      /* room for one more than n, doubled at each power of two */
{
    if ((n & (n - 1)) == 0 && !(p = realloc(p, (n ? 2 * (size_t)n : 1) * each)))
        fail("out of memory");
    return p;
}

static void put(bytes *b, const void *p, size_t n)
{
    if (b->n + n > b->room) {
        b->room = 2 * (b->n + n);
        if (!(b->p = realloc(b->p, b->room)))
            fail("out of memory");
    }
    if (p)
        memcpy(b->p + b->n, p, n);
    else
        memset(b->p + b->n, 0, n);
    b->n += n;
}
static void put16(bytes *b, u32 v) { u16 x = (u16)v; put(b, &x, 2); }
static void put32(bytes *b, u32 v) { put(b, &v, 4); }
static void align4(bytes *b) { put(b, NULL, (0 - b->n) & 3); }

static u16 get16(size_t at) { u16 v = 0; if (at + 2 <= program.n) memcpy(&v, program.p + at, 2); return v; }
static u32 get32(size_t at) { u32 v = 0; if (at + 4 <= program.n) memcpy(&v, program.p + at, 4); return v; }

static u32 crc32(const u8 *p, u32 n)
{
    u32 c = 0xffffffff;
    while (n--) {
        c ^= *p++;
        for (int i = 0; i < 8; i++)
            c = c >> 1 ^ (0xedb88320 & (0 - (c & 1)));
    }
    return ~c;
}

static void read_program(const char *path)
{
    FILE *f = fopen(path, "rb");
    long n;
    if (!f || fseek(f, 0, SEEK_END) || (n = ftell(f)) < 0)
        fail("%s cannot be read", path);
    put(&program, NULL, (size_t)n);
    rewind(f);
    if (fread(program.p, 1, (size_t)n, f) != (size_t)n)
        fail("%s cannot be read", path);
    fclose(f);
    if (get16(0) != 0x5a4d || get32(get32(0x3c)) != 0x4550 || get16(get32(0x3c) + 4) != 0x14c)
        fail("%s is no 32-bit Windows program", path);
}

/* the n bytes the program has at an address, once they are known to be the ones the list was made from */
static const u8 *image(u32 address, u32 n, const char *crc)
{
    size_t pe = get32(0x3c), row = pe + 24 + get16(pe + 20);
    u32 rva = address - get32(pe + 52);
    for (int i = get16(pe + 6); i > 0; i--, row += 40) {
        u32 at = get32(row + 12), size = get32(row + 16);
        if (rva >= at && rva - at <= size && n <= size - (rva - at) && (size_t)get32(row + 20) + size <= program.n) {
            const u8 *p = program.p + get32(row + 20) + (rva - at);
            if (crc32(p, n) == strtoul(crc, NULL, 16))
                return p;
            break;
        }
    }
    fail("the program file is another one: it has other bytes at 0x%x. It has to be Rogue Squadron.EXE, version 1.2", address);
}

static int symbol_index(const char *name)          /* in the table, where each section's own symbol takes two places */
{
    for (int i = 0; i < nsymbols; i++)
        if (!strcmp(symbols[i].name, name))
            return 2 * nsections + i;
    fail("no symbol %s in the list", name);
}

static void put_name(bytes *b, bytes *strings, const char *name)
{
    size_t n = strlen(name);
    if (n <= 8) {
        put(b, name, n);
        put(b, NULL, 8 - n);
    } else {
        put32(b, 0);
        put32(b, (u32)strings->n);
        put(strings, name, n + 1);
    }
}

static void write_object(bytes *b)
{
    bytes strings = {0};
    u32 at = 20 + 40 * nsections, n;
    int next = 0;
    for (int i = 0; i < nsections; i++) {
        section *s = &sections[i];
        if (s->data) {
            s->raw_at = at;
            at = (at + s->size + 3) & ~3u;
        }
        if (s->nrefs >= 0xffff)
            fail("too many fields in one section");
        if (s->nrefs) {
            s->refs_at = at;
            at += 10 * s->nrefs;
        }
    }
    put16(b, 0x14c); put16(b, nsections); put32(b, 0); put32(b, at); put32(b, 2 * nsections + nsymbols); put32(b, 0);
    for (int i = 0; i < nsections; i++) {
        section *s = &sections[i];
        n = (u32)strlen(s->name);
        put(b, s->name, n); put(b, NULL, 8 - n);
        put32(b, 0); put32(b, 0); put32(b, s->size); put32(b, s->raw_at); put32(b, s->refs_at); put32(b, 0);
        put16(b, s->nrefs); put16(b, 0); put32(b, s->flags);
    }
    for (int i = 0; i < nsections; i++) {
        section *s = &sections[i];
        if (s->data) {
            put(b, s->data, s->size);
            align4(b);
        }
        for (u32 k = 0; k < s->nrefs; k++, next++) {
            put32(b, refs[next].at - s->start); put32(b, symbol_index(refs[next].name)); put16(b, refs[next].type);
        }
    }
    put(&strings, NULL, 4);
    for (int i = 0; i < nsections; i++) {
        section *s = &sections[i];
        put_name(b, &strings, s->name);
        put32(b, 0); put16(b, i + 1); put16(b, 0); put(b, "\3\1", 2);         /* static, with one record more: */
        put32(b, s->size); put16(b, s->nrefs); put16(b, 0); put32(b, 0); put16(b, i + 1); put(b, NULL, 4);
    }
    for (int i = 0; i < nsymbols; i++) {
        put_name(b, &strings, symbols[i].name);
        put32(b, symbols[i].value); put16(b, symbols[i].section); put16(b, symbols[i].type); put(b, "\2\0", 2);      /* external */
    }
    n = (u32)strings.n;
    memcpy(strings.p, &n, 4);
    put(b, strings.p, strings.n);
}

static void put_resource(bytes *b, u32 type, u32 name, u32 language, u32 flags, const u8 *p, u32 n)
{
    put32(b, n); put32(b, 32);
    put16(b, 0xffff); put16(b, type); put16(b, 0xffff); put16(b, name);
    put32(b, 0); put16(b, flags); put16(b, language); put32(b, 0); put32(b, 0);
    put(b, p, n);
    align4(b);
}

static section *new_section(const char *name, u32 flags, u32 start, u32 size, const u8 *data)
{
    section *s = &(sections = grown(sections, nsections, sizeof *sections))[nsections];
    memset(s, 0, sizeof *s);
    nsections++;
    if (strlen(name) > 8)
        fail("a section's name is too long");
    strcpy(s->name, name);
    s->flags = flags; s->start = start; s->size = size;
    if (data) {
        if (!(s->data = malloc(size)))
            fail("out of memory");
        memcpy(s->data, data, size);
    }
    return s;
}

static void new_symbol(const char *name, u32 value, int of, char kind)
{
    symbol *s = &(symbols = grown(symbols, nsymbols, sizeof *symbols))[nsymbols++];
    s->name = _strdup(name); s->value = value; s->section = of; s->type = kind == 'f' ? TYPE_FUNCTION : 0;
}

int main(int argc, char **argv)
{
    static char line[2 * NAME], name[NAME], word[NAME];
    bytes out = {0};
    int resources = 0, minus;
    u32 a, b, c, d, e, n;
    char kind;
    FILE *f;

    if (argc != 4) {
        fputs("cut PROGRAM LIST OUT\n", stderr);
        return 2;
    }
    list_name = argv[2];
    read_program(argv[1]);
    if (!(f = fopen(argv[2], "r")))
        fail("the list cannot be read");
    while (fgets(line, sizeof line, f)) {
        section *s = nsections ? &sections[nsections - 1] : NULL;
        line_no++;
        if (*line == '#' || *line == '\n') {
        } else if (sscanf(line, "section %511s %x %x %u %511s", name, &a, &b, &c, word) == 5) {
            new_section(name, a, b, c, *word == '-' ? NULL : image(b, c, word));
        } else if (sscanf(line, "fill %511s %x %u %511s", name, &a, &b, word) == 4) {
            s = new_section(name, a, 0, b, NULL);
            if (*word != '-' && (s->data = malloc(b)))
                memset(s->data, (int)strtoul(word, NULL, 16), b);
        } else if (s && sscanf(line, "def %511s %x %c", name, &a, &kind) == 3 && a - s->start <= s->size) {
            new_symbol(name, a - s->start, nsections, kind);
        } else if (sscanf(line, "use %511s %c", name, &kind) == 2) {
            new_symbol(name, 0, 0, kind);
        } else if (s && s->data && sscanf(line, "ref %x %c %511s %511s", &a, &kind, name, word) == 4 && s->size >= 4 && a - s->start <= s->size - 4) {
            ref *r = &(refs = grown(refs, nrefs, sizeof *refs))[nrefs++];
            r->at = a; r->type = kind == 'r' ? REL_DISTANCE : REL_ADDRESS; r->section = nsections; r->name = _strdup(name);
            s->nrefs++;
            minus = *word == '-';
            b = strtoul(word + minus, NULL, 16);
            b = minus ? 0 - b : b;
            memcpy(s->data + (a - s->start), &b, 4);
        } else if (sscanf(line, "resource %u %u %u %x %x %u %511s", &a, &b, &c, &d, &e, &n, word) == 7) {
            if (!resources++)
                put_resource(&out, 0, 0, 0, 0, NULL, 0);                    /* every resource file starts with an empty one */
            put_resource(&out, a, b, c, d, image(e, n, word), n);
        } else {
            fail("not understood: %s", line);
        }
    }
    fclose(f);
    if (!resources)
        write_object(&out);
    if (!(f = fopen(argv[3], "wb")) || fwrite(out.p, 1, out.n, f) != out.n || fclose(f))
        fail("%s cannot be written", argv[3]);
    return 0;
}
