#include "rs3d_decls.h"

/* prc: sorting and filtering of Sweet's text databases, for the editor's Tools menu and for scripts: each
   writes records of one database to a new file, all of them in the order of one field, or those whose field
   compares with a value as asked, and asks the user for the files, and for the value to filter by, where it
   is not given them. strcmpi is their comparison, also a script native: numbers go by their value, other
   text without regard to case, single quotes and square brackets. */

#ifndef SEEK_SET
#define SEEK_SET 0
#endif

#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')

/* Writes record of db to file as one CSV line: each field quoted, its quotes doubled, and followed
   by a comma (an empty field is the comma alone), then CR LF. */
void __cdecl prc_WriteRecord(void *file, dbs_database *db, int record, int num_fields)
{
    int field;
    int i;

    dbs_RecordSeek(db, record, SEEK_SET);
    for (field = 0; field < num_fields; field++) {
        dbs_FieldGet(db, FieldBuffer, 9999, field);
        for (i = 0; FieldBuffer[i]; i++) {
            if (FieldBuffer[i] == '"') {
                memmove(&FieldBuffer[i + 1], &FieldBuffer[i], 9999 - i);
                i++;
            }
        }
        if (FieldBuffer[0]) {
            app_file->putc(file, '"');
            app_file->write(file, FieldBuffer, strlen(FieldBuffer));
            app_file->putc(file, '"');
            app_file->putc(file, ',');
        } else {
            app_file->printf(file, ",");
        }
    }
    app_file->putc(file, '\r');
    app_file->putc(file, '\n');
}

/* Compares two strings without regard to case, skipping single quotes and square brackets until one
   of them ends; whatever the other has left then, a bracket too, makes it the greater (a character
   above 127, which is negative, the lower). Returns -1, 0 or 1. */
int __cdecl strcmpi_text(char *s1, char *s2)
{
    while (*s1 && *s2) {
        if (*s1 == '\'' || *s1 == '[' || *s1 == ']') {
            s1++;
        } else if (*s2 == '\'' || *s2 == '[' || *s2 == ']') {
            s2++;
        } else {
            if (tolower(*s1) != tolower(*s2))
                return tolower(*s1) > tolower(*s2) ? 1 : -1;
            if (!*s1)
                return 0;
            s1++;
            s2++;
        }
    }
    return *s1 == *s2 ? 0 : *s1 > *s2 ? 1 : -1;
}

/* Fett's comparison of database fields, also a script native: skips a leading '[' of each string
   and, unless both start with a digit, what the two have in common, case ignored; then skips a
   square bracket where either has one and compares two numbers by value and anything else as
   strcmpi_text does. Returns a negative, zero or positive value.
   note: where the first string has ended behind that bracket it is the lower, even if the second has
   too: two texts that differ in a closing bracket at the end alone give -1 either way round. */
int __cdecl strcmpi(char *s1, char *s2)
{
    int result;

    if (*s1 == '[')
        s1++;
    if (*s2 == '[')
        s2++;
    if (!IS_DIGIT(*s1) || !IS_DIGIT(*s2)) {
        while (toupper(*s1) == toupper(*s2)) {
            if (!*s1 && !*s2)
                return 0;
            s1++;
            s2++;
        }
    }
    if (*s1 == '[' || *s1 == ']')
        s1++;
    if (*s2 == '[' || *s2 == ']')
        s2++;
    if (!*s1)
        return -1;
    if (!*s2)
        return 1;
    if (!IS_DIGIT(*s1) || !IS_DIGIT(*s2))
        result = strcmpi_text(s1, s2);
    else
        result = atoi(s1) - atoi(s2);
    return result;
}

/* Script native: writes the records of a database to a new CSV file in ascending order of one field,
   records of equal keys in their old order, under a progress bar. Without a source or an output
   name it asks for them first, and with the source it offers the fields to choose
   from too, starting at field. */
void __cdecl prc_SortDatabase(char *dir, char *file, char *out_dir, char *out_file, int field)
{
    dbs_database *db;
    int best_record;
    int cmp;
    int last_record;
    int num_fields;
    int record_count;
    int record;
    int candidate;
    void *bar;
    void *out_handle;

    if (!dir || !file) {
        if (swe_DatabaseChoose(ProcessDir, ProcessFile, NULL, &field))
            return;
    }
    if (!out_dir || !out_file) {
        if (app_gui->dialog.get_file(NULL, "^f02Create Database...", ProcessOutDir, ProcessOutFile,
                                     &DatabaseFileFilter, ProcessOutDir, ProcessOutFile))
            return;
    }
    if (!dir)
        dir = ProcessDir;
    if (!file)
        file = ProcessFile;
    if (!out_dir)
        out_dir = ProcessOutDir;
    if (!out_file)
        out_file = ProcessOutFile;

    db = dbs_DatabaseOpen(dir, file);
    if (!db)
        return;
    record_count = dbs_RecordCount(db);
    num_fields = dbs_FieldCount(db);
    sprintf(ProcessOutPath, "%s%s", out_dir, out_file);
    out_handle = app_file->open(ProcessOutPath, "wb");
    if (out_handle) {
        bar = app_gui->dialog.bar_open(NULL, "Processing Records", "Cancel", 'c');
        CompareBuffer[0] = '\0';
        last_record = -1;
        for (record = 0; record < record_count; record++) {
            if (bar)
                app_gui->dialog.bar_update(bar, record, record_count, "Record %d/%d", record,
                                           record_count);
            /* the lowest key after the one written last */
            SortKeyBuffer[0] = '\0';
            best_record = -1;
            for (candidate = 0; candidate < record_count; candidate++) {
                dbs_RecordSeek(db, candidate, SEEK_SET);
                dbs_FieldGet(db, FieldBuffer, 9999, field);
                cmp = strcmpi(FieldBuffer, CompareBuffer);
                if (cmp > 0 || (cmp == 0 && candidate > last_record)) {
                    cmp = strcmpi(FieldBuffer, SortKeyBuffer);
                    if (cmp < 0 || best_record < 0) {
                        strcpy(SortKeyBuffer, FieldBuffer);
                        best_record = candidate;
                    }
                }
            }
            prc_WriteRecord(out_handle, db, best_record, num_fields);
            strcpy(CompareBuffer, SortKeyBuffer);
            last_record = best_record;
        }
        if (bar)
            app_gui->dialog.bar_close(bar);
        app_file->close(out_handle);
    }
    dbs_DatabaseClose(db);
}

/* Script native: writes to a new CSV file the records of a database whose field compares with value
   as mode asks (0 equal, 1 different, 2 less, 3 greater, 4 the same first character, case ignored),
   under a progress bar. Without a source, an output name or a value it asks for them first,
   and with the source it offers the fields to choose from too, starting at field. */
void __cdecl prc_FilterDatabase(char *dir, char *file, char *out_dir, char *out_file, int field,
                                char *value, int mode)
{
    dbs_database *db;
    int match;
    int num_fields;
    int record_count;
    int record;
    int written;
    void *bar;
    void *out_handle;

    if (!dir || !file) {
        if (swe_DatabaseChoose(ProcessDir, ProcessFile, NULL, &field))
            return;
    }
    if (!out_dir || !out_file) {
        if (app_gui->dialog.get_file(NULL, "^f02Create Database...", ProcessOutDir, ProcessOutFile,
                                     &DatabaseFileFilter, ProcessOutDir, ProcessOutFile))
            return;
    }
    if (!dir)
        dir = ProcessDir;
    if (!file)
        file = ProcessFile;
    if (!out_dir)
        out_dir = ProcessOutDir;
    if (!out_file)
        out_file = ProcessOutFile;
    if (!value) {
        if (app_gui->dialog.get_string(NULL, "^f02Check Against...", 1999, CompareBuffer, ""))
            return;
    }
    if (value)
        strcpy(CompareBuffer, value);

    db = dbs_DatabaseOpen(dir, file);
    if (!db)
        return;
    record_count = dbs_RecordCount(db);
    num_fields = dbs_FieldCount(db);
    sprintf(ProcessOutPath, "%s%s", out_dir, out_file);
    out_handle = app_file->open(ProcessOutPath, "wb");
    if (out_handle) {
        bar = app_gui->dialog.bar_open(NULL, "Processing Records", "Cancel", 'c');
        written = 0;
        for (record = 0; record < record_count; record++) {
            if (bar)
                app_gui->dialog.bar_update(bar, record, record_count, "Record %d/%d, %d written",
                                           record, record_count, written);
            dbs_RecordSeek(db, record, SEEK_SET);
            dbs_FieldGet(db, FieldBuffer, 9999, field);
            match = strcmpi(FieldBuffer, CompareBuffer);
            switch (mode) {
            case 0:
                match = match == 0;
                break;
            case 1:
                match = match != 0;
                break;
            case 2:
                match = match < 0;
                break;
            case 3:
                match = match > 0;
                break;
            case 4:
                match = toupper(FieldBuffer[0]) == toupper(CompareBuffer[0]);
                break;
            }
            if (match) {
                written++;
                prc_WriteRecord(out_handle, db, record, num_fields);
            }
        }
        if (bar)
            app_gui->dialog.bar_close(bar);
        app_file->close(out_handle);
    }
    dbs_DatabaseClose(db);
}
