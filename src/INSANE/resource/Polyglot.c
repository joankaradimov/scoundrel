#include "rs3d_decls.h"

/* polyglot.c: INSANE's translation service, a LecShare module. A text of the form "/KEY/default" is looked
   up by its key in a table read from a file of KEY<tab>text lines, and its default part is used where the
   table lacks the key; case does not matter in keys. The front end loads "language.tab" when it starts and
   translates the texts of its text objects and the message that asks for a disk. A file that begins with
   "RCNE" is scrambled and is decoded as it is read. */

#ifndef POLYGLOT_C_FILE
#define POLYGLOT_C_FILE "F:\\btm\\insane\\source\\resource\\Polyglot.c" /* the file every allocation and free names */
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Keeps the LecShare table and the configuration string, and registers the module's two interfaces with the table. */
int __cdecl polyglot_register(LecShare_ServiceTable *lecshare, char *config)
{
    polyglot_lecshare = lecshare;
    polyglot_module_config = config;
    /* note: both calls go through the global just stored, not through the parameter */
    polyglot_lecshare->Register("LECMODULE=insane_polyglot", &polyglot_lecmodule_interface);
    polyglot_lecshare->Register("POLYGLOT=insane_polyglot", &polyglot_interface);
    return 0;
}

/* Unregisters the module's two interfaces from the LecShare table, in the reverse order of polyglot_register. */
void __cdecl polyglot_unregister(void)
{
    polyglot_lecshare->Unregister("POLYGLOT=insane_polyglot");
    polyglot_lecshare->Unregister("LECMODULE=insane_polyglot");
}

/* Subscribes the Polyglot module to the memory and file services it needs and returns 0; prints its own error through
   the LecShare table and returns -1 when either subscription fails. */
int __cdecl polyglot_startup(void)
{
    polyglot_memory = polyglot_lecshare->Subscribe("MEMORY.workspace", polyglot_module_config);
    polyglot_file = polyglot_lecshare->Subscribe("FILE.io", polyglot_module_config);
    if (polyglot_memory == NULL) {
        polyglot_lecshare->Printf("Polyglot Module: Cannot allocate memory services.");
        return -1;
    }
    if (polyglot_file == NULL) {
        polyglot_lecshare->Printf("Polyglot Module: Cannot allocate file services.");
        return -1;
    }
    return 0;
}

/* Unsubscribes the Polyglot module's memory and file services through the LecShare table. */
void __cdecl polyglot_shutdown(void)
{
    polyglot_lecshare->Unsubscribe(polyglot_memory);
    polyglot_lecshare->Unsubscribe(polyglot_file);
}

/* Loads a translation file into a new context, which it stores in *ctx (polyglot_default_context where ctx is NULL):
   one "KEY<tab>text<CR><LF>" line per entry, its keys sorted for bsearch. Returns 0, or 1 when the context cannot be
   allocated (*ctx is then NULL) or the file does not open. */
int __cdecl polyglot_open(polyglot_context **ctx, char *filename)
{
    polyglot_context *new_ctx;
    void *file;
    int magic;
    int size;
    int i;
    char *line;
    char *eol;
    char *tab;
    char *value;
    int key_index;

    if (ctx == NULL)
        ctx = &polyglot_default_context;
    new_ctx = polyglot_memory->alloc(sizeof(polyglot_context), POLYGLOT_C_FILE, 199);
    /* note: the code computes this test without a compare, as a conditional of two constants (new_ctx ? 0 : -1)
       compiles, and branches on it being zero */
    if (new_ctx == NULL) {
        *ctx = NULL;
        return 1;
    }
    *ctx = new_ctx;
    new_ctx->mode = 0;
    new_ctx->text = NULL; /* these three are not in the original */
    new_ctx->keys = NULL;
    new_ctx->count = 0;
    file = polyglot_file->open(filename, "rb");
    /* note: this failure returns with *ctx still holding the new context */
    if (file == NULL)
        return 1;
    polyglot_file->read(file, &magic, sizeof(magic));
    polyglot_file->seek(file, 0, SEEK_END); /* to the end */
    size = polyglot_file->tell(file);
    polyglot_file->seek(file, 0, SEEK_SET); /* back to the start */
    /* note: this allocation and the keys' below go unchecked, and the text gets no terminator */
    new_ctx->text = polyglot_memory->alloc(size, POLYGLOT_C_FILE, 220);
    polyglot_file->read(file, new_ctx->text, size);
    polyglot_file->close(file);
    if (magic == 0x454e4352) { /* the file starts with the bytes "RCNE": the rest is XORed with 0xdd */
        size -= 4;
        for (i = 0; i < size; i++)
            new_ctx->text[i] = new_ctx->text[i + 4] ^ 0xdd;
    }

    /* count the lines: each ends with CR LF */
    new_ctx->count = 0;
    line = new_ctx->text;
    do {
        /* note: a text with no CR makes this NULL + 2 */
        line = polyglot_find_char(line, '\r') + 2;
        new_ctx->count++;
    } while (line < new_ctx->text + size - 1);

    /* cut each line into its key and its text, and keep the key */
    new_ctx->keys = polyglot_memory->alloc(new_ctx->count * sizeof(char *), POLYGLOT_C_FILE, 240);
    line = new_ctx->text;
    key_index = 0;
    do {
        eol = polyglot_find_char(line, '\r');
        *eol = '\0';
        tab = strchr(line, '\t');
        if (tab != NULL)
            *tab = '\0';
        /* note: a line with no tab makes this NULL + 1, which the search below reads */
        value = tab + 1;
        while ((value = polyglot_find_char(value, '\v')) != NULL)
            *value = '\n';
        _strupr(line);
        new_ctx->keys[key_index] = line;
        key_index++;
        line = eol + 2;
    } while (line < new_ctx->text + size - 1);
    qsort(new_ctx->keys, new_ctx->count, sizeof(char *), polyglot_compare_keys);
    return 0;
}

/* Returns the first character c in str, or NULL when the terminator is reached first. */
char * __cdecl polyglot_find_char(char *str, int c)
{
    while (*str != '\0' && *str != c)
        str++;
    if (*str != '\0')
        return str;
    return NULL;
}

/* The comparison function polyglot_open's qsort and polyglot_translate's bsearch call over the key-pointer table:
   strcmp of the two keys. */
int __cdecl polyglot_compare_keys(void *a, void *b)
{
    return strcmp(*(char **)a, *(char **)b);
}

/* Frees a translation context. */
void __cdecl polyglot_close(polyglot_context **ctx)
{
    polyglot_context *context;

    if (ctx == NULL)
        ctx = &polyglot_default_context;
    context = *ctx;
    if (context != NULL) {
        /* note: the text and the keys are each tested twice, as a free-and-clear macro inside a test would */
        if (context->text != NULL) {
            if (context->text != NULL)
                polyglot_memory->free(context->text, POLYGLOT_C_FILE, 298);
            context->text = NULL;
        }
        if (context->keys != NULL) {
            if (context->keys != NULL)
                polyglot_memory->free(context->keys, POLYGLOT_C_FILE, 299);
            context->keys = NULL;
        }
        if (*ctx != NULL)
            polyglot_memory->free(*ctx, POLYGLOT_C_FILE, 300);
        *ctx = NULL;
    }
}

/* Returns the translation of a "/KEY/default" string, or its default part in mode 2 and where there is no context, no
   loaded text or no such key. A text that does not start with '/', one whose translation is empty and, in mode 1, every
   text come back whole. A NULL ctx is polyglot_default_context. */
char * __cdecl polyglot_translate(polyglot_context *ctx, char *text)
{
    polyglot_context *context = ctx;
    char key[100];
    char *key_ptr = key;
    char **found;
    char *slash;
    char *default_text;
    char *translation;

    if (context == NULL)
        context = polyglot_default_context;
    if (text == NULL)
        return text;
    if (*text == '\0')
        return text;
    if (*text != '/')
        return text;
    /* the default text follows the key's closing '/'; with no closing '/', strchr's NULL + 1 is tested */
    default_text = strchr(text + 1, '/') + 1;
    if (default_text == (char *)1)
        default_text = text;
    if (context == NULL)
        return default_text;
    if (context->mode == 1) /* the strings as they are */
        return text;
    if (context->mode == 2) /* the default texts */
        return default_text;
    if (context->text == NULL)
        return default_text;
    /* note: a key of 99 characters or more leaves key unterminated */
    strncpy(key, text + 1, sizeof(key) - 1);
    slash = strchr(key, '/');
    if (slash != NULL)
        *slash = '\0';
    _strupr(key);
    found = bsearch(&key_ptr, context->keys, context->count, sizeof(char *), polyglot_compare_keys);
    if (found == NULL)
        return default_text;
    translation = *found + strlen(*found) + 1;
    if (*translation == '\0')
        return text;
    return translation;
}

/* Sets the lookup mode of a translation context (what 1); returns 0, or -1 for another what or no context. */
int __cdecl polyglot_set(polyglot_context *ctx, int what, int value)
{
    polyglot_context *context = ctx;

    if (context == NULL)
        context = polyglot_default_context;
    if (context != NULL) {
        switch (what) {
        case 1: /* the lookup mode polyglot_translate tests */
            context->mode = value;
            return 0;
        }
    }
    return -1;
}
