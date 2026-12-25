#include "rs3d_decls.h"

/* database.c: Sweet's text databases, files of comma-separated records, one a line, with quotes around a
   field where needed; the text and scroll objects show them and scripts read them. A database learns where
   its records start as it reads on, or takes all the offsets from a .csi file beside it, which
   dbs_IndexCreate writes. The last three databases closed stay open in dbs_database_cache for the next
   dbs_DatabaseOpen of the same path. SEEK_SET, SEEK_CUR and SEEK_END are the origins of the file's seek and
   of dbs_RecordSeek, which counts records; the file's seek never gets SEEK_END here. The str_ functions take
   lines, tokens and numbers out of a string, for scripts and for the loaders of view files. */

#ifndef DATABASE_C_FILE
#define DATABASE_C_FILE "D:\\Scoundrel\\Code\\Fett\\source\\Database.c" /* the file name that the memory calls and the warnings pass */
#endif
#ifndef SEEK_SET
#define SEEK_SET 0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR 1
#endif
#ifndef SEEK_END
#define SEEK_END 2
#endif

/* Empties the three slots of the database cache, turns the cache on and clears the count of closes that bypass it;
   returns 0. */
int __cdecl dbs_Initialize(void)
{
    int i;

    for (i = 0; i < 3; i++)
        dbs_database_cache[i] = NULL;
    dbs_cache_enabled = 1;
    dbs_cache_bypass_count = 0;
    return 0;
}

/* Closes and frees every database left in the database cache and turns the cache off. */
void __cdecl dbs_Terminate(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (dbs_database_cache[i] != NULL) {
            if (dbs_database_cache[i]->file != NULL)
                app_file->close(dbs_database_cache[i]->file);
            /* note: the offsets are tested twice, as a free that tests its pointer expands inside a test */
            if (dbs_database_cache[i]->offsets != NULL) {
                if (dbs_database_cache[i]->offsets != NULL)
                    app_memory->free(dbs_database_cache[i]->offsets, DATABASE_C_FILE, 58);
                dbs_database_cache[i]->offsets = NULL;
            }
            if (dbs_database_cache[i] != NULL)
                app_memory->free(dbs_database_cache[i], DATABASE_C_FILE, 59);
            dbs_database_cache[i] = NULL;
        }
    }
    dbs_cache_enabled = 0;
}

/* Closes and frees every database in the database cache and makes the next five dbs_DatabaseClose calls close for
   real instead of caching. */
void __cdecl dbs_CacheFlush(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (dbs_database_cache[i] != NULL) {
            if (dbs_database_cache[i]->file != NULL)
                app_file->close(dbs_database_cache[i]->file);
            if (dbs_database_cache[i]->offsets != NULL) {
                if (dbs_database_cache[i]->offsets != NULL)
                    app_memory->free(dbs_database_cache[i]->offsets, DATABASE_C_FILE, 77);
                dbs_database_cache[i]->offsets = NULL;
            }
            if (dbs_database_cache[i] != NULL)
                app_memory->free(dbs_database_cache[i], DATABASE_C_FILE, 78);
            dbs_database_cache[i] = NULL;
        }
    }
    dbs_cache_bypass_count = 5;
}

/* Opens a text database by directory and file name, reusing a cached one with the same path, and loads its record
   offsets from the .csi file when it matches the database's length; NULL on failure. */
dbs_database * __cdecl dbs_DatabaseOpen(char *dir, char *file)
{
    dbs_database *db;
    int slot;
    char path[268];
    void *index_file;
    int count;          /* the index's record count */
    int length;         /* the database's length when the index was written */
    int num_fields;     /* the index's field count, read and not used */
    int index_version;  /* the index's first number (dbs_IndexCreate writes 100), read and not used */
    int i;
    char line[84];

    sprintf(path, "%s%s", dir, file);
    for (slot = 0; slot < 3; slot++) {
        if (dbs_database_cache[slot] != NULL && _strcmpi(dbs_database_cache[slot]->path, path) == 0) {
            db = dbs_database_cache[slot];
            dbs_database_cache[slot] = NULL;
            db->record = 0;
            app_file->seek(db->file, 0, SEEK_SET);
            return db;
        }
    }
    db = app_memory->alloc(sizeof(dbs_database), DATABASE_C_FILE, 114);
    if (db != NULL) {
        strcpy(db->path, path);
        db->file = app_file->open(db->path, "rb");
        if (db->file != NULL) {
            db->record = 0;
            db->count = -1;
            db->offsets = NULL;
            if (strlen(path) > 4) {
                path[strlen(path) - 4] = '\0';      /* the extension gives way to .csi */
                strcat(path, ".csi");
                index_file = app_file->open(path, "rb");
                if (index_file != NULL) {
                    app_file->gets(index_file, line, 80);
                    sscanf(line, "%ld %ld %ld %ld", &index_version, &length, &count, &num_fields);
                    if (length == app_file->length(db->file)) {
                        db->offsets = app_memory->alloc(count * sizeof(int), DATABASE_C_FILE, 150);
                        if (db->offsets != NULL) {
                            db->count = count;
                            db->capacity = count;
                            db->num_offsets = count;
                            for (i = 0; i < count; i++) {
                                app_file->gets(index_file, line, 80);
                                sscanf(line, "%ld", &db->offsets[i]);
                            }
                            app_file->close(index_file);
                            return db;
                        }
                    }
                    app_file->close(index_file);
                }
            }
            /* no usable index: room for 100 offsets, the first record's known */
            db->offsets = app_memory->alloc(100 * sizeof(int), DATABASE_C_FILE, 174);
            if (db->offsets != NULL) {
                db->capacity = 100;
                db->offsets[0] = 0;
                db->num_offsets = 1;
                return db;
            }
            app_file->close(db->file);
        }
        if (db != NULL)
            app_memory->free(db, DATABASE_C_FILE, 186);
        db = NULL;
    }
    return NULL;
}

/* Closes a database: while the cache is on and no flush asked for real closes, keeps it as the cache's newest entry
   and closes the oldest; otherwise closes its file and frees it. Counts a flush's real closes down. */
void __cdecl dbs_DatabaseClose(dbs_database *db)
{
    int slot;

    if (dbs_cache_enabled != 0 && dbs_cache_bypass_count == 0) {
        if (dbs_database_cache[0] != NULL) {
            if (dbs_database_cache[0]->file != NULL)
                app_file->close(dbs_database_cache[0]->file);
            if (dbs_database_cache[0]->offsets != NULL) {
                if (dbs_database_cache[0]->offsets != NULL)
                    app_memory->free(dbs_database_cache[0]->offsets, DATABASE_C_FILE, 204);
                dbs_database_cache[0]->offsets = NULL;
            }
            if (dbs_database_cache[0] != NULL)
                app_memory->free(dbs_database_cache[0], DATABASE_C_FILE, 205);
            dbs_database_cache[0] = NULL;
        }
        for (slot = 0; slot < 2; slot++)
            dbs_database_cache[slot] = dbs_database_cache[slot + 1];
        dbs_database_cache[2] = db;
    } else {
        if (db != NULL) {
            if (db->file != NULL)
                app_file->close(db->file);
            if (db->offsets != NULL) {
                if (db->offsets != NULL)
                    app_memory->free(db->offsets, DATABASE_C_FILE, 213);
                db->offsets = NULL;
            }
            if (db != NULL)
                app_memory->free(db, DATABASE_C_FILE, 214);
            db = NULL;
        }
    }
    if (dbs_cache_bypass_count != 0)
        dbs_cache_bypass_count--;
}

/* Script native: returns the database's current record index. */
int __cdecl dbs_RecordTell(dbs_database *db)
{
    dbs_database *database = db;

    return database->record;
}

/* Moves the database to a record, relative to the start (SEEK_SET), the current record (SEEK_CUR) or the end
   (SEEK_END), learning record offsets as it reads; returns the database's record index, which a record
   it has to read forward to leaves one below that record. */
int __cdecl dbs_RecordSeek(dbs_database *db, int offset, int whence)
{
    dbs_database *database = db;
    int c;          /* the character read last, -1 at the end of the file */
    int prev;       /* the character before it */
    int in_quotes;
    int pos;        /* the file position, reading backwards */

    in_quotes = 0;
    c = 0;
    prev = 0;
    if (whence == SEEK_SET)
        offset -= database->record;
    else if (whence == SEEK_END)
        offset = dbs_RecordCount(db) + offset - database->record;

    if (database->record + offset < database->num_offsets) {
        /* a record whose offset is known */
        database->record += offset;
        app_file->seek(database->file, database->offsets[database->record], SEEK_SET);
        return database->record;
    }

    /* from the last record whose offset is known, read on */
    app_file->seek(database->file, database->offsets[database->num_offsets - 1], SEEK_SET);
    offset -= database->num_offsets - 1 - database->record;
    database->record = database->num_offsets - 1;
    if (offset > 0) {
        while (offset > 0 && c != -1) {
            prev = c;
            c = app_file->getc(database->file);
            if ((prev == '\n' || prev == '\r') && c != '\n' && c != '\r' && !in_quotes) {
                /* the first character of the next record */
                offset--;
                database->record++;
                if (database->record >= database->capacity) {
                    database->offsets = app_memory->realloc(database->offsets,
                                                            database->record * sizeof(int) + 100 * sizeof(int),
                                                            DATABASE_C_FILE, 287);
                    if (database->offsets != NULL)
                        database->capacity = database->record + 100;
                }
                if (database->record < database->capacity) {
                    if (database->num_offsets != database->record)
                        native_printf("%s line %d: Unexpected quickseek location.", DATABASE_C_FILE, 300);
                    database->offsets[database->record] = app_file->tell(database->file) - 1;
                    database->num_offsets = database->record + 1;
                }
            }
            if (c == '"')
                in_quotes = !in_quotes;
            if (c == -1 && database->count < 0)
                database->count = database->record;
            if (offset == 0) {
                /* note: this leaves the record index one below the record whose first character the seek goes
                   back to; the known-offset branch above leaves them equal */
                database->record--;
                app_file->seek(database->file, -1, SEEK_CUR);
            }
        }
    } else if (offset < 0) {
        /* unreachable from the arithmetic above: a target before the last known record takes the first branch */
        native_printf("%s line %d: Unexpected reverse seek.", DATABASE_C_FILE, 327);
        pos = app_file->tell(database->file);
        while (offset <= 0 && pos > 0) {
            prev = c;
            app_file->seek(database->file, -1, SEEK_CUR);
            c = app_file->getc(database->file);
            app_file->seek(database->file, -1, SEEK_CUR);
            pos--;
            if (pos == 0 || (prev != '\n' && prev != '\r' && (c == '\n' || c == '\r') && !in_quotes)) {
                offset++;
                database->record--;
            }
            if (c == '"')
                in_quotes = !in_quotes;
        }
        if (pos > 0)
            app_file->getc(database->file);
    }
    return database->record;
}

/* Returns the database's record count, counting the records once by seeking 10000 records on and putting the file
   position and the record index back.
   note: a last record without a line end is not counted, and a seek that finds all 10000 records stops the count one
   below the record it reached (9999 from the start). */
int __cdecl dbs_RecordCount(dbs_database *db)
{
    dbs_database *database = db;
    int saved_record;
    int pos;

    if (database->count < 0) {
        pos = app_file->tell(database->file);
        saved_record = database->record;
        database->count = dbs_RecordSeek(db, 10000, SEEK_CUR);
        app_file->seek(database->file, pos, SEEK_SET);
        database->record = saved_record;
    }
    return database->count;
}

/* Returns the size in bytes of the current record, from the file position to the start of the record after the record
   index, and puts the file position and the record index back.
   note: after a dbs_RecordSeek that had to read forward, the index is one below the record the file stands at, and
   the size comes out as 0; and a last record with its line end comes out one byte short, since the end's offset is
   recorded one byte before the end of the file. */
int __cdecl dbs_RecordSize(dbs_database *db)
{
    dbs_database *database = db;
    int size;
    int saved_record;
    int start;

    start = app_file->tell(database->file);
    saved_record = database->record;
    dbs_RecordSeek(db, 1, SEEK_CUR);
    size = app_file->tell(database->file) - start;
    app_file->seek(database->file, start, SEEK_SET);
    database->record = saved_record;
    return size;
}

/* Reads the current record into the buffer, at most size-1 bytes, and puts the file position back; returns 0. */
int __cdecl dbs_RecordGet(dbs_database *db, char *buffer, int size)
{
    dbs_database *database = db;
    int needed;     /* the record's size and its terminator */
    int pos;

    needed = dbs_RecordSize(db) + 1;
    if (needed < size)
        size = needed;
    pos = app_file->tell(database->file);
    app_file->read(database->file, buffer, size - 1);
    /* note: the terminator goes to buffer[size], one past the size-1 bytes read: with the caller's own size it is
       one past the buffer, and buffer[size - 1] keeps what it held */
    buffer[size] = '\0';
    app_file->seek(database->file, pos, SEEK_SET);
    return 0;
}

/* Returns how many comma-separated fields the current record has (commas inside quotes do not count), and puts
   the file position back. */
int __cdecl dbs_FieldCount(dbs_database *db)
{
    dbs_database *database = db;
    int c;
    int count;
    int in_quotes;
    int pos;

    count = 1;
    in_quotes = 0;
    pos = app_file->tell(database->file);
    do {
        c = app_file->getc(database->file);
        if (c == '"')
            in_quotes = !in_quotes;
        if (c == ',' && !in_quotes)
            count++;
    } while (c != -1 && (in_quotes || (c != '\n' && c != '\r')));
    app_file->seek(database->file, pos, SEEK_SET);
    return count;
}

/* Copies field `field` of the current record into the buffer without the quotes around it (a doubled quote inside
   quotes gives one), at most size-1 characters and terminated, and puts the file position back; returns 0. */
int __cdecl dbs_FieldGet(dbs_database *db, char *buffer, int size, int field)
{
    dbs_database *database = db;
    int c;
    int prev;
    int in_quotes;
    int pos;

    c = 0;
    in_quotes = 0;
    pos = app_file->tell(database->file);
    do {
        prev = c;
        c = app_file->getc(database->file);
        if ((c == '\n' || c == '\r') && !in_quotes)
            break;
        if (c == ',' && !in_quotes)
            field--;
        else if (c == '"')
            in_quotes = !in_quotes;
        /* note: at the end of the file c is -1, which passes every test here, so a field that ends the file without
           a line end gets (char)-1 copied as its last character where the buffer has room */
        if (field == 0 && (in_quotes || c != ',') && (c != '"' || (in_quotes && c == '"' && prev == '"'))) {
            if (size <= 1)
                break;
            *buffer++ = (char)c;
            size--;
        }
    } while (c != -1 && field >= 0);
    *buffer++ = '\0';
    app_file->seek(database->file, pos, SEEK_SET);
    return 0;
}

/* Script native: returns one more than the number of characters in one field of the database's current record:
   those between its commas, where a quote counts only after a quote (a doubled quote counts once, an empty quoted
   field one) and the end of the file counts as one where the field ends there; leaves the file where it found it. */
int __cdecl dbs_FieldSize(dbs_database *db, int field)
{
    dbs_database *database = db;
    int size;
    int c;
    int prev;
    int in_quotes;
    int pos;

    c = 0;
    in_quotes = 0;
    size = 0;
    pos = app_file->tell(database->file);
    do {
        prev = c;
        c = app_file->getc(database->file);
        if ((c == '\n' || c == '\r') && !in_quotes)
            break;
        if (c == ',' && !in_quotes)
            field--;
        else if (c == '"')
            in_quotes = !in_quotes;
        /* note: unlike dbs_FieldGet, the doubled quote counts without in_quotes, so an empty quoted field ("")
           counts one character dbs_FieldGet does not copy; and the end of the file (c == -1) passes every test, so
           a field that ends the file without a line end counts it as one character more */
        if (field == 0 && (in_quotes || c != ',') && (c != '"' || (c == '"' && prev == '"')))
            size++;
    } while (c != -1 && field >= 0);
    app_file->seek(database->file, pos, SEEK_SET);
    return size + 1;
}

/* Writes the database's .csi index: the database's length, record count and field count, then each record's
   offset, behind a progress bar; with no path given, asks for the database through the requester first. */
void __cdecl dbs_IndexCreate(char *dir, char *file)
{
    dbs_database *db;
    int file_len;
    int field_count;
    int record_count;
    int record;
    void *bar;
    char path[200];
    void *fp;

    if ((dir != NULL && file != NULL) || swe_DatabaseChoose(dbs_index_dir, dbs_index_file, NULL, NULL) == 0) {
        if (dir == NULL || file == NULL) {
            dir = dbs_index_dir;
            file = dbs_index_file;
        }
        sprintf(path, "%s%s", dir, file);
        fp = app_file->open(path, "rb");
        if (fp != NULL) {
            file_len = app_file->length(fp);
            app_file->close(fp);
            if (strlen(path) > 4) {
                path[strlen(path) - 4] = '\0';      /* the extension gives way to .csi */
                strcat(path, ".csi");
                app_directory->remove(path);
                db = dbs_DatabaseOpen(dir, file);
                if (db != NULL) {
                    record_count = dbs_RecordCount(db);
                    field_count = dbs_FieldCount(db);
                    fp = app_file->open(path, "wt");
                    if (fp != NULL) {
                        /* 100: the index's first number, which dbs_DatabaseOpen reads and does not use */
                        app_file->printf(fp, "%d %ld %d %d\n", 100, file_len, record_count, field_count);
                        bar = app_gui->dialog.bar_open(NULL, "Processing Records", "Cancel", 'c');
                        for (record = 0; record < record_count; record++) {
                            if (bar != NULL)
                                app_gui->dialog.bar_update(bar, record, record_count, "Record %d/%d", record,
                                                           record_count);
                            dbs_RecordSeek(db, record, SEEK_SET);
                            app_file->printf(fp, "%ld\n", db->offsets[record]);
                        }
                        if (bar != NULL)
                            app_gui->dialog.bar_close(bar);
                        app_file->close(fp);
                    }
                    dbs_DatabaseClose(db);
                }
            }
        }
    }
}

/* Copies one line into dst, skipping the spaces and tabs in front of it and dropping up to two trailing CR or LF
   characters; the view loaders use it to copy a line of the file into an object's field. */
void __cdecl str_CopyLine(char *dst, char *src)
{
    while (*src != '\0' && (*src == ' ' || *src == '\t'))
        src++;
    strcpy(dst, src);
    if (*dst == '\0')
        return;
    if (dst[strlen(dst) - 1] == '\n' || dst[strlen(dst) - 1] == '\r')
        dst[strlen(dst) - 1] = '\0';
    if (*dst == '\0')
        return;
    if (dst[strlen(dst) - 1] == '\n' || dst[strlen(dst) - 1] == '\r')
        dst[strlen(dst) - 1] = '\0';
}

/* Script native: skips spaces and tabs and then as many tokens as asked, each ended by a space, a tab or the end of
   the string (a line end is part of a token), and returns where it stopped: right behind the last one, or at the
   next token for a count of 0. */
char * __cdecl str_SkipTokens(char *string, int count)
{
    while (*string == ' ' || *string == '\t')
        string++;
    while (count--) {
        while (*string == ' ' || *string == '\t')
            string++;
        while (*string != '\0' && *string != ' ' && *string != '\t')
            string++;
    }
    return string;
}

/* Script native: reads a decimal number out of the string with sscanf's "%ld", stores it through its second
   argument (0 where there is none) and returns the position after the whole token there: the next blank or control
   character, however much of the token the number took. */
char * __cdecl str_ReadLong(char *string, int *value)
{
    *value = 0;
    sscanf(string, "%ld", value);
    while (*string > 0 && *string <= ' ')
        string++;
    while (*string < 0 || *string > ' ')
        string++;
    return string;
}

/* Script native: reads a hexadecimal number out of the string with sscanf's "%lx", stores it through its second
   argument (0 where there is none) and returns the position after the whole token there: the next blank or control
   character, however much of the token the number took. */
char * __cdecl str_ReadHexLong(char *string, uint *value)
{
    *value = 0;
    sscanf(string, "%lx", value);
    while (*string > 0 && *string <= ' ')
        string++;
    while (*string < 0 || *string > ' ')
        string++;
    return string;
}

/* Script native: copies the next whitespace-separated token into the buffer, at most size-1 characters and
   NUL-terminated, and returns the position after the characters it copied, which is inside a token that does not
   fit; with a size of 0 or less it only skips the blanks in front. */
char * __cdecl str_ReadToken(char *string, char *token, int size)
{
    while (*string > 0 && *string <= ' ')
        string++;
    if (size > 0) {
        while (*string < 0 || *string > ' ') {
            if (--size == 0)
                break;
            *token++ = *string++;
        }
        *token++ = '\0';
    }
    return string;
}

/* Script native: copies the text up to its first control character (0 to 31: a line end, but a tab too) into the
   buffer, at most size-1 characters and NUL-terminated, skips the run of control characters from 1 to 31 there and
   returns the position after it; with a size of 0 or less it does nothing. */
char * __cdecl str_ReadLine(char *string, char *line, int size)
{
    if (size > 0) {
        while (*string < 0 || *string >= ' ') {
            if (--size == 0)
                break;
            *line++ = *string++;
        }
        while (*string > 0 && *string < ' ')
            string++;
        *line = '\0';
    }
    return string;
}

/* Script native: skips as many lines as asked, line ends included, and returns where it stopped; a run of CR and LF
   ends one line, so the empty lines behind it go with it uncounted. */
char * __cdecl str_SkipLines(char *string, int count)
{
    while (count--) {
        while (*string != '\0' && *string != '\n' && *string != '\r')
            string++;
        while (*string == '\n' || *string == '\r')
            string++;
    }
    return string;
}
