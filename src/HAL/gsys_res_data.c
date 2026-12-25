/* gsys_res.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

uint gsys_res_cache_size;
gsys_reshandle gsys_res_handles[16];
gsys_resjob gsys_res_jobs[8];
gsys_resmap *gsys_res_map;
void *gsys_res_cache;
CRITICAL_SECTION gsys_res_lock;
int gsys_res_jobs_free;
gsys_file *gsys_res_datafile;
uint UINT_006df160;
int gsys_res_job_cur;
int gsys_res_jobmsgs_free;
gsys_resmsg gsys_res_jobmsgs[8];
int gsys_res_map_count;
gsys_resmap *gsys_pc_resmap;
gsys_resfile gsys_res_files[4];
int gsys_res_thread;
int gsys_res_job_next;
int gsys_res_jobmsg_next;
uint gsys_pc_resmap_size;
uint UINT_006df3fc;
