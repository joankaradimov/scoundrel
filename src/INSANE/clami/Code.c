#include "rs3d_decls.h"

/* code.c: the script service of the clami interpreter, a LecShare module (SCRIPT). It keeps the scripts'
   texts as code blocks in code_table, loads and saves them, expands their #include lines, and compiles a
   block the first time it is run, the output kept behind its text; it runs them as threads in thread_table,
   where a subroutine is a child thread its caller waits for. Each block has a symbol table for its statics
   and each thread one for its locals. Sweet's views and objects have such scripts, and so do the links in
   its texts; the front end calls code_runthreads for a time slice, in which each root thread runs until it
   yields or ends; one that has done neither after 50000 steps is taken to be stuck and ended. The statements
   themselves are carried out in interp. */

/* the type of a script variable that holds a code block's handle (a subroutine) */
#ifndef CODE_VARTYPE_CODE
#define CODE_VARTYPE_CODE 0xe
#endif

/* code_block flags: a block nobody keeps, freed once no thread runs it */
#ifndef CODE_FLAG_TEMPORARY
#define CODE_FLAG_TEMPORARY 1
#endif

/* what the interpreter and the compiler return when a thread reached its end */
#ifndef CODE_STATUS_DONE
#define CODE_STATUS_DONE (-1)
#endif

/* the owner that stands for every owner, the code that stands for every code block */
#ifndef CODE_ANY
#define CODE_ANY (-1)
#endif

/* the owner of the temporary thread a compilation runs on */
#ifndef CODE_COMPILE_OWNER
#define CODE_COMPILE_OWNER 0x18a92
#endif

/* script_debug_flags: show the debug screen with each thread's symbols, or show it at all */
#ifndef SCRIPT_DEBUG_SYMBOLS
#define SCRIPT_DEBUG_SYMBOLS 0x80000000u
#endif
#ifndef SCRIPT_DEBUG_ANY
#define SCRIPT_DEBUG_ANY 0xc0000000u
#endif

/* script_config's options */
#ifndef SCRIPT_MAX_CODE
#define SCRIPT_MAX_CODE 1
#define SCRIPT_MAX_THREADS 2
#define SCRIPT_NATIVES 3
#define SCRIPT_CONSTANTS 4
#endif
#ifndef SCRIPT_CONFIG_END
#define SCRIPT_CONFIG_END 0 /* ends the list of options */
#endif

/* seek's whence */
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_END 2
#endif

/* the saved state's chunk: its id, "CODE" as a big-endian number, and its version */
#ifndef CODE_CHUNK_ID
#define CODE_CHUNK_ID 0x434f4445
#define CODE_CHUNK_VERSION 0x1001
#endif

#ifndef CODE_LINE_SIZE
#define CODE_LINE_SIZE 200
#endif

/* Writes a 32-bit value to a file, its high byte first. */
#define PUT_BE32(file, value) \
    do { \
        script_file->putc((file), ((value) >> 24) & 0xff); \
        script_file->putc((file), ((value) >> 16) & 0xff); \
        script_file->putc((file), ((value) >> 8) & 0xff); \
        script_file->putc((file), (value) & 0xff); \
    } while (0)

/* Reads a 32-bit value from a file, its high byte first. */
#define GET_BE32(file, value) \
    do { \
        int b0 = script_file->getc(file); \
        int b1 = script_file->getc(file); \
        int b2 = script_file->getc(file); \
        int b3 = script_file->getc(file); \
        (value) = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3; \
    } while (0)

/* LECMODULE slot 0 of insane_clami_script: stores the LecShare manager and the config string,
   registers the module's three interfaces and sets the default options. */
int __cdecl script_register(LecShare_ServiceTable *lecshare, char *config)
{
    script_lecshare = lecshare;
    script_module_config = config;
    script_lecshare->Register("LECMODULE=insane_clami_script", &script_lecmodule_interface);
    script_lecshare->Register("SCRIPT=insane_clami", &script_interface);
    script_lecshare->Register("DEBUG=insane_clami_debug", &script_debug_interface);
    script_max_code_option = 40;
    script_max_threads_option = 40;
    script_natives_option = script_default_natives;
    script_constants_option = script_default_constants;
    return 0;
}

/* Sets the module's options from a list of (option, value) pairs that a zero ends; returns -1 on
   an unknown option. */
int __cdecl script_config(int option, ...)
{
    va_list ap;

    va_start(ap, option);
    while (option != SCRIPT_CONFIG_END) {
        switch (option) {
        case SCRIPT_MAX_CODE:
            script_max_code_option = va_arg(ap, int);
            break;
        case SCRIPT_MAX_THREADS:
            script_max_threads_option = va_arg(ap, int);
            break;
        case SCRIPT_NATIVES:
            script_natives_option = va_arg(ap, clami_native *);
            break;
        case SCRIPT_CONSTANTS:
            script_constants_option = va_arg(ap, clami_constant *);
            break;
        default:
            return -1;
        }
        option = va_arg(ap, int);
    }
    va_end(ap);
    return 0;
}

/* LECMODULE slot 1 of insane_clami_script: unregisters the module's three interfaces. */
void __cdecl script_unregister(void)
{
    script_lecshare->Unregister("DEBUG=insane_clami_debug");
    script_lecshare->Unregister("SCRIPT=insane_clami");
    script_lecshare->Unregister("LECMODULE=insane_clami_script");
}

/* LECMODULE slot 2 of insane_clami_script: subscribes the services the module uses and sets up the
   code and thread tables; returns -1 when a required service is missing. */
int __cdecl script_startup(void)
{
    script_memory = script_lecshare->Subscribe("MEMORY.workspace", script_module_config);
    script_file = script_lecshare->Subscribe("FILE.io", script_module_config);
    script_symtable = script_lecshare->Subscribe("SYMTABLE.variables", script_module_config);
    script_virtherc = script_lecshare->Subscribe("VIRTHERC.debug", script_module_config);

    if (script_memory == NULL) {
        script_lecshare->Printf("Script Module: Cannot allocate memory services.");
        return -1;
    }
    if (script_file == NULL) {
        script_lecshare->Printf("Script Module: Cannot allocate file services.");
        return -1;
    }
    if (script_symtable == NULL) {
        script_lecshare->Printf("Script Module: Cannot allocate symtable services.");
        return -1;
    }
    return code_init(script_max_code_option, script_max_threads_option, script_natives_option,
                     script_constants_option);
}

/* LECMODULE slot 3 of insane_clami_script: releases the subscribed services and frees the code and
   thread tables. */
void __cdecl script_shutdown(void)
{
    script_lecshare->Unsubscribe(script_memory);
    script_lecshare->Unsubscribe(script_file);
    script_lecshare->Unsubscribe(script_symtable);
    if (script_virtherc != NULL) {
        script_lecshare->Unsubscribe(script_virtherc);
    }
    /* note: code_exit still frees through script_memory, released above */
    code_exit();
}

/* Counts the native and constant tables, allocates and clears the code and thread tables, and hands the
   interpreter the two tables and the symbol table's services; returns 0, or -1 when a table cannot be
   allocated. */
int __cdecl code_init(int max_code, int max_threads, clami_native *natives, clami_constant *constants)
{
    int err;

    for (code_num_natives = 0; natives[code_num_natives].name != NULL; code_num_natives++) {
    }
    for (code_num_constants = 0; constants[code_num_constants].name != NULL; code_num_constants++) {
    }
    code_natives = natives;
    code_constants = constants;
    code_max = max_code;
    thread_max = max_threads;

    code_table = script_memory->alloc(code_max * sizeof(clami_code *),
                                      "F:\\btm\\insane\\source\\clami\\Code.c", 373);
    err = code_table != NULL ? 0 : -1;
    if (err == 0) {
        memory_fill(code_table, 0, code_max * sizeof(clami_code *));
        thread_table = script_memory->alloc(thread_max * sizeof(clami_thread),
                                            "F:\\btm\\insane\\source\\clami\\Code.c", 376);
        err = thread_table != NULL ? 0 : -1;
        if (err == 0) {
            memory_fill(thread_table, 0, thread_max * sizeof(clami_thread));
            err = code_initinterp(natives, code_num_natives, constants, code_num_constants,
                                  script_symtable);
            if (err == 0) {
                return 0;
            }
        }
    }
    return err;
}

/* Frees all code blocks, the code table and the thread table and shuts down the interpreter. */
void __cdecl code_exit(void)
{
    code_freeall();
    if (code_table != NULL) {
        script_memory->free(code_table, "F:\\btm\\insane\\source\\clami\\Code.c", 397);
    }
    code_table = NULL;
    if (thread_table != NULL) {
        script_memory->free(thread_table, "F:\\btm\\insane\\source\\clami\\Code.c", 398);
    }
    thread_table = NULL;
    code_exitinterp();
}

/* Frees every code block and clears its entry. The threads stay in their table. */
void __cdecl code_freeall(void)
{
    int i;

    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL) {
            if (code_table[i] != NULL) {
                script_memory->free(code_table[i], "F:\\btm\\insane\\source\\clami\\Code.c", 414);
            }
            code_table[i] = NULL;
        }
    }
    /* note: meant to stop the threads, but code_stop finds the entries already clear and stops none */
    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code != 0) {
            code_stop(thread_table[i].code);
        }
    }
}

/* Reads a CODE, XCODE or FCODE block's header, and the lines that follow it, from an open text file
   into a new code block, then expands its includes; returns the code handle or 0. */
int __cdecl code_load(void *file, int symtab)
{
    int code;
    char word[204];
    char line[204];
    char name[204];
    int nlines;
    int i;

    code = 0;
    script_file->gets(file, line, CODE_LINE_SIZE);
    sscanf(line, "%s", name);
    if (strcmp(name, "XCODE") == 0) {
        /* XCODE <file> <name>: the text is a file of its own */
        sscanf(line, "%s %s", name, word);
        file = script_file->open(word, "rb");
        if (file != NULL) {
            int file_size;

            script_file->seek(file, 0, SEEK_END);
            file_size = script_file->tell(file);
            script_file->seek(file, 0, SEEK_SET);
            code_trimcpy(name, code_skipwords(line, 2));
            code = code_allocstr(file_size, symtab, name);
            if (code != 0) {
                clami_code *block = code_table[code - 1];

                strcpy(block->xcode_file, word);
                script_file->read(file, block->text, file_size);
            } else {
                script_lecshare->Printf("Error allocating code block");
            }
            script_file->close(file);
        } else {
            script_lecshare->Printf("code_load(): Cannot open XCODE file %s.", word);
        }
    } else if (strcmp(name, "CODE") == 0) {
        /* CODE <number of lines> <name> */
        sscanf(line, "%s %d", name, &nlines);
        code_trimcpy(name, code_skipwords(line, 2));
        if (nlines != 0) {
            code = code_allocstr(nlines * CODE_LINE_SIZE, symtab, name);
            if (code != 0) {
                clami_code *block = code_table[code - 1];
                char *dst = block->text;

                for (i = 0; i < nlines; i++) {
                    script_file->gets(file, dst, CODE_LINE_SIZE);
                    dst += strlen(dst);
                }
            } else {
                script_lecshare->Printf("Error allocating code block");
            }
        }
    } else if (strcmp(name, "FCODE") == 0) {
        /* FCODE <name>: the lines between FCSTART and FCEND */
        int body_pos;

        code_trimcpy(name, code_skipwords(line, 1));
        do {
            if (script_file->gets(file, line, CODE_LINE_SIZE) == NULL) {
                script_lecshare->Printf("Unexpected End of File in FCODE block.");
                return 0;
            }
            sscanf(line, "%s", word);
        } while (strcmp(word, "FCSTART") != 0);

        body_pos = script_file->tell(file);
        nlines = -1;
        do {
            if (script_file->gets(file, line, CODE_LINE_SIZE) == NULL) {
                script_lecshare->Printf("Unexpected End of File in FCODE block.");
                return 0;
            }
            sscanf(line, "%s", word);
            nlines++;
        } while (strcmp(word, "FCEND") != 0);

        if (nlines > 0) {
            script_file->seek(file, body_pos, SEEK_SET);
            code = code_allocstr(nlines * CODE_LINE_SIZE, symtab, name);
            if (code != 0) {
                clami_code *block = code_table[code - 1];
                char *dst = block->text;

                for (i = 0; i < nlines; i++) {
                    script_file->gets(file, dst, CODE_LINE_SIZE);
                    dst += strlen(dst);
                }
            } else {
                script_lecshare->Printf("Error allocating code block");
            }
            script_file->gets(file, line, CODE_LINE_SIZE);
        }
    } else {
        script_lecshare->Printf("Unknown code type %s", name);
    }

    if (code != 0) {
        code_include(code);
    }
    return code;
}

/* Writes a code block to a text file in code_load's format, its header and FCODE's two marker lines
   indented by indent spaces: CODE below 5 lines, FCODE from there on, XCODE for a block that came from
   a file of its own, CODE 0 for code 0. */
void __cdecl code_save(void *file, int code, int indent)
{
    char indent_str[80];
    int nlines;
    int i;
    clami_code *block;

    block = code_table[code - 1]; /* note: read before code is tested for 0 */
    indent_str[0] = '\0';
    for (i = 0; i < indent; i++) {
        strcat(indent_str, " ");
    }

    if (code != 0 && block != NULL && block->xcode_file[0] == '\0') {
        code_uninclude(code); /* note: can move the block; block->name below is then read from the freed one */
        nlines = code_countlines(code);
        if (nlines < 5) {
            script_file->printf(file, "%sCODE %d %s\n", indent_str, nlines, block->name);
            for (i = 0; i < nlines; i++) {
                script_file->printf(file, "%s\n", code_getline(code, i));
            }
        } else {
            script_file->printf(file, "%sFCODE %s\n", indent_str, block->name);
            script_file->printf(file, "%s   FCSTART -----------------\n", indent_str);
            for (i = 0; i < nlines; i++) {
                script_file->printf(file, "%s\n", code_getline(code, i));
            }
            script_file->printf(file, "%s   FCEND -------------------\n", indent_str);
        }
        code_include(code);
    } else if (code != 0 && block->xcode_file[0] != '\0') { /* note: reads through NULL for a handle without a block */
        script_file->printf(file, "%sXCODE %s %s\n", indent_str, block->xcode_file, block->name);
    } else {
        script_file->printf(file, "%sCODE 0\n", indent_str);
    }
}

/* Writes all code blocks and threads to a binary file as a CODE chunk: a CHDR chunk with the version
   and the two counts, then a BLCK chunk per block and a THRD chunk per thread; returns 0, or -108 when
   the first write fails (note: the other writes are not tested). */
int __cdecl code_savestate(void *file)
{
    int chunk_start;
    int chunk_end;
    int ncode;
    int nthreads;
    int size;
    int i;

    chunk_start = script_file->tell(file);
    if (script_file->write(file, "CODExxxxCHDR", 12) == 0) {
        return -108;
    }
    PUT_BE32(file, 12);

    ncode = 0;
    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL) {
            ncode++;
        }
    }
    nthreads = 0;
    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code != 0) {
            nthreads++;
        }
    }
    PUT_BE32(file, CODE_CHUNK_VERSION);
    PUT_BE32(file, ncode);
    PUT_BE32(file, nthreads);

    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL) {
            /* the text of a block that has a file of its own is not saved, and of a block's compiled code at most
               the first two bytes, behind the text (note: its header keeps compiled_start and compiled_end
               all the same) */
            size = code_table[i]->xcode_file[0] != '\0' ? 0 : code_table[i]->size;
            script_file->write(file, "BLCK", 4);
            PUT_BE32(file, size + sizeof(clami_code) + 4);
            PUT_BE32(file, i);
            script_file->write(file, code_table[i], size + sizeof(clami_code));
        }
    }

    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code != 0) {
            script_file->write(file, "THRD", 4);
            PUT_BE32(file, sizeof(clami_thread) + 8);
            PUT_BE32(file, i);
            /* where the text lies now, for code_loadstate to move the thread's pointers */
            PUT_BE32(file, (int)code_table[thread_table[i].code - 1]->text);
            script_file->write(file, &thread_table[i], sizeof(clami_thread));
        }
    }

    chunk_end = script_file->tell(file);
    script_file->seek(file, chunk_start + 4, SEEK_SET);
    PUT_BE32(file, chunk_end - chunk_start - 8);
    script_file->seek(file, chunk_end, SEEK_SET);
    return 0;
}

/* Reads the CODE chunk code_savestate wrote: its blocks replace all code blocks, and its threads the ones of
   the same index, their text pointers moved to where the blocks lie now (note: any other thread stays,
   with pointers into freed text). Returns 0 or a negative error. */
int __cdecl code_loadstate(void *file)
{
    byte chunk_hdr[16];
    clami_code header;
    int version;
    int ncode;
    int nthreads;
    int i;
    int delta;
    int err;

    code_freeall();
    if (script_file->read(file, chunk_hdr, 16) == 0) {
        return -107;
    }
    GET_BE32(file, version);
    GET_BE32(file, ncode);
    GET_BE32(file, nthreads);
    if (((chunk_hdr[0] << 24) | (chunk_hdr[1] << 16) | (chunk_hdr[2] << 8) | chunk_hdr[3]) != CODE_CHUNK_ID
        || version != CODE_CHUNK_VERSION) {
        return -102;
    }

    /* note: both loops count with the index they read, so they end at the first entry whose index is the last
       of the count, or beyond it: behind a free entry some can stay unread */
    for (i = 0; i < ncode; i++) {
        script_file->read(file, chunk_hdr, 8);
        GET_BE32(file, i);
        script_file->read(file, &header, sizeof(clami_code));
        code_table[i] = script_memory->alloc(header.size + sizeof(clami_code),
                                             "F:\\btm\\insane\\source\\clami\\Code.c", 793);
        err = code_table[i] != NULL ? 0 : -1;
        if (err != 0) {
            return err;
        }
        memory_fill(code_table[i], 0, header.size + sizeof(clami_code));
        *code_table[i] = header;
        if (code_table[i]->xcode_file[0] != '\0') {
            void *xcode_file = script_file->open(code_table[i]->xcode_file, "rb");

            if (xcode_file != NULL) {
                script_file->read(xcode_file, code_table[i]->text, code_table[i]->size);
                script_file->close(xcode_file);
            } else {
                script_lecshare->Printf("Can't load code module %s", code_table[i]->xcode_file);
                return -103;
            }
        } else {
            /* the header held the text's first two bytes */
            script_file->read(file, code_table[i] + 1, code_table[i]->size);
        }
    }

    for (i = 0; i < nthreads; i++) {
        script_file->read(file, chunk_hdr, 8);
        GET_BE32(file, i);
        GET_BE32(file, delta);
        delta = -delta;
        script_file->read(file, &thread_table[i], sizeof(clami_thread));
        delta += (int)code_table[thread_table[i].code - 1]->text;
        thread_table[i].ctx.base += delta;
        thread_table[i].ctx.end += delta;
        thread_table[i].ctx.pc += delta;
    }
    return 0;
}

/* Creates a code block named name from size bytes of text, with flags, and expands its includes;
   returns the code handle or 0. */
int __cdecl code_create(char *text, int symtab, char *name, int size, uint flags)
{
    int code = 0;

    code = code_allocstr(size, symtab, name);
    if (code != 0) {
        clami_code *block = code_table[code - 1];

        memory_copy(block->text, text, size);
        block->flags = flags;
        code_include(code);
    } else {
        script_lecshare->Printf("Error allocating code block");
    }
    return code;
}

/* code_alloc with a NUL-terminated name. */
int __cdecl code_allocstr(int size, int symtab, char *name)
{
    return code_alloc(size, symtab, name, strlen(name));
}

/* Allocates a code block for size bytes of text in the first free entry of the code table, with a
   new symbol table under symtab for its statics; returns the handle, its index + 1, or 0. */
int __cdecl code_alloc(int size, int symtab, char *name, size_t len)
{
    int slot;
    clami_code *block;

    for (slot = 0; slot < code_max; slot++) {
        if (code_table[slot] == NULL) {
            break;
        }
    }
    if (slot >= code_max) {
        script_lecshare->Printf("Maximum code count exceeded");
        return 0;
    }

    block = script_memory->alloc(size + sizeof(clami_code), "F:\\btm\\insane\\source\\clami\\Code.c",
                                 899);
    if (block != NULL) {
        memory_fill(block, 0, size + sizeof(clami_code));
        code_table[slot] = block;
        strncpy(block->name, name, len); /* note: len is not checked against the name's 40 bytes */
        block->name[len] = '\0';
        block->xcode_file[0] = '\0';
        block->size = size;
        block->symtab = script_symtable->symtable_create(symtab);
        block->parent_symtab = symtab;
        return slot + 1;
    }
    return 0;
}

/* Expands #include directives in a code block's text in place (between //$$INCLUDE: and //$$ENDINC
   markers) and rewrites '#define name value' as '#define name=value;', the ';' in the line feed's
   place; returns 0, -1 or -2 on a mangled #include. */
int __cdecl code_include(int code)
{
    int slot;
    char *text;
    char *p;
    char path[200];
    int directive_off;
    int name_start;
    int name_end;
    int path_len;
    int i;
    int j;
    char saved_char;
    void *file;
    int file_len;
    int grow;

    slot = code - 1;
    text = code_table[slot]->text;
    for (p = text; *p != '\0'; p++) {
        if (*p == '#' && strncmp(p, "#define", 7) == 0) {
            for (p += 7; *p != '\0' && (*p == ' ' || *p == '\t'); p++) {
            }
            for (; *p != '\0' && *p != ' ' && *p != '\t'; p++) {
            }
            if (*p != '\0') {
                *p = '=';
                p++;
            }
            for (; *p != '\0' && *p != '\n'; p++) {
            }
            if (*p != '\0') {
                *p = ';';
            }
        }
        if (*p == '#' && strncmp(p, "#include", 8) == 0) {
            directive_off = p - text;
            p += 8;
            while (*p > '\0' && *p <= ' ') {
                p++;
            }
            if (*p == '\"') {
                p++;
                name_start = p - text;
                while (*p != '\0' && *p != '\"') {
                    p++;
                }
                name_end = p - text;
            } else if (*p == '<') {
                p++;
                name_start = p - text;
                while (*p != '\0' && *p != '>') {
                    p++;
                }
                name_end = p - text;
            } else {
                script_lecshare->Printf("code_include() - mangled #include found");
                return -1;
            }
            if (name_end <= name_start) {
                script_lecshare->Printf("code_include() - mangled #include found");
                return -2;
            }

            /* the file's name, with each doubled backslash made one */
            saved_char = text[name_end];
            text[name_end] = '\0';
            path_len = 0;
            for (i = 0; i <= name_end - name_start; i++) {
                if (text[name_start + i] != '\\' || text[name_start + i + 1] != '\\') {
                    path[path_len] = text[name_start + i];
                    path_len++;
                }
            }

            file = script_file->open(path, "rb");
            if (file != NULL) {
                text[name_end] = saved_char;
                file_len = script_file->length(file);
                /* two 12-character markers and a line end */
                grow = file_len + 26;
                /* note: the block is lost when the reallocation fails, and the loop goes on in the old text */
                code_table[slot] = script_memory->realloc(code_table[slot],
                                                          code_table[slot]->size + sizeof(clami_code) + grow,
                                                          "F:\\btm\\insane\\source\\clami\\Code.c", 1029);
                if (code_table[slot] != NULL) {
                    text = code_table[slot]->text;
                    memmove(text + (name_end + grow + 1), text + name_end + 1,
                            code_table[slot]->size - (name_end + 1));
                    memcpy(text + (name_end + grow + 1) - 12, "//$$ENDINC\r\n", 12);
                    memmove(text + directive_off + 12, text + directive_off, name_end - directive_off + 1);
                    memcpy(text + name_end + 13, "\r\n", 2);
                    memcpy(text + directive_off, "//$$INCLUDE:", 12);
                    code_table[slot]->size += grow;
                    script_file->read(file, text + name_end + 15, file_len);
                    for (j = 0; j < file_len; j++) {
                        if (text[name_end + j + 15] == '\0') {
                            text[name_end + j + 15] = ' ';
                        }
                    }
                    /* go on in the included text, whose own directives are expanded too */
                    p = text + name_end + 14;
                } else {
                    script_lecshare->Printf("code_include(): Not enough memory to include file %s.",
                                            text + name_start);
                }
                script_file->close(file);
            } else {
                script_lecshare->Printf("code_include(): Cannot open include file %s.", text + name_start);
                text[name_end] = saved_char;
            }
        }
    }
    return 0;
}

/* Undoes code_include: removes the included text between //$$INCLUDE: and //$$ENDINC (back to the
   #include line) and turns '#define name=value;' back into '#define name value'; returns 0. */
int __cdecl code_uninclude(int code)
{
    int slot;
    char *text;
    char *p;
    int marker_off;
    int line_end;
    int tail_off;
    int depth;

    slot = code - 1;
    text = code_table[slot]->text;
    for (p = text; *p != '\0'; p++) {
        if (*p == '#' && strncmp(p, "#define", 7) == 0) {
            for (p += 7; *p != '\0' && *p != '='; p++) {
            }
            if (*p != '\0') {
                *p = ' ';
                p++;
            }
            for (; *p != '\0' && *p != ';'; p++) {
            }
            if (*p != '\0') {
                *p = '\n';
            }
        }
        if (*p == '/' && strncmp(p, "//$$INCLUDE:", 12) == 0) {
            marker_off = p - text;
            p += 12;
            while (*p != '\0' && *p != '\r') {
                p++;
            }
            line_end = p - text;

            /* the end marker that belongs to this include */
            for (depth = 1; depth != 0 && *p != '\0'; p++) {
                if (*p == '/') {
                    if (strncmp(p, "//$$INCLUDE:", 12) == 0) {
                        depth++;
                    } else if (strncmp(p, "//$$ENDINC", 10) == 0) {
                        depth--;
                    }
                }
            }
            if (depth == 0) {
                /* p is one past the end marker's start */
                tail_off = p + 12 - text - 1;
                memmove(text + marker_off, text + marker_off + 12, line_end - marker_off - 12);
                memmove(text + line_end - 12, text + tail_off, code_table[slot]->size - tail_off);
                code_table[slot] = script_memory->realloc(
                    code_table[slot], code_table[slot]->size + sizeof(clami_code) - (tail_off - line_end + 12),
                    "F:\\btm\\insane\\source\\clami\\Code.c", 1138);
                if (code_table[slot] != NULL) {
                    code_table[slot]->size -= tail_off - line_end + 12;
                }
            }
            /* note: read through the slot even when the reallocation failed */
            text = code_table[slot]->text;
            p = text + marker_off;
        }
    }
    return 0;
}

/* Stops a code block's threads, frees its statics symbol table and the block, and clears its slot. */
void __cdecl code_free(int code)
{
    if (code != 0 && code_table[code - 1] != NULL) {
        code_stop(code);
        script_symtable->symtable_free(code_table[code - 1]->symtab);
        if (code_table[code - 1] != NULL) {
            script_memory->free(code_table[code - 1], "F:\\btm\\insane\\source\\clami\\Code.c", 1164);
        }
        code_table[code - 1] = NULL;
    }
}

/* Frees every thread that runs a code block, together with its chain of caller and callee threads. */
void __cdecl code_stop(int code)
{
    int i;
    int link;

    if (code != 0 && code_table[code - 1] != NULL) {
        for (i = 0; i < thread_max; i++) {
            if (thread_table[i].code == code) {
                thread_free(&thread_table[i]);
                link = i;
                while (thread_table[link].parent != 0) {
                    link = thread_table[link].parent - 1;
                    thread_free(&thread_table[link]);
                }
                link = i;
                while (thread_table[link].child != 0) {
                    link = thread_table[link].child - 1;
                    thread_free(&thread_table[link]);
                }
            }
        }
    }
}

/* Returns a newly allocated copy of a code block's text with its includes collapsed (the caller
   frees it). */
char *__cdecl code_getsource(int code)
{
    char *copy = NULL;

    if (code == 0) {
        return NULL;
    }
    code_uninclude(code);
    copy = script_memory->alloc(code_table[code - 1]->size, "F:\\btm\\insane\\source\\clami\\Code.c", 1224);
    if (copy != NULL) {
        memcpy(copy, code_table[code - 1]->text, code_table[code - 1]->size);
    }
    code_include(code);
    return copy;
}

/* Copies line number line (0-based) of a code block's text into a static buffer, truncated to 199
   chars, and returns the buffer. Of the line's end only its last character goes: the CR of a CR LF
   stays, unless the text ends there. A line the text does not have is an empty string.
   note: the text's last character is never copied, so a last line without a line end loses one */
char *__cdecl code_getline(int code, int line)
{
    char ch;
    char prev;
    char *p;
    char *text_end;
    int line_len;

    ch = '\n';
    line_len = 0;
    p = code_table[code - 1]->text;
    text_end = p + code_table[code - 1]->size;
    code_line_buffer[0] = '\0';
    if (line < 0) {
        return code_line_buffer;
    }
    while (p < text_end && line > -2) {
        prev = ch;
        ch = *p;
        p++;
        if (line < 0) {
            line_len++;
        }
        if (prev == '\n') {
            line--;
        }
    }
    if (line_len != 0) {
        strncpy(code_line_buffer, p - line_len - 1, line_len > 199 ? 199 : line_len);
        code_line_buffer[line_len > 199 ? 199 : line_len] = '\0';
        if (code_line_buffer[0] != '\0' && code_line_buffer[strlen(code_line_buffer) - 1] < ' ') {
            code_line_buffer[strlen(code_line_buffer) - 1] = '\0';
        }
    }
    return code_line_buffer;
}

/* Counts the line feeds in a code block's text, without one that is the text's last character: the
   last line is left out unless something follows its line feed. */
int __cdecl code_countlines(int code)
{
    char ch;
    char prev;
    char *p;
    char *text_end;
    int nlines;

    ch = '\r';
    nlines = 0;
    p = code_table[code - 1]->text;
    text_end = p + code_table[code - 1]->size;
    while (p < text_end) {
        prev = ch;
        ch = *p;
        p++;
        if (prev == '\n') {
            nlines++;
        }
    }
    return nlines;
}

/* Defines a script subroutine: allocates (or reuses) a code variable named name in symtab, frees
   its old code and stores a new code block 'SUB_<name>' made of the text from start to end; returns
   the variable or NULL. */
int *__cdecl code_definesub(int symtab, int statics, int thread, char *name, size_t len, char *start, char *end)
{
    int *old_var;
    int *var;
    char block_name[200];

    old_var = script_symtable->variable_find(symtab, name, NULL, NULL, len);
    var = script_symtable->variable_alloc(symtab, name, CODE_VARTYPE_CODE, 4, len);
    /* note: when neither call gave a variable, this reads through NULL before the test below */
    if (var == old_var) {
        code_free(*var);
    }
    if (var == NULL) {
        return NULL;
    }
    strcpy(block_name, "SUB_");
    strncpy(block_name + 4, name, len);
    block_name[len + 4] = '\0';
    *var = code_create(start, statics, block_name, end - start, 0);
    if (*var == 0) {
        script_symtable->variable_free(var);
        return NULL;
    }
    return var;
}

/* Calls a script subroutine: finds the code variable name in symtab, compiles its block if needed,
   starts it in a child thread of thread parent with the caller's arguments; returns the new thread
   index or 0. */
int __cdecl code_call(int symtab, int parent, char *name, size_t len)
{
    int *var;
    int type;
    clami_thread *caller;
    clami_thread *callee;
    int thread;
    int i;

    var = script_symtable->variable_find(symtab, name, &type, NULL, len);
    if (var != NULL && type == CODE_VARTYPE_CODE && code_table[*var - 1] != NULL) {
        if (code_autocompile != 0 && code_table[*var - 1]->compiled_start == 0) {
            code_compile(*var, 1);
        }
        caller = &thread_table[parent - 1];
        thread = thread_create(*var, parent, code_table[*var - 1]->compiled_start,
                               code_table[*var - 1]->compiled_start != 0 ? code_table[*var - 1]->compiled_end
                                                                         : code_table[*var - 1]->size,
                               caller->ctx.owner);
        /* note: thread_create's 0 (no thread free) is not looked at */
        callee = &thread_table[thread - 1];
        for (i = 0; i < caller->ctx.frames[caller->ctx.depth].argc; i++) {
            callee->ctx.frames[0].args[i] = caller->ctx.frames[caller->ctx.depth].args[i];
        }
        callee->ctx.frames[0].argc = caller->ctx.frames[caller->ctx.depth].argc;
        callee->ctx.frames[0].next_arg = 0;
        callee->ctx.states[0].state = 1;
        return thread;
    }
    return 0;
}

/* Compiles a code block's text by running the interpreter in compile mode on a temporary thread and
   appends the output after the source (compiled_start/compiled_end); returns 0 or a negative error. */
int __cdecl code_compile(int code, int start_state)
{
    int src_size;
    char *out;
    int out_len;
    clami_thread *root;
    clami_thread *cur;
    clami_code *new_block;
    clami_code *old_block;
    int thread;
    int rc = 0; /* 0 is not in the original */
    int err;

    out_len = 0;
    code_stop(code);
    src_size = code_table[code - 1]->size;
    out = script_memory->alloc(src_size * 3 + 0x800, "F:\\btm\\insane\\source\\clami\\Code.c", 1358);
    err = out != NULL ? 0 : -1;
    if (err == 0) {
        memory_fill(out, 0, src_size * 3 + 0x800);
        thread = thread_create(code, 0, 0, src_size, CODE_COMPILE_OWNER);
        /* note: without a thread, rc is read below and was never set */
        if (thread != 0) {
            root = &thread_table[thread - 1];
            root->ctx.states[0].state = start_state;
            do {
                cur = root;
                while (cur->child != 0 && thread_table[cur->child - 1].code != 0) {
                    cur = &thread_table[cur->child - 1];
                }
                rc = code_docompile(&cur->ctx, thread_single_step, out, &out_len, src_size * 3 + 2000);
                if (rc != 0) {
                    if (rc != CODE_STATUS_DONE) {
                        thread_reporterror(cur, (char *)cur->ctx.pc);
                        err = rc;
                    }
                    thread_free(cur);
                }
            } while (rc == 0 || cur != root);
        }
        if (rc == CODE_STATUS_DONE) {
            out[out_len] = '\0';
            out_len++;
            new_block = script_memory->alloc(src_size + out_len + sizeof(clami_code) + 1,
                                             "F:\\btm\\insane\\source\\clami\\Code.c", 1398);
            err = new_block != NULL ? 0 : -1;
            if (err == 0) {
                memory_fill(new_block, 0, src_size + out_len + sizeof(clami_code) + 1);
                old_block = code_table[code - 1];
                code_table[code - 1] = new_block;
                memory_copy(code_table[code - 1], old_block, src_size + sizeof(clami_code));
                memory_copy(code_table[code - 1]->text + src_size, out, out_len);
                code_table[code - 1]->compiled_start = src_size;
                code_table[code - 1]->compiled_end = src_size + out_len;
                if (old_block != NULL) {
                    script_memory->free(old_block, "F:\\btm\\insane\\source\\clami\\Code.c", 1409);
                }
            } else {
                script_lecshare->Printf("Not enough memory to compile script");
            }
        }
        if (out != NULL) {
            script_memory->free(out, "F:\\btm\\insane\\source\\clami\\Code.c", 1415);
        }
    } else {
        script_lecshare->Printf("Not enuf memory to compile");
    }
    return err;
}

/* Frees the code block a code variable refers to and clears the variable. */
void __cdecl code_freevar(int *var)
{
    if (code_table != NULL && *var != 0 && code_table[*var - 1] != NULL) {
        code_free(*var);
        *var = 0;
    }
}

/* Starts a code block in a new root thread for owner, compiling it first if auto-compile is on. */
void __cdecl code_run(int code, int owner)
{
    if (code_autocompile != 0 && code_table[code - 1]->compiled_start == 0) {
        code_compile(code, 0);
    }
    thread_create(code, 0, code_table[code - 1]->compiled_start,
                  code_table[code - 1]->compiled_start != 0 ? code_table[code - 1]->compiled_end
                                                            : code_table[code - 1]->size,
                  owner);
}

/* Stops the code blocks of every thread that belongs to owner (all threads for -1), with their
   caller and callee chains. Another owner's threads that run one of these blocks stop too. */
void __cdecl code_stopowner(int owner)
{
    int i;
    int link;

    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code != 0 && (owner == thread_table[i].ctx.owner || owner == CODE_ANY)) {
            code_stop(thread_table[i].code);
            if (owner != CODE_ANY) {
                link = i;
                while (thread_table[link].parent != 0) {
                    link = thread_table[link].parent - 1;
                    code_stop(thread_table[link].code);
                }
                link = i;
                while (thread_table[link].child != 0) {
                    link = thread_table[link].child - 1;
                    code_stop(thread_table[link].code);
                }
            }
        }
    }
}

/* Creates a thread that runs a code block's text from offset start to end, as a child of thread
   parent (0 = root), with a new locals symbol table; returns the 1-based thread index or 0. */
int __cdecl thread_create(int code, int parent, int start, int end, int owner)
{
    char *text;
    clami_thread *thread;
    int slot;

    /* note: text is an array inside the block, so this never holds for a real block */
    text = code_table[code - 1]->text;
    if (text == NULL) {
        script_lecshare->Printf("Code has no lines");
        return 0;
    }
    for (slot = 0; slot < thread_max; slot++) {
        if (thread_table[slot].code == 0) {
            break;
        }
    }
    if (slot >= thread_max) {
        script_lecshare->Printf("Maximum thread count exceeded");
        return 0;
    }
    thread = &thread_table[slot];
    if (parent != 0) {
        thread->parent = parent;
        thread_table[parent - 1].child = slot + 1;
    } else {
        thread->child = 0;
        thread->parent = 0;
    }
    thread->ctx.owner = owner;
    thread->code = code;
    thread->ctx.pc = (uchar *)code_table[code - 1]->text + start;
    thread->ctx.base = (uchar *)code_table[code - 1]->text + start;
    thread->ctx.end = (uchar *)code_table[code - 1]->text + end;
    thread->ctx.index = slot + 1;
    thread->ctx.depth = 0;
    thread->ctx.states[0].state = 0;
    thread->ctx.states[0].flags = 0;
    thread->ctx.is_root = parent == 0;
    thread->ctx.statics = code_table[code - 1]->symtab;
    thread->ctx.parent_symtab = code_table[code - 1]->parent_symtab;
    thread->ctx.locals = script_symtable->symtable_create(thread->ctx.statics);
    thread->ctx.group = 0;
    thread->ctx.delay_start = 0;
    return slot + 1;
}

/* Frees a thread slot: clears its code, unlinks it from its parent and frees its locals symbol
   table. */
void __cdecl thread_free(clami_thread *thread)
{
    thread->code = 0;
    if (thread->parent != 0) {
        thread_table[thread->parent - 1].child = 0;
    }
    script_symtable->symtable_free(thread->ctx.locals);
}

/* Runs one time slice of every root thread in group (innermost callee first, at most 50000 steps),
   frees finished threads, reports errors, frees unused temporary code blocks and updates the debug
   screen. */
void __cdecl code_runthreads(wor_script_env *user, int group)
{
    int i;
    clami_thread *thread;
    int budget;
    int status;
    int result;

    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL) {
            code_table[i]->users = 0;
        }
    }

    for (i = 0; i < thread_max; i++) {
        thread = &thread_table[i];
        if (thread->code != 0) {
            code_table[thread->code - 1]->users++;
        }
        if (thread->code != 0 && thread->parent == 0 && thread->ctx.group == group) {
            budget = 50000;
            do {
                while (thread->child != 0 && thread_table[thread->child - 1].code != 0) {
                    thread = &thread_table[thread->child - 1];
                }
                thread->ctx.yield = 0;
                thread->ctx.user = user;
                status = code_interpret(&thread->ctx, thread_single_step);
                if (status != 0) {
                    if (status != CODE_STATUS_DONE) {
                        /* an error ends the thread and all its callers */
                        thread_reporterror(thread, (char *)thread->ctx.pc);
                        while (thread->parent != 0) {
                            thread = &thread_table[thread->parent - 1];
                            thread_free(&thread_table[thread->child - 1]);
                        }
                        thread_free(thread);
                        break;
                    }
                    if (thread->parent == 0) {
                        thread_free(thread);
                        break;
                    }
                    /* a callee is done: its result goes to its caller, which goes on */
                    result = thread->ctx.result;
                    thread = &thread_table[thread->parent - 1];
                    thread_free(&thread_table[thread->child - 1]);
                    thread->ctx.result = result;
                }
            } while (thread->ctx.yield == 0 && thread_single_step == 0 && --budget != 0);
            if (budget == 0) {
                script_lecshare->Printf("Thread stuck in loop");
                thread_free(thread);
            }
        }
    }

    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL && (code_table[i]->flags & CODE_FLAG_TEMPORARY) != 0 &&
            code_table[i]->users == 0) {
            code_free(i + 1);
        }
    }
    script_debug_dump();
}

/* Returns 1 if a thread runs code block code (any thread for -1), else 0. */
int __cdecl code_isrunning(int code)
{
    int i;

    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code == code || (thread_table[i].code != 0 && code == CODE_ANY)) {
            return 1;
        }
    }
    return 0;
}

/* Returns 1 if a live thread belongs to owner (any live thread for -1), else 0. */
int __cdecl code_isownerrunning(int owner)
{
    int i;

    for (i = 0; i < thread_max; i++) {
        if (thread_table[i].code != 0 && (owner == CODE_ANY || thread_table[i].ctx.owner == owner)) {
            return 1;
        }
    }
    return 0;
}

/* Returns the number of native functions. */
int __cdecl code_getnativecount(void)
{
    return code_num_natives;
}

/* Returns the number of script constants. */
int __cdecl code_getconstantcount(void)
{
    return code_num_constants;
}

/* Returns native function entry index. */
clami_native *__cdecl code_getnative(int index)
{
    return &code_natives[index];
}

/* Returns script constant entry index. */
clami_constant *__cdecl code_getconstant(int index)
{
    return &code_constants[index];
}

/* Reports where a thread stopped: prints 'Thread <name> stopped on line, col' and, for uncompiled
   code, the previous, current and next source lines with a caret under the column. */
void __cdecl thread_reporterror(clami_thread *thread, char *pc)
{
    int column;
    int line;
    char *src_line;
    uint width;
    char out_line[88];

    code_getposition(thread->code, &column, &line, pc);
    script_lecshare->Printf("Thread '%s' stopped on line %hd, col %hd", code_table[thread->code - 1]->name,
                            line + 1, column + 1);
    if (code_table[thread->code - 1]->compiled_start == 0) {
        /* a few more than the longest of the three lines, at most 80 characters */
        width = 1;
        width = (width > strlen(code_getline(thread->code, line - 1))
                     ? width
                     : strlen(code_getline(thread->code, line - 1))) + 1;
        width = (width > strlen(code_getline(thread->code, line))
                     ? width
                     : strlen(code_getline(thread->code, line))) + 1;
        width = (width > strlen(code_getline(thread->code, line + 1))
                     ? width
                     : strlen(code_getline(thread->code, line + 1))) + 1;
        if ((int)width > 80) {
            width = 80;
        }

        memory_fill(out_line, ' ', width);
        out_line[width] = '\0';
        src_line = code_getline(thread->code, line - 1);
        strncpy(out_line, src_line, width < strlen(src_line) ? width : strlen(src_line));
        script_lecshare->Printf("%03hd   %s", line, out_line);

        memory_fill(out_line, ' ', width);
        out_line[width] = '\0';
        src_line = code_getline(thread->code, line);
        strncpy(out_line, src_line, width < strlen(src_line) ? width : strlen(src_line));
        script_lecshare->Printf("%03hd   %s", line + 1, out_line);

        memory_fill(out_line, ' ', width);
        out_line[width] = '\0';
        /* note: column is not held to the buffer's size */
        out_line[column] = '^';
        script_lecshare->Printf("      %s", out_line);

        memory_fill(out_line, ' ', width);
        out_line[width] = '\0';
        src_line = code_getline(thread->code, line + 1);
        strncpy(out_line, src_line, width < strlen(src_line) ? width : strlen(src_line));
        script_lecshare->Printf("%03hd   %s", line + 2, out_line);
    }
}

/* Computes the 0-based line and column of address pos in a code block's text; stores them through
   column and line (when not NULL) and returns the line. An address behind the text, as in compiled
   code, counts as the text's end.
   note: in the first line the column is one too high, since only a line feed sets it back to 0 */
int __cdecl code_getposition(int code, int *column, int *line, char *pos)
{
    char ch;
    char prev;
    char *p;
    char *stop;
    int cur_line;
    int cur_col;

    ch = '\r';
    cur_line = 0;
    cur_col = 0;
    p = code_table[code - 1]->text;
    stop = p + code_table[code - 1]->size;
    if (pos < stop) {
        stop = pos;
    }
    while (p <= stop) {
        prev = ch;
        ch = *p;
        p++;
        cur_col++;
        if (prev == '\n') {
            cur_line++;
            cur_col = 0;
        }
    }
    if (line != NULL) {
        *line = cur_line;
    }
    if (column != NULL) {
        *column = cur_col;
    }
    return cur_line;
}

/* Prints the global symbols, the code block count and the thread list (with locals and statics when
   enabled) on the VIRTHERC debug screen when debug flags are set. */
void __cdecl script_debug_dump(void)
{
    int count;
    int i;
    int width;
    int height;
    clami_thread *thread;
    clami_code *block;
    int line;
    int column;

    count = 0;
    if (script_virtherc == NULL) {
        return;
    }
    if ((script_debug_flags & SCRIPT_DEBUG_ANY) == 0) {
        return;
    }
    height = script_virtherc->get_height();
    width = script_virtherc->get_width();
    script_virtherc->fill_rect(0, 0, width, height, 0x20);
    script_virtherc->set_cursor(0, 0);

    count = 0;
    for (i = 0; i < code_max; i++) {
        if (code_table[i] != NULL) {
            count++;
        }
    }
    script_symtable->symtable_dump("GLOBAL SYMBOLS", 0);
    script_virtherc->printf("CODE BLOCKS: %d\n", count);
    script_virtherc->printf("THREADS:\n\n");

    /* note: the threads are numbered from the count of code blocks on, which is not set back */
    for (i = 0; i < thread_max; i++) {
        thread = &thread_table[i];
        if (thread->code != 0) {
            block = code_table[thread->code - 1];
            code_getposition(thread->code, &column, &line, (char *)thread->ctx.pc);
            /* W: waits for its callee, R: runs */
            script_virtherc->printf_nowrap(" %02d. %c(%d,%d): %s [%s]\n", count, thread->child != 0 ? 'W' : 'R',
                                           line, column, block->name,
                                           block->compiled_start != 0 ? "" : "(script)");
            if ((script_debug_flags & SCRIPT_DEBUG_SYMBOLS) != 0) {
                script_symtable->symtable_dump(" Locals", thread->ctx.locals);
                script_symtable->symtable_dump(" Statics", thread->ctx.statics);
            }
            count++;
        }
    }
}

/* DEBUG interface slot 0: returns the module's name (0), short description (1) or long description
   (2), else an empty string. */
char *__cdecl script_debug_info(int index)
{
    switch (index) {
    case 0:
        return "Clami";
    case 1:
        return "Clami Script Debug.";
    case 2:
        return "This is the debugging interface for the Clami Scripting module.";
    default:
        return "";
    }
}

/* DEBUG interface slot 1: sets the debug flags. */
void __cdecl script_debug_setflags(uint flags)
{
    script_debug_flags = flags;
}

/* DEBUG interface slot 2: returns the debug flags. */
uint __cdecl script_debug_getflags(void)
{
    return script_debug_flags;
}

/* Copies src to dst without leading blanks and without up to two trailing CR/LF characters. */
void __cdecl code_trimcpy(char *dst, char *src)
{
    while (*src != '\0' && (*src == ' ' || *src == '\t')) {
        src++;
    }
    strcpy(dst, src);
    /* note: an empty text makes these read the byte before dst */
    if (dst[strlen(dst) - 1] == '\n' || dst[strlen(dst) - 1] == '\r') {
        dst[strlen(dst) - 1] = '\0';
    }
    if (dst[strlen(dst) - 1] == '\n' || dst[strlen(dst) - 1] == '\r') {
        dst[strlen(dst) - 1] = '\0';
    }
}

/* Returns the position in s after count blank-separated words. */
char *__cdecl code_skipwords(char *s, int count)
{
    while (count-- != 0) {
        while (*s == ' ' || *s == '\t') {
            s++;
        }
        while (*s != '\0' && *s != ' ' && *s != '\t') {
            s++;
        }
    }
    return s;
}
