/* message.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

ushort message_free_node;
message_obj **free_obj;
message_omem *message_omem_large;
message_node *nodes_pool;
message_obj *obj_pool;
message_omem *message_omem_small;
