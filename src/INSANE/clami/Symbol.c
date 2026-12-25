#include "rs3d_decls.h"

/* symbol.c: the variables of the clami scripts, a LecShare module that offers the SYMTABLE service. A symbol
   table is a list of variables, the one looked up last at the front, and has a parent table in which a name
   is looked for next: a thread's locals lead to its code block's statics, those to the table the block was
   made under, and all of them to table 0, the global one. A variable is known by the address of its data,
   whose clami_variable record (name, type, count) lies before it. There are 256 tables unless
   symtable_config sets another number. */

/* Writes a 32-bit value to a file, most significant byte first. */
#define PUT_BE32(file, value) \
    do { \
        symtable_file->putc((file), ((value) >> 24) & 0xff); \
        symtable_file->putc((file), ((value) >> 16) & 0xff); \
        symtable_file->putc((file), ((value) >> 8) & 0xff); \
        symtable_file->putc((file), (value) & 0xff); \
    } while (0)

/* Reads a 32-bit value from a file, most significant byte first. */
#define GET_BE32(file, value) \
    do { \
        (value) = symtable_file->getc(file) << 24; \
        (value) |= symtable_file->getc(file) << 16; \
        (value) |= symtable_file->getc(file) << 8; \
        (value) |= symtable_file->getc(file); \
    } while (0)

/* The most characters of a name a variable keeps. */
#define NAME_MAX_LEN 40
#define CLAMP_NAME_LEN(len) ((len) > NAME_MAX_LEN ? NAME_MAX_LEN : (len))

/* Stands right after a variable's data, to show an overrun. */
#define VARIABLE_GUARD 0x61626364

/* the type of a script variable that holds a code block's handle (a subroutine) */
#ifndef CODE_VARTYPE_CODE
#define CODE_VARTYPE_CODE 0xe
#endif

#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_END 2
#endif

/* LECMODULE slot 0: keeps the LecShare manager and the config string, registers the module's two
   interfaces and sets the default table count. */
int __cdecl symtable_register(LecShare_ServiceTable *lecshare, char *config)
{
    symtable_lecshare = lecshare;
    symtable_module_config = config;
    lecshare->Register("LECMODULE=insane_clami_symtable", &symtable_lecmodule_interface);
    symtable_lecshare->Register("SYMTABLE=insane_clami", &symtable_interface);
    symtable_max_option = 256;
    return 0;
}

/* Sets options from a zero-terminated list of (option, value) pairs: 1 is the number of symbol
   tables. Returns -1 on an unknown option. */
int __cdecl symtable_config(int option, ...)
{
    va_list ap;

    va_start(ap, option);
    while (option != 0) {
        switch (option) {
        case 1:
            symtable_max_option = va_arg(ap, int);
            break;
        default:
            return -1;
        }
        option = va_arg(ap, int);
    }
    va_end(ap);
    return 0;
}

/* LECMODULE slot 1: unregisters the module's two interfaces. */
void __cdecl symtable_unregister(void)
{
    symtable_lecshare->Unregister("SYMTABLE=insane_clami");
    symtable_lecshare->Unregister("LECMODULE=insane_clami_symtable");
}

/* LECMODULE slot 2: subscribes the memory, file and debug services and initialises the symbol
   tables. Returns -1 when a required service is missing. */
int __cdecl symtable_startup(void)
{
    symtable_memory = symtable_lecshare->Subscribe("MEMORY.workspace", symtable_module_config);
    symtable_file = symtable_lecshare->Subscribe("FILE.io", symtable_module_config);
    symtable_virtherc = symtable_lecshare->Subscribe("VIRTHERC.debug", symtable_module_config);
    if (symtable_memory == NULL) {
        symtable_lecshare->Printf("SymTable Module: Cannot allocate memory services.");
        return -1;
    }
    if (symtable_file == NULL) {
        symtable_lecshare->Printf("SymTable Module: Cannot allocate file services.");
        return -1;
    }
    return symtable_init(symtable_max_option);
}

/* LECMODULE slot 3: releases the services and frees all symbol tables. */
void __cdecl symtable_shutdown(void)
{
    symtable_lecshare->Unsubscribe(symtable_memory);
    symtable_lecshare->Unsubscribe(symtable_file);
    if (symtable_virtherc != NULL) {
        symtable_lecshare->Unsubscribe(symtable_virtherc);
    }
    /* note: this frees through symtable_memory, whose subscription was just given back */
    symtable_exit();
}

/* Allocates max symbol tables, marks them free and creates the global table 0. Returns 0 or -1. */
int __cdecl symtable_init(int max)
{
    int err;
    int i;

    symtable_max = max;
    symtable_table = symtable_memory->alloc(symtable_max * sizeof(clami_symtable),
                                            "F:\\btm\\insane\\source\\clami\\Symbol.c", 260);
    err = symtable_table != NULL ? 0 : -1;
    if (err != 0) {
        return err;
    }
    for (i = 0; i < symtable_max; i++) {
        symtable_table[i].used = 0;
    }
    symtable_used = 0;
    symtable_create(0);
    return 0;
}

/* Frees every symbol table and the array of them. */
void __cdecl symtable_exit(void)
{
    int i;

    for (i = 0; i < symtable_max; i++) {
        symtable_free(i);
    }
    if (symtable_table != NULL) {
        symtable_memory->free(symtable_table, "F:\\btm\\insane\\source\\clami\\Symbol.c", 288);
    }
    symtable_table = NULL;
}

/* Frees all symbol tables and initialises them again with the same count. */
void __cdecl symtable_reset(void)
{
    symtable_exit();
    symtable_init(symtable_max);
}

/* Writes all used symbol tables and their variables as an IFF-style SYMS chunk: SYHD with version
   0x1001 and the table count, an SLST per table, an SVAR per variable. Returns 0 or -108. */
int __cdecl symtable_savestate(void *file)
{
    int syms_start;
    int syms_end;
    int chunk_start;
    int chunk_end;
    int ntables;
    int nvars;
    int i;
    clami_variable *var;

    syms_start = symtable_file->tell(file);
    if (symtable_file->write(file, "SYMSxxxxSYHD", 12) == 0) {
        return -108;
    }
    PUT_BE32(file, 8);

    ntables = 0;
    for (i = 0; i < symtable_max; i++) {
        if (symtable_table[i].used != 0) {
            ntables++;
        }
    }
    PUT_BE32(file, 0x1001);
    PUT_BE32(file, ntables);

    for (i = 0; i < symtable_max; i++) {
        if (symtable_table[i].used != 0) {
            nvars = 0;
            for (var = symtable_table[i].variables.tail.prev;
                 &var->links != &symtable_table[i].variables.head; var = var->links.prev) {
                nvars++;
            }

            chunk_start = symtable_file->tell(file);
            symtable_file->write(file, "SLSTxxxxSLHD", 12);
            PUT_BE32(file, 32);
            PUT_BE32(file, i);
            symtable_file->write(file, &symtable_table[i], sizeof(clami_symtable));
            PUT_BE32(file, nvars);

            if (nvars != 0) {
                for (var = symtable_table[i].variables.tail.prev;
                     &var->links != &symtable_table[i].variables.head; var = var->links.prev) {
                    symtable_file->write(file, "SVAR", 4);
                    PUT_BE32(file, var->count * variable_type_size[var->type]
                                       + sizeof(clami_variable));
                    symtable_file->write(file, var, var->count * variable_type_size[var->type]
                                                        + sizeof(clami_variable));
                }
            }

            chunk_end = symtable_file->tell(file);
            symtable_file->seek(file, chunk_start + 4, SEEK_SET);
            PUT_BE32(file, chunk_end - chunk_start - 8);
            symtable_file->seek(file, chunk_end, SEEK_SET);
        }
    }

    syms_end = symtable_file->tell(file);
    symtable_file->seek(file, syms_start + 4, SEEK_SET);
    PUT_BE32(file, syms_end - syms_start - 8);
    symtable_file->seek(file, syms_end, SEEK_SET);
    return 0;
}

/* Reads the SYMS chunk symtable_savestate wrote, replacing all symbol tables and their variables.
   Returns 0 or a negative error. */
int __cdecl symtable_loadstate(void *file)
{
    byte chunk_hdr[16];
    int node_size;
    int err;
    int i;
    int j;
    int index;
    int nvars;
    int version;
    int ntables;
    clami_variable *node;

    for (index = 0; index < symtable_max; index++) {
        symtable_free(index);
    }
    if (symtable_file->read(file, chunk_hdr, 16) == 0) {
        return -107;
    }
    GET_BE32(file, version);
    GET_BE32(file, ntables);
    /* "SYMS" */
    if ((chunk_hdr[0] << 24 | chunk_hdr[1] << 16 | chunk_hdr[2] << 8 | chunk_hdr[3]) != 0x53594d53
        || version != 0x1001) {
        return -102;
    }

    symtable_used = 0;
    for (i = 0; i < ntables; i++) {
        symtable_file->read(file, chunk_hdr, 16);
        GET_BE32(file, index);
        symtable_file->read(file, &symtable_table[index], sizeof(clami_symtable));
        GET_BE32(file, nvars);
        list_init(&symtable_table[index].variables);
        for (j = 0; j < nvars; j++) {
            symtable_file->read(file, chunk_hdr, 4);
            GET_BE32(file, node_size);
            /* note: the size read has no room for the guard variable_alloc puts after the data */
            node = symtable_memory->alloc(node_size, "F:\\btm\\insane\\source\\clami\\Symbol.c",
                                          489);
            err = node != NULL ? 0 : -1;
            if (err != 0) {
                return err;
            }
            /* note: symtable_used counts tables everywhere else, and here the variables */
            symtable_used++;
            symtable_file->read(file, node, node_size);
            list_insert(node, &symtable_table[index].variables.head, 1);
        }
    }
    return 0;
}

/* Takes the first free symbol table, with table parent for further lookups, and returns its index;
   0 when none is free. */
int __cdecl symtable_create(int parent)
{
    int symtab;

    for (symtab = 0; symtab < symtable_max; symtab++) {
        if (symtable_table[symtab].used == 0) {
            break;
        }
    }
    if (symtab >= symtable_max) {
        symtable_lecshare->Printf("Cannot allocate symbol table.");
        return 0;
    }
    symtable_table[symtab].used = 1;
    symtable_used++;
    list_init(&symtable_table[symtab].variables);
    symtable_table[symtab].parent = parent;
    return symtab;
}

/* Frees all variables of a symbol table and marks it free. */
void __cdecl symtable_free(int symtab)
{
    int index = symtab;
    clami_variable *var;

    if (symtable_table[index].used != 0) {
        while (symtable_table[index].variables.tail.prev != &symtable_table[index].variables.head) {
            var = symtable_table[index].variables.tail.prev;
            variable_free(var + 1);
        }
        symtable_table[index].used = 0;
        symtable_used--;
    }
}

/* variable_alloc with a NUL-terminated name. */
void * __cdecl variable_allocstr(int symtab, char *name, int type, int count)
{
    return variable_alloc(symtab, name, type, count, strlen(name));
}

/* Creates variable name (len characters) of type with count elements in table symtab and returns
   its data, or that of the existing one when type and count match. Returns NULL on an error. */
void * __cdecl variable_alloc(int symtab, char *name, int type, int count, int len)
{
    clami_symtable *table;
    clami_variable *node;
    void *data;
    int data_size;

    table = &symtable_table[symtab];
    data = variable_fetch(symtab, name, NULL, NULL, len, 0);
    if (data != NULL) {
        char exists_name[44];

        strncpy(exists_name, name, CLAMP_NAME_LEN(len));
        exists_name[CLAMP_NAME_LEN(len)] = '\0';
        node = (clami_variable *)data - 1;
        if (node->type == type && node->count == count) {
            return data;
        }
        symtable_lecshare->Printf("variable_alloc() - %s already exists", exists_name);
        return NULL;
    }

    if (type < 0 || type >= 16) {
        char illegal_name[44];

        strncpy(illegal_name, name, CLAMP_NAME_LEN(len));
        illegal_name[CLAMP_NAME_LEN(len)] = '\0';
        symtable_lecshare->Printf("variable_alloc() - Illegal type %d for %s", type, illegal_name);
        return NULL;
    }

    data_size = count * variable_type_size[type];
    node = symtable_memory->alloc(data_size + sizeof(clami_variable) + sizeof(int),
                                  "F:\\btm\\insane\\source\\clami\\Symbol.c", 611);
    if (node != NULL) {
        memset(node, 0, data_size + sizeof(clami_variable));
        list_insert(node, &table->variables.tail, 0);
        strncpy(node->name, name, CLAMP_NAME_LEN(len));
        /* note: a name of 40 characters or more ends in type's first byte, which is set below */
        node->name[CLAMP_NAME_LEN(len)] = '\0';
        node->type = type;
        node->size = data_size;
        node->count = count;
        *(int *)((char *)(node + 1) + data_size) = VARIABLE_GUARD;
        return node + 1;
    } else {
        char nomem_name[44];

        strncpy(nomem_name, name, CLAMP_NAME_LEN(len));
        nomem_name[CLAMP_NAME_LEN(len)] = '\0';
        symtable_lecshare->Printf("variable_alloc() - Cannot allocate memory for %s", nomem_name);
        return NULL;
    }
}

/* Unlinks and frees a variable given its data, first the code block of a code variable. */
void __cdecl variable_free(void *var)
{
    clami_variable *node = (clami_variable *)var - 1;

    if (var == NULL) {
        return;
    }
    if (node->type == CODE_VARTYPE_CODE) {
        code_freevar(var);
    }
    list_remove(node);
    if (node != NULL) {
        symtable_memory->free(node, "F:\\btm\\insane\\source\\clami\\Symbol.c", 662);
    }
    node = NULL;
}

/* variable_find with a NUL-terminated name. */
void * __cdecl variable_findstr(int symtab, char *name, int *type, int *count)
{
    return variable_find(symtab, name, type, count, strlen(name));
}

/* Looks a variable up in table symtab and its parent tables. Returns its data or NULL. */
void * __cdecl variable_find(int symtab, char *name, int *type, int *count, int len)
{
    return variable_fetch(symtab, name, type, count, len, 1);
}

/* Finds variable name (len characters) in table symtab, and in its parent tables if asked to, moves
   it to the front of its list and returns its type, its count and its data; NULL if there is
   none. */
void * __cdecl variable_fetch(int symtab, char *name, int *type, int *count, int len,
                              int search_parents)
{
    clami_symtable *table;
    clami_variable *node;

    table = &symtable_table[symtab];
    for (node = table->variables.tail.prev; &node->links != &table->variables.head;
         node = node->links.prev) {
        if (strncmp(name, node->name, len) == 0 && node->name[len] == '\0') {
            list_remove(node);
            list_insert(node, &table->variables.tail, 0);
            if (type != NULL) {
                *type = node->type;
            }
            if (count != NULL) {
                *count = node->count;
            }
            if (*(int *)((char *)(node + 1) + node->size) != VARIABLE_GUARD) {
                symtable_lecshare->Printf("variable_fetch() - Variable %s has been overwritten",
                                          node->name);
            }
            return node + 1;
        }
    }
    if (symtab != 0 && search_parents != 0) {
        return variable_fetch(table->parent, name, type, count, len, search_parents);
    }
    return NULL;
}

/* Returns element index of a variable, read by the variable's type. */
int __cdecl variable_getval(void *var, int index)
{
    clami_variable *node = (clami_variable *)var - 1;
    int value;

    if (index >= 0 && index < node->count) {
        /* note: a type above 13 returns value unset */
        switch (node->type) {
        case 0:
            value = ((char *)var)[index];
            break;
        case 1:
            value = ((uchar *)var)[index];
            break;
        case 2:
            value = ((short *)var)[index];
            break;
        case 3:
            value = ((ushort *)var)[index];
            break;
        case 6:
            value = ((int *)var)[index];
            break;
        case 7:
            value = ((int *)var)[index];
            break;
        case 4:
            value = ((int *)var)[index];
            break;
        case 5:
            value = ((int *)var)[index];
            break;
        case 8:
            value = ((int *)var)[index];
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            value = ((int *)var)[index];
            break;
        }
        return value;
    }
    symtable_lecshare->Printf("variable_getval() - Variable bounds %d exceeded for %s", index,
                              node->name);
    return 0;
}

/* Stores value into element index of a variable by its type. Returns 0, or -1 when index is out of
   bounds. */
int __cdecl variable_setval(void *var, int index, int value)
{
    clami_variable *node = (clami_variable *)var - 1;

    if (index >= 0 && index < node->count) {
        switch (node->type) {
        case 0:
            ((char *)var)[index] = (char)value;
            break;
        case 1:
            ((uchar *)var)[index] = (uchar)value;
            break;
        case 2:
            ((short *)var)[index] = (short)value;
            break;
        case 3:
            ((ushort *)var)[index] = (ushort)value;
            break;
        case 4:
            ((int *)var)[index] = value;
            break;
        case 5:
            ((int *)var)[index] = value;
            break;
        case 6:
            ((int *)var)[index] = value;
            break;
        case 7:
            ((int *)var)[index] = value;
            break;
        case 8:
            ((int *)var)[index] = value;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            ((int *)var)[index] = value;
            break;
        }
        return 0;
    }
    /* note: this prints the count, where variable_getval prints the index */
    symtable_lecshare->Printf("variable_setval() - Variable bounds %d exceeded for %s", node->count,
                              node->name);
    return -1;
}

/* Renames a variable, given its data, unless symtab or a parent of it has the name already. Returns
   0 or -1. */
int __cdecl variable_rename(int symtab, char *name, void *var)
{
    clami_variable *node;
    int name_len;

    name_len = strlen(name);
    if (variable_findstr(symtab, name, NULL, NULL) != NULL) {
        symtable_lecshare->Printf("variable_rename() - %s already exists", name);
        return -1;
    }
    node = (clami_variable *)var - 1;
    strncpy(node->name, name, CLAMP_NAME_LEN(name_len));
    /* note: a name of 40 characters or more clears type's first byte */
    node->name[CLAMP_NAME_LEN(name_len)] = '\0';
    return 0;
}

/* Replaces *var by a copy with count elements and the same type and name, made under the name
   '$TMP_RESIZE'. Returns 0 or -101. */
int __cdecl variable_resize(int symtab, int count, void **var)
{
    clami_variable *old_node;
    clami_variable *new_node;
    void *new_var;
    char old_name[40];

    old_node = (clami_variable *)*var - 1;
    new_var = variable_allocstr(symtab, "$TMP_RESIZE", old_node->type, count);
    if (new_var == NULL) {
        return -101;
    }
    new_node = (clami_variable *)new_var - 1;
    memory_copy(new_var, *var,
                old_node->size < new_node->size ? old_node->size : new_node->size);
    strcpy(old_name, old_node->name);
    variable_free(*var);
    /* note: this fails when a parent of symtab has the name too, and nothing looks at it: the copy is
       then still called '$TMP_RESIZE' */
    variable_rename(symtab, old_name, new_var);
    *var = new_var;
    return 0;
}

/* Prints a symbol table's heading on the VIRTHERC debug screen when the table has variables. */
void __cdecl symtable_dump(char *title, int symtab)
{
    clami_symtable *table;
    clami_variable *var;
    int first;

    table = &symtable_table[symtab];
    first = 1;
    if (symtable_virtherc == NULL) {
        return;
    }
    if (table->used == 0) {
        return;
    }
    /* note: the loop goes over every variable and prints none */
    for (var = table->variables.tail.prev; &var->links != &table->variables.head;
         var = var->links.prev) {
        if (first) {
            first = 0;
            symtable_virtherc->printf_nowrap("%s (%d/%d Max %d)", title, symtab, symtable_used,
                                             symtable_max);
            symtable_virtherc->printf_nowrap("\n");
        }
    }
}
