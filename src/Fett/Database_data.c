/* Database.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

dbs_database *dbs_database_cache[3];
int dbs_cache_enabled;
int dbs_cache_bypass_count;
char dbs_index_dir[200];
char dbs_index_file[64];
