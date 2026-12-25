#include "rs3d_decls.h"

/* interp: the clami interpreter: it carries out the statements, declarations and expressions of Sweet's
   scripts, a C-like language, for the threads code.c keeps. A thread's clami_context has a stack of nesting
   states, and each step hands the top state to its handler, so a script can be left after any step of an
   expression and gone on with later. It runs a script's text or its compiled form, and it is the compiler
   too: in compile mode (clami_compiling) the same functions read the text without running it and append what
   they read as '$' records, the jumps with their distances; when the script is run, they read these records
   in place of the text. break, continue and goto are not implemented. */

/* Appends one byte to the compiled output; the calling function returns -238 when it is full. */
#ifndef CLAMI_PUT_BYTE
#define CLAMI_PUT_BYTE(c)                                   \
    do {                                                    \
        if (*clami_output_len + 1 > clami_output_max)       \
            return -238;                                    \
        clami_output[*clami_output_len] = (c);              \
        *clami_output_len = *clami_output_len + 1;          \
    } while (0)
#endif

/* Appends a 4-byte jump distance to the compiled output.
   note: it tests for 4 bytes but moves the output position by 6. */
#ifndef CLAMI_PUT_JUMP
#define CLAMI_PUT_JUMP(distance)                            \
    do {                                                    \
        if (*clami_output_len + 4 > clami_output_max)       \
            return -238;                                    \
        *(int *)(clami_output + *clami_output_len) = (distance); \
        *clami_output_len = *clami_output_len + 6;          \
    } while (0)
#endif

/* A character of a symbol or a keyword. */
#ifndef CLAMI_IS_SYMBOL_CHAR
#define CLAMI_IS_SYMBOL_CHAR(c)                             \
    (((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z') || \
     ((c) >= '0' && (c) <= '9') || (c) == '_')
#endif

/* Appends a 2-byte value to the compiled output. */
#ifndef CLAMI_PUT_SHORT
#define CLAMI_PUT_SHORT(value)                              \
    do {                                                    \
        if (*clami_output_len + 2 > clami_output_max)       \
            return -238;                                    \
        *(short *)(clami_output + *clami_output_len) = (short)(value); \
        *clami_output_len = *clami_output_len + 2;          \
    } while (0)
#endif

/* Appends a 4-byte value to the compiled output.
   note: it tests for 4 bytes but moves the output position by 6. */
#ifndef CLAMI_PUT_INT
#define CLAMI_PUT_INT(value)                                \
    do {                                                    \
        if (*clami_output_len + 4 > clami_output_max)       \
            return -238;                                    \
        *(int *)(clami_output + *clami_output_len) = (value); \
        *clami_output_len = *clami_output_len + 6;          \
    } while (0)
#endif

/* Pushes a nesting state that inherits, as 0 or 1, whether the state below it has any flag set;
   the enclosing function returns -203 when the 50 states are used up. */
#define PUSH_STATE(ctx, new_state) \
    do { \
        int parent_flags = (ctx)->states[(ctx)->depth].flags; \
        int pushed = (new_state); \
        (ctx)->depth++; \
        if ((ctx)->depth >= 50) \
            return -203; \
        (ctx)->states[(ctx)->depth].state = pushed; \
        (ctx)->states[(ctx)->depth].flags = parent_flags ? 1 : 0; \
    } while (0)

/* Gives the interpreter the native table, the constant table and the symbol-table services it
   resolves names against. */
int __cdecl code_initinterp(clami_native *natives, int num_natives, clami_constant *constants,
                            int num_constants, clami_symtable_services *symtab)
{
    clami_symtab = symtab;
    clami_natives = natives;
    clami_num_natives = num_natives;
    clami_constants = constants;
    clami_num_constants = num_constants;
    return 0;
}

/* The counterpart of code_initinterp: there is nothing to undo. */
void __cdecl code_exitinterp(void)
{
}

/* code_interpret in compile mode: the script is read without being run, and its compiled form goes
   to out, at most out_max bytes, from *out_len on. */
int __cdecl code_docompile(clami_context *ctx, int single_step, char *out, int *out_len, int out_max)
{
    int err;

    clami_output = out;
    clami_output_len = out_len;
    clami_output_max = out_max;
    clami_compiling = 1;
    ctx->states[ctx->depth].flags = (ctx->states[ctx->depth].flags & 1) | 2;
    err = code_interpret(ctx, single_step);
    clami_compiling = 0;
    return err;
}

/* Runs a context's nesting-state machine: each turn hands the top state to its handler, until an
   expression step (0), the end of the code or a return statement (-1), an error (its code, reported)
   or, with single_step, one state (0). A keyword that code_getkeyword refuses outside every statement
   gives -1, too, and is not reported. */
int __cdecl code_interpret(clami_context *ctx, int single_step)
{
    for (;;) {
        switch (ctx->states[ctx->depth].state) {
        case 0:
            if (ctx->pc >= ctx->end)
                return -1;
            PUSH_STATE(ctx, 5);
            break;

        case 5:
        case 6:
            clami_popped_state = ctx->states[ctx->depth].state;
            ctx->depth--;
            ctx->status = (short)code_getkeyword(ctx, 0);
            if (ctx->status < 0)
                return ctx->states[ctx->depth].state == 0 ? -1 : code_reporterror(ctx->status);
            if (clami_popped_state == 6 || ctx->status == 0x22)
                break;
            if (ctx->status == 0x1f) {
                PUSH_STATE(ctx, 8);
                break;
            }
            clami_last_error = code_startstatement(ctx, ctx->status);
            if (clami_last_error != 0)
                return code_reporterror(clami_last_error);
            clami_last_error = code_startdeclaration(ctx, ctx->status);
            if (clami_last_error != 0)
                return code_reporterror(clami_last_error);
            break;

        case 7:
            ctx->status = (short)code_getkeyword(ctx, 1);
            ctx->depth--;
            if (ctx->status < 0) {
                if (ctx->status == -202) {
                    while (ctx->states[ctx->depth].state == 0x13 ||
                           ctx->states[ctx->depth].state == 0x93)
                        ctx->depth--;
                    if (ctx->states[ctx->depth].state == 0)
                        return -1;
                }
                return code_reporterror(ctx->status);
            }
            break;

        case 8:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b:
        case 0x4c:
        case 0x4d:
        case 0x4e:
            ctx->status = (short)code_evaluate(ctx);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            return 0;

        case 9:
            ctx->status = (short)code_getprimary(ctx, &ctx->token, &ctx->token_len);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 10:
            ctx->status = (short)code_getoperator(ctx, 0);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 11:
            ctx->status = (short)code_getoperator(ctx, 1);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 12:
            ctx->status = (short)code_getsymbol(ctx, &ctx->token, &ctx->token_len);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 13:
            ctx->status = (short)code_getarrayinit(ctx);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 14:
            ctx->status = (short)code_getterminator(ctx, ctx->states[ctx->depth].data.level);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        case 15:
            ctx->status = (short)code_getbody(ctx, &ctx->token, &ctx->token_len);
            if (ctx->status < 0)
                return code_reporterror(ctx->status);
            ctx->depth--;
            break;

        default:
            /* statements, declarations and parameter binding go on while they stay on top */
            while ((ctx->states[ctx->depth].state >= 0x11 &&
                    ctx->states[ctx->depth].state <= 0x28) ||
                   (ctx->states[ctx->depth].state >= 0x91 &&
                    ctx->states[ctx->depth].state <= 0xa8)) {
                clami_last_error = code_continuestatement(ctx, ctx->status,
                                                          (char *)ctx->base + ctx->token, ctx->token_len);
                if (clami_last_error != 0)
                    return code_reporterror(clami_last_error);
            }
            while (ctx->states[ctx->depth].state >= 0x32 &&
                   ctx->states[ctx->depth].state <= 0x41) {
                clami_last_error = code_continuedeclaration(ctx, ctx->status,
                                                            (char *)ctx->base + ctx->token, ctx->token_len);
                if (clami_last_error != 0)
                    return code_reporterror(clami_last_error);
            }
            while (ctx->states[ctx->depth].state >= 1 && ctx->states[ctx->depth].state <= 4) {
                clami_last_error = code_bindparams(ctx, ctx->status, (char *)ctx->base + ctx->token,
                                                   ctx->token_len);
                if (clami_last_error != 0)
                    return code_reporterror(clami_last_error);
            }
            break;
        }

        if (single_step != 0)
            return 0;
    }
}

/* Starts the statement of a control keyword by pushing its nesting states, or ends a block at its
   closing brace. An else without its if gives -211, a brace that closes no block -210, and break,
   continue and goto, which are not implemented, -201; any other keyword is left alone (0). */
int __cdecl code_startstatement(clami_context *ctx, int keyword)
{
    switch (keyword) {
    case 0:
        PUSH_STATE(ctx, 0x19);
        PUSH_STATE(ctx, 8);
        return 0;

    case 1:
        PUSH_STATE(ctx, 0x11);
        PUSH_STATE(ctx, 8);
        return 0;

    case 2:
        PUSH_STATE(ctx, 0x16);
        ctx->states[ctx->depth].pos = ctx->pc - ctx->base;
        PUSH_STATE(ctx, 8);
        return 0;

    case 5:
        PUSH_STATE(ctx, 0x23);
        ctx->states[ctx->depth].pos = ctx->pc - ctx->base;
        PUSH_STATE(ctx, 5);
        return 0;

    case 6:
        return -211;

    case 8:
        PUSH_STATE(ctx, 0x27);
        PUSH_STATE(ctx, 8);
        return 0;

    case 0x1c:
        PUSH_STATE(ctx, 0x28);
        PUSH_STATE(ctx, 5);
        return 0;

    case 0x1d:
        if (ctx->states[ctx->depth].state != 0x28)
            return -210;
        ctx->depth--;
        return 0;

    case 3:
    case 4:
    case 7:
    case 0x1e:
        native_printf("Sorry, not implemented yet");
        return -201;

    default:
        return 0;
    }
}

/* Advances an if/else, while, for, do-while or return statement after its expression or body ended
   with token: tests ctx->result, has a body that is not to run skipped (flags 2), repeats one by
   setting pc back, and emits and patches the compiled jumps. States with 0x80 set are the ones whose
   condition was false. */
int __cdecl code_continuestatement(clami_context *ctx, int token, char *start, int len)
{
    switch (ctx->states[ctx->depth].state) {
    /* if: the condition ended */
    case 0x11:
        if (token != 1) {
            return -222;
        }
        if (ctx->result != 0) {
            ctx->states[ctx->depth].state = 0x12;
            ctx->states[ctx->depth].flags &= 1;
        } else {
            ctx->states[ctx->depth].state = 0x92;
            ctx->states[ctx->depth].flags = (ctx->states[ctx->depth].flags & 1) | 2;
        }
        code_emitjump(ctx);
        PUSH_STATE(ctx, 5);
        break;

    /* if: the body ended, an else may follow */
    case 0x12:
    case 0x92:
        code_patchjump(ctx);
        ctx->states[ctx->depth].state++;
        PUSH_STATE(ctx, 7);
        break;

    case 0x13:
    case 0x93:
        if (token == 6) {
            ctx->states[ctx->depth].state++;
            PUSH_STATE(ctx, 6);
        } else {
            ctx->depth--;
        }
        break;

    /* else: its body runs where the if's did not */
    case 0x14:
    case 0x94:
        if (ctx->states[ctx->depth].state == 0x14) {
            ctx->states[ctx->depth].flags = (ctx->states[ctx->depth].flags & 1) | 2;
        } else {
            ctx->states[ctx->depth].flags &= 1;
        }
        ctx->states[ctx->depth].state++;
        code_emitjump(ctx);
        PUSH_STATE(ctx, 5);
        break;

    case 0x15:
    case 0x95:
        code_patchjump(ctx);
        ctx->depth--;
        break;

    /* while: the condition ended */
    case 0x16:
        if (token != 1) {
            return -222;
        }
        if (ctx->result != 0) {
            ctx->states[ctx->depth].state = 0x17;
            ctx->states[ctx->depth].flags &= 1;
        } else {
            ctx->states[ctx->depth].state = 0x97;
            ctx->states[ctx->depth].flags = (ctx->states[ctx->depth].flags & 1) | 2;
        }
        code_emitjump(ctx);
        PUSH_STATE(ctx, 5);
        break;

    /* while: the body ended, back to the condition */
    case 0x17:
        code_patchjump(ctx);
        if (ctx->states[ctx->depth].flags == 0) {
            ctx->pc = ctx->base + ctx->states[ctx->depth].pos;
            ctx->states[ctx->depth].state = 0x16;
            PUSH_STATE(ctx, 8);
        } else {
            ctx->depth--;
        }
        break;

    case 0x97:
        code_patchjump(ctx);
        ctx->depth--;
        break;

    /* for: the first expression ended; pos is where the condition starts */
    case 0x19:
        if (token != 2) {
            if (token != 3) {
                return -228;
            }
            ctx->states[ctx->depth].state++;
            ctx->states[ctx->depth].pos = ctx->pc - ctx->base;
        }
        PUSH_STATE(ctx, 8);
        break;

    /* for: the condition ended; len is where the step expression starts */
    case 0x1a:
        if (token != 2) {
            if (token != 3) {
                return -228;
            }
            if (ctx->result != 0) {
                ctx->states[ctx->depth].state = 0x1b;
            } else {
                ctx->states[ctx->depth].state = 0x9b;
            }
            ctx->states[ctx->depth].len = ctx->pc - ctx->base;
            ctx->states[ctx->depth].flags = (ctx->states[ctx->depth].flags & 1) | 2;
        }
        code_emitjump(ctx);
        PUSH_STATE(ctx, 8);
        break;

    /* for: the step expression, skipped so far, ended; the body follows.
       note: of step expressions with commas between them, only the first is skipped here and runs
       after the body: the others run before each body, as the flag is clear by then, and not after it, as
       0x1d does not look at token */
    case 0x1b:
        ctx->states[ctx->depth].flags &= 1;
        /* fall through */
    case 0x9b:
        code_patchjump(ctx);
        if (token != 2) {
            if (token != 1) {
                return -222;
            }
            ctx->states[ctx->depth].state++;
        }
        code_emitjump(ctx);
        PUSH_STATE(ctx, 5);
        break;

    /* for: the body ended, on to the step expression */
    case 0x1c:
        code_patchjump(ctx);
        if (ctx->states[ctx->depth].flags == 0) {
            ctx->states[ctx->depth].state++;
            ctx->pc = ctx->base + ctx->states[ctx->depth].len;
            PUSH_STATE(ctx, 8);
        } else {
            ctx->depth--;
        }
        break;

    case 0x9c:
        code_patchjump(ctx);
        ctx->depth--;
        break;

    /* for: the step expression ended, back to the condition */
    case 0x1d:
        ctx->states[ctx->depth].state = 0x1a;
        ctx->pc = ctx->base + ctx->states[ctx->depth].pos;
        PUSH_STATE(ctx, 8);
        break;

    /* do: the body ended, its while follows */
    case 0x23:
        ctx->states[ctx->depth].state++;
        PUSH_STATE(ctx, 6);
        break;

    case 0x24:
        if (token != 2) {
            return -220;
        }
        ctx->states[ctx->depth].state++;
        PUSH_STATE(ctx, 8);
        break;

    /* do: the condition ended, back to the body or on to the end of the statement */
    case 0x25:
        if (token != 1) {
            return -222;
        }
        if (ctx->result != 0 && ctx->states[ctx->depth].flags == 0) {
            ctx->states[ctx->depth].state = 0x23;
            ctx->pc = ctx->base + ctx->states[ctx->depth].pos;
            PUSH_STATE(ctx, 5);
        } else {
            ctx->states[ctx->depth].state++;
            PUSH_STATE(ctx, 14);
            ctx->states[ctx->depth].data.level = 0;
        }
        break;

    case 0x26:
        if (token != 3) {
            return -228;
        }
        ctx->depth--;
        break;

    /* return: -1 ends the run, unless the statement was skipped */
    case 0x27:
        ctx->depth--;
        if (ctx->states[ctx->depth].flags == 0) {
            return -1;
        }
        break;

    /* the next statement at the same level */
    case 0x28:
        PUSH_STATE(ctx, 5);
        break;
    }
    return 0;
}

/* Pushes the declaration states for static (9), public (10) or a type keyword (13 to 26); unsigned
   and signed (11 and 12) are not implemented. */
int __cdecl code_startdeclaration(clami_context *ctx, int keyword)
{
    switch (keyword) {
    case 9:
        PUSH_STATE(ctx, 0x32);
        ctx->states[ctx->depth].modifiers = 1;
        PUSH_STATE(ctx, 6);
        break;

    case 10:
        PUSH_STATE(ctx, 0x32);
        ctx->states[ctx->depth].modifiers = 2;
        PUSH_STATE(ctx, 6);
        break;

    case 11:
    case 12:
        native_printf("Sorry, Keyword not yet implemented");
        return -201;

    default:
        if (keyword > 12 && keyword < 27) {
            PUSH_STATE(ctx, 0x32);
            ctx->states[ctx->depth].modifiers = 0;
        }
        break;
    }
    return 0;
}

/* The innermost open construct of the script. */
#define TOP (ctx->states[ctx->depth])

/* Advances a declaration after its type, name, array size or initializer: allocates variables in
   the public, static, parent or local symbol table, assigns scalar, array-list and string
   initializers, and defines procedures through code_definesub. */
int __cdecl code_continuedeclaration(clami_context *ctx, int token, char *start, int len)
{
    int symtab;
    int count;
    int *sub_var;
    void *existing;
    void *created;
    void *var;
    char *text;

    switch (TOP.state) {
    case 0x32: /* the type */
        if (token < 13 || token > 26)
            return -226;
        TOP.kind = (short)token;
        TOP.state = 0x33;
        PUSH_STATE(ctx, 0xc);
        break;

    case 0x33: /* the name */
        switch (token) {
        case 1:
        case 2:
        case 5:
            if (TOP.flags == 0) {
                symtab = (TOP.modifiers & 2) ? 0
                       : (TOP.modifiers & 1) ? ctx->statics
                       : (ctx->is_root && ctx->depth == 1) ? ctx->parent_symtab
                       : ctx->locals;
                existing = clami_symtab->variable_find(symtab, start, 0, 0, len);
                created = clami_symtab->variable_alloc(symtab, start, TOP.kind - 13, 1, len);
                if (created == 0)
                    return -200;
                /* a variable that was there already, outside the locals: skip the initializer */
                if (created == existing && symtab != ctx->locals)
                    TOP.modifiers |= 4;
            }
            if (token == 1) {
                ctx->depth--;
            } else if (token == 2) {
                TOP.state = 0x3f;
                TOP.pos = start - (char *)ctx->base;
                TOP.len = len;
                PUSH_STATE(ctx, 8);
            } else if (token == 5) {
                PUSH_STATE(ctx, 0xc);
            }
            break;
        case 3:
            TOP.state = 0x3d;
            TOP.pos = start - (char *)ctx->base;
            TOP.len = len;
            PUSH_STATE(ctx, 8);
            break;
        case 4:
            TOP.state = 0x34;
            TOP.pos = start - (char *)ctx->base;
            TOP.len = len;
            PUSH_STATE(ctx, 0xf);
            break;
        default:
            return -228;
        }
        break;

    case 0x34: /* a procedure's body */
        if (token == 0) {
            symtab = (TOP.modifiers & 2) ? 0
                   : (TOP.modifiers & 1) ? ctx->statics
                   : ctx->parent_symtab;
            sub_var = code_definesub(symtab, ctx->statics, ctx->index, (char *)ctx->base + TOP.pos, TOP.len,
                                     start, start + len);
            if (sub_var == 0)
                return -200;
        }
        ctx->depth--;
        break;

    case 0x3d: /* an array's size */
        if (token != 4)
            return -224;
        if (TOP.flags == 0) {
            symtab = (TOP.modifiers & 2) ? 0
                   : (TOP.modifiers & 1) ? ctx->statics
                   : (ctx->is_root && ctx->depth == 1) ? ctx->parent_symtab
                   : ctx->locals;
            existing = clami_symtab->variable_find(symtab, (char *)ctx->base + TOP.pos, 0, 0, TOP.len);
            created = clami_symtab->variable_alloc(symtab, (char *)ctx->base + TOP.pos, TOP.kind - 13,
                                                   ctx->result < 2 ? 2 : ctx->result, TOP.len);
            if (created == 0)
                return -200;
            if (created == existing && symtab != ctx->locals)
                TOP.modifiers |= 4;
        }
        TOP.state = 0x3e;
        PUSH_STATE(ctx, 0xd);
        break;

    case 0x3e: /* what follows an array's size */
        switch (token) {
        case 1:
            ctx->depth--;
            break;
        case 2:
            TOP.state = 0x33;
            PUSH_STATE(ctx, 0xc);
            break;
        case 3:
            TOP.state = 0x40;
            TOP.data.element = 0;
            PUSH_STATE(ctx, 8);
            break;
        case 4:
            TOP.state = 0x41;
            TOP.data.element = 0;
            PUSH_STATE(ctx, 8);
            break;
        default:
            return -228;
        }
        break;

    /* note: the three initializers look the variable up through the local table, also when it was
       allocated in another one */
    case 0x3f: /* a scalar's initializer */
        if (TOP.flags == 0 && (TOP.modifiers & 4) == 0) {
            var = clami_symtab->variable_find(ctx->locals, (char *)ctx->base + TOP.pos, 0, 0, TOP.len);
            if (var == 0)
                return -218;
            if (clami_symtab->variable_setval(var, 0, ctx->result) != 0)
                return -2;
        }
        if (token == 2) {
            TOP.state = 0x33;
            PUSH_STATE(ctx, 0xc);
        } else if (token == 3 || token == 8) {
            ctx->depth--;
        } else {
            return -228;
        }
        break;

    case 0x40: /* one element of an array's initializer */
        if (TOP.flags == 0 && (TOP.modifiers & 4) == 0) {
            var = clami_symtab->variable_find(ctx->locals, (char *)ctx->base + TOP.pos, 0, 0, TOP.len);
            if (var == 0)
                return -218;
            if (clami_symtab->variable_setval(var, TOP.data.element++, ctx->result) != 0)
                return -2;
        }
        if (token == 2) {
            PUSH_STATE(ctx, 8);
        } else if (token == 6) {
            ctx->depth--;
        } else if (token == 7) {
            TOP.state = 0x33;
            PUSH_STATE(ctx, 0xc);
        } else {
            return -223;
        }
        break;

    case 0x41: /* a string array's initializer */
        if (TOP.flags == 0 && (TOP.modifiers & 4) == 0) {
            text = clami_symtab->variable_find(ctx->locals, (char *)ctx->base + TOP.pos, 0, &count, TOP.len);
            if (text == 0)
                return -218;
            if ((uint)count < strlen((char *)ctx->result) + 1)
                return -235;
            strcpy(text, (char *)ctx->result);
        }
        if (token == 2) {
            TOP.state = 0x33;
            PUSH_STATE(ctx, 0xc);
        } else if (token == 3) {
            ctx->depth--;
        } else {
            return -228;
        }
        break;
    }
    return 0;
}

/* Reads a called procedure's parameter declarations (type and name per parameter) and binds the
   call's arguments to new local variables; fails when the counts differ. */
int __cdecl code_bindparams(clami_context *ctx, int token, char *start, int len)
{
    void *var;

    switch (TOP.state) {
    case 1: /* the start */
        TOP.state = 2;
        PUSH_STATE(ctx, 0xe);
        TOP.data.level = 0;
        break;

    case 2: /* an empty parameter list, or the first parameter */
        if (token == 1) {
            if (TOP.flags == 0 && ctx->frames[ctx->depth].argc != 0)
                return -229;
            TOP.state = 0;
        } else {
            TOP.state = 3;
            PUSH_STATE(ctx, 6);
        }
        break;

    case 3: /* a parameter's type */
        if (token < 13 || token > 26)
            return -226;
        TOP.kind = (short)token;
        TOP.state = 4;
        PUSH_STATE(ctx, 0xc);
        break;

    case 4: /* a parameter's name */
        switch (token) {
        case 5:
        case 6:
            if (TOP.flags == 0) {
                if (ctx->frames[ctx->depth].next_arg >= ctx->frames[ctx->depth].argc)
                    return -229;
                var = clami_symtab->variable_alloc(ctx->locals, start, TOP.kind - 13, 1, len);
                if (var == 0)
                    return -200;
                if (clami_symtab->variable_setval(
                        var, 0, ctx->frames[ctx->depth].args[ctx->frames[ctx->depth].next_arg]) != 0)
                    return -2;
            }
            ctx->frames[ctx->depth].next_arg++;
            if (token == 6) {
                if (TOP.flags == 0 && ctx->frames[ctx->depth].next_arg != ctx->frames[ctx->depth].argc)
                    return -229;
                TOP.state = 0;
            } else {
                TOP.state = 3;
                PUSH_STATE(ctx, 6);
            }
            break;
        default:
            return -222;
        }
        break;
    }
    return 0;
}

/* The nest entry and the evaluation frame of the context's current depth. */
#define NEST(ctx) ((ctx)->states[(ctx)->depth])
#define FRAME(ctx) ((ctx)->frames[(ctx)->depth])

/* The frame's next free operand, and the one on top of the stack. */
#define NEXT_OPERAND(ctx) (FRAME(ctx).operands[FRAME(ctx).num_operands])
#define TOP_OPERAND(ctx) (FRAME(ctx).operands[FRAME(ctx).num_operands - 1])

/* Enters a nested state one level deeper, which skips (evaluates nothing) when the current one
   does; leaves the function when the nesting is too deep. */
#define ENTER_STATE(ctx, first_state)          \
    {                                          \
        int skip = NEST(ctx).flags;            \
        int entered = (first_state);           \
        (ctx)->depth++;                        \
        if ((ctx)->depth >= 50)                \
            return -203;                       \
        NEST(ctx).state = entered;             \
        NEST(ctx).flags = skip != 0;           \
    }

/* A native function gets the frame's 16 arguments, whatever it uses of them, and before them the
   address of the context's member user where its flags ask for that: the natives read the context
   from there on as a clami_native_context. */
typedef int (__cdecl *native_fn)(int, int, int, int, int, int, int, int,
                                 int, int, int, int, int, int, int, int);
typedef int (__cdecl *native_user_fn)(wor_script_env **, int, int, int, int, int, int, int, int,
                                      int, int, int, int, int, int, int, int);

/* Evaluates an expression step by step (states 8, 0x46-0x4e): pushes operands (variables, array
   elements, constants, strings, native and script function calls with their arguments) and
   operators on the frame's stacks and reduces them by precedence; leaves the value in
   ctx->result. Returns 0 until the expression has ended, then the token that ended it, or a
   negative error code. */
int __cdecl code_evaluate(clami_context *ctx)
{
    int value;
    int err;

    switch (NEST(ctx).state) {
    default:
        FRAME(ctx).num_operands = 0;
        FRAME(ctx).num_operators = 0;
        FRAME(ctx).level = 0;
        FRAME(ctx).operands[0].name_pos = -1;
        NEST(ctx).modifiers = 0;
        NEST(ctx).state = 0x46;
        ENTER_STATE(ctx, 0xe);
        NEST(ctx).data.level = 0;
        return 0;

    case 0x46:
        if (ctx->status != 0) {
            /* an empty expression is true */
            ctx->result = 1;
            ctx->depth--;
            return ctx->status;
        }
        NEST(ctx).state = 0x47;
        ENTER_STATE(ctx, 9);
        return 0;

    case 0x47:
        /* the token where an operand is expected */
        switch (ctx->status) {
        default:
            return -205;

        case 1:
        case 0xd:
        case 0xe:
            if (ctx->status == 0xe)
                NEST(ctx).modifiers |= 8;
            else if (ctx->status == 0xd)
                NEST(ctx).modifiers |= 0x10;
            else if (ctx->status == 1)
                FRAME(ctx).level++;
            ENTER_STATE(ctx, 9);
            return 0;

        case 0xb:
        case 0xc:
            /* '-' and '&': the operator is read next, as a unary one.
               note: the flag stays set, so a later '-' or '&' of the same expression is read as
               unary too */
            NEST(ctx).modifiers |= 1;
            value = 0;
            break;

        case 9:
        case 10:
            value = 0;
            break;

        case 4:
            value = ctx->token;
            break;

        case 8:
            value = (int)(ctx->base + ctx->token);
            break;

        case 7:
            /* note: value stays unset when the expression is skipped */
            if (NEST(ctx).flags == 0) {
                err = code_internstring(ctx, (char *)ctx->base + ctx->token, ctx->token_len,
                                        (char **)&value);
                if (err != 0)
                    return err;
            }
            break;

        case 5:
            NEXT_OPERAND(ctx).name_pos = ctx->token;
            NEXT_OPERAND(ctx).name_len = ctx->token_len;
            NEXT_OPERAND(ctx).index = -1;
            err = code_getoperand(ctx, (char *)ctx->base + ctx->token, ctx->token_len, 0, 0, &value);
            if (err != 0)
                return err;
            break;

        case 6:
            NEST(ctx).pos = ctx->token;
            NEST(ctx).len = ctx->token_len;
            NEST(ctx).state = 0x48;
            ENTER_STATE(ctx, 8);
            return 0;

        case 2:
        case 3:
            /* note: ctx was used long before this test */
            if (ctx == 0)
                return -216;
            NEST(ctx).kind = ctx->status;
            NEST(ctx).pos = ctx->token;
            NEST(ctx).len = ctx->token_len;
            NEST(ctx).state = 0x49;
            ENTER_STATE(ctx, 0xe);
            NEST(ctx).data.level = 0;
            return 0;
        }
        break;

    case 0x48:
        /* the end of an array element's index */
        if (ctx->status != 4)
            return -224;
        NEXT_OPERAND(ctx).name_pos = NEST(ctx).pos;
        NEXT_OPERAND(ctx).name_len = NEST(ctx).len;
        NEXT_OPERAND(ctx).index = ctx->result;
        if (NEXT_OPERAND(ctx).index < 0)
            return -235;
        err = code_getoperand(ctx, (char *)ctx->base + NEST(ctx).pos, NEST(ctx).len, ctx->result, 1,
                              &value);
        if (err != 0)
            return err;
        break;

    case 0x49:
        /* a call's first argument, or its end */
        FRAME(ctx).argc = 0;
        NEST(ctx).pos = ctx->token;
        NEST(ctx).len = ctx->token_len;
        if (ctx->status != 0)
            goto call_function;
        NEST(ctx).state = 0x4a;
        ENTER_STATE(ctx, 8);
        return 0;

    case 0x4a:
        /* the end of an argument */
        if (ctx->status != 2 && ctx->status != 1)
            return -222;
        if (FRAME(ctx).argc >= 16)
            return -229;
        FRAME(ctx).args[FRAME(ctx).argc] = ctx->result;
        FRAME(ctx).argc++;
        if (ctx->status == 2) {
            ENTER_STATE(ctx, 8);
            return 0;
        }
        if (ctx->status != 1)
            return -222;
        /* fall through */

    case 0x4e:
    call_function:
        ctx->call_again = 0;
        err = code_callfunction(ctx, NEST(ctx).pos, NEST(ctx).len, &value);
        if (err != 0)
            return err;
        /* a native that has set call_again is called once more, in state 0x4e */
        NEST(ctx).state = ctx->call_again != 0 ? 0x4e : 0x4b;
        return 0;

    case 0x4b:
        value = ctx->result;
        break;

    case 0x4c:
        /* after an operand: the end of the expression, or an operator */
        if (ctx->status != 0) {
            err = code_reduce(ctx, 0x1d);
            if (err != 0)
                return err;
            ctx->result = NEST(ctx).flags != 0 ? 0 : TOP_OPERAND(ctx).value;
            ctx->depth--;
            return ctx->status;
        }
        NEST(ctx).state = 0x4d;
        ENTER_STATE(ctx, (NEST(ctx).modifiers & 1) != 0 ? 11 : 10);
        return 0;

    case 0x4d:
        /* the operator: 0x1a closes a parenthesis, 0x1b increments, 0x1c decrements */
        if (ctx->status == 0x1c || ctx->status == 0x1b) {
            if (NEST(ctx).flags == 0) {
                void **var;
                int type;
                int count;

                if (TOP_OPERAND(ctx).name_pos < 0)
                    return -230;
                var = clami_symtab->variable_find(ctx->locals,
                                                  (char *)ctx->base + TOP_OPERAND(ctx).name_pos,
                                                  &type, &count, TOP_OPERAND(ctx).name_len);
                if (var != 0) {
                    int has_index = TOP_OPERAND(ctx).index >= 0;
                    int is_array = count > 1;
                    int index = TOP_OPERAND(ctx).index < 0 ? 0 : TOP_OPERAND(ctx).index;
                    int step = ctx->status == 0x1c ? -1 : 1;

                    if (is_array && !has_index)
                        return -237;
                    if (!is_array && has_index) {
                        /* a pointer: the element it points to */
                        switch (type) {
                        case 10:
                            ((char *)*var)[index] += step;
                            break;
                        case 11:
                            ((short *)*var)[index] += step;
                            break;
                        case 12:
                            ((int *)*var)[index] += step;
                            break;
                        case 13:
                            ((int *)*var)[index] += step;
                            break;
                        default:
                            return -237;
                        }
                    } else {
                        value = clami_symtab->variable_getval(var, index);
                        clami_symtab->variable_setval(var, index, value + step);
                    }
                }
            }
        } else if (ctx->status == 0x1a) {
            if (FRAME(ctx).level-- == 0)
                return -209;
        }

        if (ctx->status != 0x1c && ctx->status != 0x1b) {
            err = code_reduce(ctx, ctx->status);
            if (err != 0)
                return err;
        }

        if (ctx->status == 0x1a || ctx->status == 0x1c || ctx->status == 0x1b) {
            /* an operator or the end follows, no operand */
            int level = FRAME(ctx).level;

            NEST(ctx).state = 0x4c;
            ENTER_STATE(ctx, 0xe);
            NEST(ctx).data.level = (short)level;
            return 0;
        }

        FRAME(ctx).operators[FRAME(ctx).num_operators] = ctx->status;
        FRAME(ctx).num_operators++;
        if (FRAME(ctx).num_operators >= 15)
            return -208;
        NEST(ctx).state = 0x47;
        ENTER_STATE(ctx, 9);
        return 0;
    }

    /* push the operand and look for what follows it */
    NEXT_OPERAND(ctx).level = FRAME(ctx).level;
    NEXT_OPERAND(ctx).value = value;
    FRAME(ctx).num_operands++;
    if (FRAME(ctx).num_operands >= 15)
        return -206;
    NEXT_OPERAND(ctx).name_pos = -1;
    {
        int level = FRAME(ctx).level;

        NEST(ctx).state = 0x4c;
        ENTER_STATE(ctx, 0xe);
        NEST(ctx).data.level = (short)level;
    }
    return 0;
}

/* Gives in *result the unescaped copy of a string literal, kept in a global '$STRING_<hash>'
   variable: reuses an existing one with the same text or allocates a new one. Returns 0, or -200
   when that fails. */
int __cdecl code_internstring(clami_context *ctx, char *text, int len, char **result)
{
    clami_string *string;
    char name[40];
    int hash;
    int count;
    int i;
    int src;
    int dst;
    int ch;

    if (len >= 8) {
        hash = (len << 12) + *(int *)text + *(int *)(text + len - 4);
    } else {
        hash = len << 12;
        for (i = 0; i < len; i++)
            hash += (unsigned char)text[i];
    }

    for (i = 0;; i++) {
        sprintf(name, "$STRING_%08X", hash + i);
        string = clami_symtab->variable_find_str(0, name, 0, &count);
        if (string == 0)
            break;
        if (hash == string->hash && len == string->len) {
            for (src = 0, dst = 0; src < len; src++, dst++) {
                ch = text[src];
                if (ch == '\\' && src < len - 1) {
                    switch (text[src + 1]) {
                    case 't':
                        src++;
                        ch = '\t';
                        break;
                    case 'r':
                        src++;
                        ch = '\r';
                        break;
                    case 'n':
                        src++;
                        ch = '\n';
                        break;
                    case '\\':
                        src++;
                        break;
                    case '0':
                    case '1':
                    case '2':
                        if (src < len - 3) {
                            ch = ((text[src + 1] - '0') << 6) | ((text[src + 2] - '0') * 8) |
                                 (text[src + 3] - '0');
                            src += 3;
                        }
                        break;
                    }
                }
                if (string->text[dst] != ch)
                    break;
            }
            if (src >= len) {
                *result = string->text;
                return 0;
            }
            /* note: a different hash or length tries the next name, but another text of the same
               hash and length does not: variable_alloc_str gives the same variable back, and the
               new text overwrites the old one */
            break;
        }
    }

    string = clami_symtab->variable_alloc_str(0, name, 0xf, len + 9);
    if (string == 0)
        return -200;
    string->hash = hash;
    string->len = len;
    for (src = 0, dst = 0; src < len; src++, dst++) {
        ch = text[src];
        if (ch == '\\' && src < len - 1) {
            switch (text[src + 1]) {
            case 't':
                src++;
                ch = '\t';
                break;
            case 'r':
                src++;
                ch = '\r';
                break;
            case 'n':
                src++;
                ch = '\n';
                break;
            case '\\':
                src++;
                break;
            case '0':
            case '1':
            case '2':
                if (src < len - 3) {
                    ch = ((text[src + 1] - '0') << 6) | ((text[src + 2] - '0') * 8) |
                         (text[src + 3] - '0');
                    src += 3;
                }
                break;
            }
        }
        string->text[dst] = (char)ch;
    }
    string->text[dst] = '\0';
    *result = string->text;
    return 0;
}

/* Calls a native function (kind 3: clami_natives[func] with the frame's 16 arguments, after
   checking the argument count) or a script function named by base + func through code_call; prints
   'Error calling function '%s'' when that fails. A native's result goes into *result and
   ctx->result; a script function only starts here, and its result comes into ctx->result when it
   has ended. */
int __cdecl code_callfunction(clami_context *ctx, int func, int len, int *result)
{
    if (NEST(ctx).kind != 3) {
        if (NEST(ctx).flags == 0 &&
            code_call(ctx->statics, ctx->index, (char *)ctx->base + func, len) == 0) {
            char name[80];

            strncpy(name, (char *)ctx->base + func, len > 79 ? 79 : len);
            name[len > 79 ? 79 : len] = '\0';
            native_printf("Error calling function '%s'", name);
            return -217;
        }
    } else {
        /* a negative count is the least number of arguments */
        if (FRAME(ctx).argc < -clami_natives[func].nargs ||
            (clami_natives[func].nargs >= 0 && clami_natives[func].nargs != FRAME(ctx).argc))
            return -229;

        if (NEST(ctx).flags == 0) {
            if (clami_natives[func].flags & 1)
                *result = ((native_user_fn)clami_natives[func].func)(
                    &ctx->user,
                    FRAME(ctx).args[0], FRAME(ctx).args[1], FRAME(ctx).args[2],
                    FRAME(ctx).args[3], FRAME(ctx).args[4], FRAME(ctx).args[5],
                    FRAME(ctx).args[6], FRAME(ctx).args[7], FRAME(ctx).args[8],
                    FRAME(ctx).args[9], FRAME(ctx).args[10], FRAME(ctx).args[11],
                    FRAME(ctx).args[12], FRAME(ctx).args[13], FRAME(ctx).args[14],
                    FRAME(ctx).args[15]);
            else
                *result = ((native_fn)clami_natives[func].func)(
                    FRAME(ctx).args[0], FRAME(ctx).args[1], FRAME(ctx).args[2],
                    FRAME(ctx).args[3], FRAME(ctx).args[4], FRAME(ctx).args[5],
                    FRAME(ctx).args[6], FRAME(ctx).args[7], FRAME(ctx).args[8],
                    FRAME(ctx).args[9], FRAME(ctx).args[10], FRAME(ctx).args[11],
                    FRAME(ctx).args[12], FRAME(ctx).args[13], FRAME(ctx).args[14],
                    FRAME(ctx).args[15]);
        }
        if (clami_natives[func].flags & 4)
            *result = (short)*result;
        if (clami_natives[func].flags & 8)
            *result = (signed char)*result;
        ctx->result = *result;
    }
    return 0;
}

/* Reads the value of a variable of the local symbol table or one of its parents (an array's
   address, an element of an array or through a pointer variable, or a scalar) and applies the prefix
   ++ or -- that the nesting entry's modifiers hold. A skipped expression leaves *value as it was.
   note: nothing clears the two modifiers before the expression ends, so in ++a + b each later
   variable of the same nesting entry is changed too. */
int __cdecl code_getoperand(clami_context *ctx, char *name, int len, int index, int subscript, int *value)
{
    char operand[80];
    int incr;
    int *var;
    int type;
    int count;
    int is_array;

    incr = 0;
    if (ctx->states[ctx->depth].modifiers & 8)
        incr = 1;
    if (ctx->states[ctx->depth].modifiers & 0x10)
        incr = -1;

    if (ctx->states[ctx->depth].flags == 0) {
        var = clami_symtab->variable_find(ctx->locals, name, &type, &count, len);
        if (var != NULL) {
            is_array = count > 1;
            if (is_array && !subscript) {
                /* the array itself: its address, which ++ and -- cannot change */
                if (ctx->states[ctx->depth].modifiers & 0x18)
                    return -237;
                *value = (int)var;
            } else if (!is_array && subscript) {
                /* an element through a pointer variable */
                switch (type) {
                case 10:
                    *value = ((char *)*var)[index] + incr;
                    if (incr != 0)
                        ((char *)*var)[index] = (char)*value;
                    break;
                case 11:
                    *value = ((short *)*var)[index] + incr;
                    if (incr != 0)
                        ((short *)*var)[index] = (short)*value;
                    break;
                case 12:
                    *value = ((int *)*var)[index] + incr;
                    if (incr != 0)
                        ((int *)*var)[index] = *value;
                    break;
                case 13:
                    *value = ((int *)*var)[index] + incr;
                    if (incr != 0)
                        ((int *)*var)[index] = *value;
                    break;
                default:
                    return -237;
                }
            } else {
                *value = clami_symtab->variable_getval(var, index) + incr;
                if (incr != 0)
                    clami_symtab->variable_setval(var, index, *value);
            }
        } else {
            strncpy(operand, name, len > 79 ? 79 : len);
            operand[len > 79 ? 79 : len] = '\0';
            native_printf("Unknown operand '%s'", operand);
            return -218;
        }
    }
    return 0;
}

/* Before operator op is pushed, applies the stacked operators of the same parenthesis level that
   bind more strongly than op, or as strongly unless they are right-associative. The end of the
   expression (29) applies them whatever their strength, a ')' (26) only the top one.
   note: that one's result has the level outside the parentheses already, so a second operator still
   stacked inside them, the + of (a + b * c), is never applied. */
int __cdecl code_reduce(clami_context *ctx, int op)
{
    int err;
    int first;

    first = 1;
    while (ctx->frames[ctx->depth].num_operands > 1 &&
           ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 1].level ==
               ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 2].level &&
           ((op == 26 && first) || op == 29 ||
            clami_operator_precedence[op] <
                clami_operator_precedence[ctx->frames[ctx->depth].operators[ctx->frames[ctx->depth].num_operators - 1]] ||
            (clami_operator_precedence[op] ==
                 clami_operator_precedence[ctx->frames[ctx->depth].operators[ctx->frames[ctx->depth].num_operators - 1]] &&
             !clami_operator_right_assoc[ctx->frames[ctx->depth].operators[ctx->frames[ctx->depth].num_operators - 1]]))) {
        if (ctx->states[ctx->depth].flags == 0) {
            err = code_applyoperator(ctx,
                                     ctx->frames[ctx->depth].num_operands - 2,
                                     ctx->frames[ctx->depth].num_operands - 1,
                                     ctx->frames[ctx->depth].num_operators - 1,
                                     &ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 2].value);
            if (err != 0)
                return err;
        }
        ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 2].level = ctx->frames[ctx->depth].level;
        ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 2].name_pos = -1;
        ctx->frames[ctx->depth].num_operators--;
        ctx->frames[ctx->depth].num_operands--;
        first = 0;
    }
    ctx->frames[ctx->depth].operands[ctx->frames[ctx->depth].num_operands - 1].level = ctx->frames[ctx->depth].level;
    return 0;
}

/* Applies the operator at operators[op_index] to the operands left and right and stores the value
   in *result; an assignment (25, or 30 and up for the compound ones) also stores it in the left
   operand's variable. */
int __cdecl code_applyoperator(clami_context *ctx, int left, int right, int op_index, int *result)
{
    int *var;
    int has_index;
    int is_array;
    int index;
    int lval;
    int rval;
    int value;
    int type;
    int count;
    int op;

    lval = ctx->frames[ctx->depth].operands[left].value;
    rval = ctx->frames[ctx->depth].operands[right].value;
    op = ctx->frames[ctx->depth].operators[op_index];

    if (op >= 30 || op == 25) {
        /* assignment */
        if (ctx->frames[ctx->depth].operands[left].name_pos < 0)
            return -230;
        var = clami_symtab->variable_find(ctx->locals,
                                          (char *)ctx->base + ctx->frames[ctx->depth].operands[left].name_pos,
                                          &type, &count,
                                          ctx->frames[ctx->depth].operands[left].name_len);
        if (var == NULL)
            return -218;
        has_index = ctx->frames[ctx->depth].operands[left].index >= 0;
        is_array = count > 1;
        index = ctx->frames[ctx->depth].operands[left].index < 0
                    ? 0 : ctx->frames[ctx->depth].operands[left].index;
        if (op >= 30)
            op -= 30;
        /* note: the old value comes from variable_getval also where the store below goes through a
           pointer variable */
        lval = clami_symtab->variable_getval(var, index);
        if ((op == 6 || op == 7) && rval == 0)
            return -232;
        /* note: value stays unset for an operator that has no compound assignment. code_getoperator gives none from
           the text of a script, but from compiled code it takes whatever number stands there */
        switch (op) {
        case 25:
            value = rval;
            break;
        case 5:
            value = lval * rval;
            break;
        case 6:
            value = lval / rval;
            break;
        case 7:
            value = lval % rval;
            break;
        case 8:
            value = lval + rval;
            break;
        case 9:
            value = lval - rval;
            break;
        case 10:
            value = lval << rval;
            break;
        case 11:
            value = lval >> rval;
            break;
        case 18:
            value = lval & rval;
            break;
        case 19:
            value = lval ^ rval;
            break;
        case 20:
            value = lval | rval;
            break;
        }
        if (is_array && !has_index)
            return -237;
        if (!is_array && has_index) {
            /* an element through a pointer variable */
            switch (type) {
            case 10:
                ((char *)*var)[index] = (char)value;
                break;
            case 11:
                ((short *)*var)[index] = (short)value;
                break;
            case 12:
                ((int *)*var)[index] = value;
                break;
            case 13:
                ((int *)*var)[index] = value;
                break;
            }
        } else if (clami_symtab->variable_setval(var, index, value) != 0) {
            return -2;
        }
    } else if (op == 4) {
        /* address of a variable or of an element */
        if (ctx->frames[ctx->depth].operands[right].name_pos < 0)
            return -233;
        var = clami_symtab->variable_find(ctx->locals,
                                          (char *)ctx->base + ctx->frames[ctx->depth].operands[right].name_pos,
                                          &type, &count,
                                          ctx->frames[ctx->depth].operands[right].name_len);
        if (var == NULL)
            return -218;
        has_index = ctx->frames[ctx->depth].operands[right].index >= 0;
        is_array = count > 1;
        index = ctx->frames[ctx->depth].operands[right].index < 0
                    ? 0 : ctx->frames[ctx->depth].operands[right].index;
        if (is_array) {
            if (index >= count)
                return -235;
            *result = (int)var + index * clami_type_size[type];
        } else if (has_index) {
            switch (type) {
            case 10:
                *result = *var + index;
                break;
            case 11:
                *result = *var + index * 2;
                break;
            case 12:
                *result = *var + index * 4;
                break;
            case 13:
                *result = *var + index * 4;
                break;
            default:
                return -237;
            }
        } else {
            *result = (int)var;
        }
        return 0;
    } else if (op == 23) {
        /* the ':' of a conditional expression, after its '?' (24) */
        if (op_index < 1 || left < 1 || ctx->frames[ctx->depth].operators[op_index - 1] != 24)
            return -236;
        *result = ctx->frames[ctx->depth].operands[left - 1].value ? lval : rval;
        return 0;
    }

    /* note: a compound assignment is computed again here, from the old value; for a plain one (25)
       the value above stays */
    switch (op) {
    case 1:
        value = !rval;
        break;
    case 2:
        value = ~rval;
        break;
    case 3:
        value = -rval;
        break;
    case 5:
        value = lval * rval;
        break;
    case 6:
        value = lval / rval;
        break;
    case 7:
        value = lval % rval;
        break;
    case 8:
        value = lval + rval;
        break;
    case 9:
        value = lval - rval;
        break;
    case 10:
        value = lval << rval;
        break;
    case 11:
        value = lval >> rval;
        break;
    case 12:
        value = lval < rval;
        break;
    case 13:
        value = lval <= rval;
        break;
    case 14:
        value = lval > rval;
        break;
    case 15:
        value = lval >= rval;
        break;
    case 16:
        value = lval == rval;
        break;
    case 17:
        value = lval != rval;
        break;
    case 18:
        value = lval & rval;
        break;
    case 19:
        value = lval ^ rval;
        break;
    case 20:
        value = lval | rval;
        break;
    case 21:
        value = lval && rval;
        break;
    case 22:
        value = lval || rval;
        break;
    case 24:
        value = rval;
        break;
    }
    *result = value;
    return 0;
}

/* Prints the message for a negative compile or interpreter error code and returns the code. */
int __cdecl code_reporterror(int err)
{
    switch (err) {
    case -200:
        native_printf("Out of Memory. Space Alloc Failed.");
        break;
    case -201:
        native_printf("Syntax error.");
        break;
    case -202:
        native_printf("Unexpected end of file.");
        break;
    case -203:
        native_printf("Nesting stack overflow.");
        break;
    case -205:
        native_printf("Illegal operand found evaluating expression.");
        break;
    case -206:
        native_printf("Operand stack overflow evaluating expression.");
        break;
    case -207:
        native_printf("Illegal operator found evaluating expression.");
        break;
    case -208:
        native_printf("Operator stack overflow evaluating expression.");
        break;
    case -209:
        native_printf("Unexpected ')' found. Mismatched parentheses.");
        break;
    case -210:
        native_printf("Unexpected '}' found. Mismatched braces.");
        break;
    case -211:
        native_printf("Unexpected 'else' found.");
        break;
    case -215:
        native_printf("Missing '\"' quote.");
        break;
    case -216:
        native_printf("Expression is not static.");
        break;
    case -217:
        native_printf("Function Unknown.");
        break;
    case -218:
        native_printf("Variable Unknown.");
        break;
    case -220:
        native_printf("Missing 'while' keyword.");
        break;
    case -221:
        native_printf("Syntax Error. '(' expected.");
        break;
    case -222:
        native_printf("Syntax Error. ')' expected.");
        break;
    case -223:
        native_printf("Syntax Error. '}' expected.");
        break;
    case -224:
        native_printf("Syntax Error. ']' expected.");
        break;
    case -226:
        native_printf("Syntax Error. Variable type expected.");
        break;
    case -227:
        native_printf("Syntax Error. Symbol Name expected.");
        break;
    case -228:
        native_printf("Syntax Error. ';' expected.");
        break;
    case -229:
        native_printf("Received wrong number of parameters.");
        break;
    case -230:
        native_printf("Cannot assign a value to an expression.");
        break;
    case -232:
        native_printf("Attempted divide-by-zero.");
        break;
    case -233:
        native_printf("Can only return address of variable.");
        break;
    case -235:
        native_printf("Array Index out of bounds.");
        break;
    case -236:
        native_printf("Malformed conditional expression.");
        break;
    case -237:
        native_printf("Pointer variable expected.");
        break;
    case -238:
        native_printf("Not enough Space to compile script.");
        break;
    }
    return err;
}

/* In compile mode, appends an empty '$j' jump record (9 bytes) and remembers its output position in
   the current nesting entry. */
int __cdecl code_emitjump(clami_context *ctx)
{
    if (clami_compiling) {
        ctx->states[ctx->depth].data.jump_pos = (short)*clami_output_len;
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('j');
        CLAMI_PUT_BYTE('\0');
        CLAMI_PUT_JUMP(0);
    }
    return 0;
}

/* In compile mode, fills in the '$j' record of the current nesting entry: the token that ended the
   code behind it (ctx->status) and the distance from the record to the current output position. */
int __cdecl code_patchjump(clami_context *ctx)
{
    int end_pos;

    if (clami_compiling) {
        end_pos = *clami_output_len;
        *clami_output_len = ctx->states[ctx->depth].data.jump_pos;
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('j');
        CLAMI_PUT_BYTE((char)ctx->status);
        CLAMI_PUT_JUMP(end_pos - ctx->states[ctx->depth].data.jump_pos);
        *clami_output_len = end_pos;
    }
    return 0;
}

/* Skips the rest of a procedure, from its parameter list to the '}' that ends its body, and gives
   the start offset and the length of both together; returns 1, with neither set, where a compiled
   '$p' record stands for them. Appends a '$p' record in compile mode. */
int __cdecl code_getbody(clami_context *ctx, int *start, int *len)
{
    int braces;
    uchar ch;

    if (ctx->pc >= ctx->end)
        return -202;
    if (*ctx->pc == '$') {
        ctx->pc += 3;
        return 1;
    }

    *start = ctx->pc - ctx->base;
    do {
        if (code_skipspace(ctx) != 0)
            return -202;
        ch = *ctx->pc++;
    } while (ch != '{');

    braces = 1;
    while (braces != 0) {
        if (code_skipspace(ctx) != 0)
            return -202;
        if (*ctx->pc == '{')
            braces++;
        else if (*ctx->pc == '}')
            braces--;
        ctx->pc++;
    }
    *len = ctx->pc - ctx->base - *start;

    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('p');
        CLAMI_PUT_BYTE('\n');
    }
    return 0;
}

/* Skips white space and comments; returns 0, or -1 at the end of the code, -2 for an unclosed block
   comment, -3 for a line comment that runs to the end. */
int __cdecl code_skipspace(clami_context *ctx)
{
    for (;;) {
        while (ctx->pc < ctx->end && *ctx->pc <= ' ')
            ctx->pc++;
        if (ctx->pc >= ctx->end)
            return -1;

        if (ctx->pc[0] == '/' && ctx->pc[1] == '*') {
            ctx->pc += 2;
            while (ctx->pc < ctx->end && (ctx->pc[0] != '*' || ctx->pc[1] != '/'))
                ctx->pc++;
            if (ctx->pc >= ctx->end)
                return -2;
            ctx->pc += 2;
        } else if (ctx->pc[0] == '/' && ctx->pc[1] == '/') {
            ctx->pc += 2;
            while (ctx->pc < ctx->end && *ctx->pc != '\n' && *ctx->pc != '\r' && *ctx->pc != '\0')
                ctx->pc++;
            if (ctx->pc >= ctx->end)
                return -3;
            ctx->pc++;
        } else {
            return 0;
        }
    }
}

/* Reads the token that starts a statement: an index into clami_keywords, 28 '{', 29 '}', 33 ')',
   31 for anything else, or 34 for a compiled jump. Takes the '(' behind for, if and while and the
   ';' behind break and continue too. With peek, pc stays before the token, behind the white space.
   Appends a '$s' record in compile mode, but not with peek. */
int __cdecl code_getkeyword(clami_context *ctx, int peek)
{
    int keyword;
    int index;
    uchar ch;
    uchar *saved_pc;

    if (ctx->pc >= ctx->end)
        return -202;

    if (*ctx->pc == '$') {
        if (code_followjump(ctx, peek) != 0)
            return 34;
        keyword = ctx->pc[2];
        if (!peek)
            ctx->pc += 4;
        return keyword;
    }

    if (code_skipspace(ctx) != 0)
        return -202;

    saved_pc = ctx->pc;
    if (*ctx->pc == '{') {
        ctx->pc++;
        keyword = 28;
    } else if (*ctx->pc == '}') {
        ctx->pc++;
        keyword = 29;
    } else if (*ctx->pc == ')') {
        ctx->pc++;
        keyword = 33;
    } else {
        for (index = 0; index < 28; index++) {
            if (strncmp((char *)ctx->pc, clami_keywords[index].name, clami_keywords[index].length) == 0 &&
                !CLAMI_IS_SYMBOL_CHAR(ctx->pc[clami_keywords[index].length])) {
                ctx->pc += clami_keywords[index].length;
                switch (index) {
                case 0:
                case 1:
                case 2:
                    /* for, if, while */
                    if (code_skipspace(ctx) != 0)
                        return -202;
                    ch = *ctx->pc++;
                    if (ch != '(')
                        return -221;
                    break;
                case 3:
                case 4:
                    /* break, continue */
                    if (code_skipspace(ctx) != 0)
                        return -202;
                    ch = *ctx->pc++;
                    if (ch != ';')
                        return -228;
                    break;
                }
                keyword = index;
                goto found;
            }
        }
        keyword = 31;
    }

found:
    if (clami_compiling && !peek) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('s');
        CLAMI_PUT_BYTE((char)keyword);
        CLAMI_PUT_BYTE('\n');
    }
    if (peek)
        ctx->pc = saved_pc;
    return keyword;
}

/* At a compiled '$j' record: where the current nesting entry is being skipped, returns the record's
   token and moves pc by the stored distance; otherwise steps over the record and returns 0. With
   peek, pc stays in both cases. Returns 0 at anything else. */
int __cdecl code_followjump(clami_context *ctx, int peek)
{
    int token;

    if (ctx->pc + 1 < ctx->end && ctx->pc[0] == '$' && ctx->pc[1] == 'j') {
        if (ctx->states[ctx->depth].flags != 0) {
            token = ctx->pc[2];
            if (!peek)
                ctx->pc += *(int *)(ctx->pc + 3);
            return token;
        }
        if (!peek)
            ctx->pc += 9;
    }
    return 0;
}

/* Reads an identifier into *start (offset from base) and *len and returns the delimiter after it:
   1 ';', 2 '=', 3 '[', 4 '(', 5 ',', 6 ')', 7 ']', 8 any other, which stays unread. Appends a '$y'
   record with the name in compile mode. */
int __cdecl code_getsymbol(clami_context *ctx, int *start, int *len)
{
    int delim;
    uchar ch;

    if (ctx->pc >= ctx->end)
        return -202;

    if (*ctx->pc == '$') {
        delim = ctx->pc[2];
        *len = ctx->pc[3];
        *start = ctx->pc + 4 - ctx->base;
        ctx->pc += *len + 4;
        return delim;
    }

    if (code_skipspace(ctx) != 0)
        return -202;

    *start = ctx->pc - ctx->base;
    while (ctx->pc < ctx->end && CLAMI_IS_SYMBOL_CHAR(*ctx->pc))
        ctx->pc++;
    *len = ctx->pc - ctx->base - *start;
    if (*len == 0)
        return -227;

    if (code_skipspace(ctx) == 0) {
        ch = *ctx->pc++;
        switch (ch) {
        case ';':
            delim = 1;
            break;
        case '=':
            delim = 2;
            break;
        case '[':
            delim = 3;
            break;
        case '(':
            delim = 4;
            break;
        case ',':
            delim = 5;
            break;
        case ')':
            delim = 6;
            break;
        case ']':
            delim = 7;
            break;
        default:
            ctx->pc--;
            delim = 8;
            break;
        }
    } else {
        delim = 8;
    }

    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('y');
        CLAMI_PUT_BYTE((char)delim);
        CLAMI_PUT_BYTE((char)*len);
        if (*clami_output_len + *len > clami_output_max)
            return -238;
        memory_copy(clami_output + *clami_output_len, ctx->base + *start, *len);
        *clami_output_len += *len;
    }
    return delim;
}

/* Reads what follows an array declaration: 1 ';', 2 ',', 3 '= {' (initializer list), 4 '= "'
   (string, its quote still unread), else 5 with pc restored; -202 at the end of the code. Appends
   a '$d' record in compile mode. */
int __cdecl code_getarrayinit(clami_context *ctx)
{
    uchar *saved_pc;
    int kind;
    int ch;

    saved_pc = ctx->pc;
    kind = 5;
    if (ctx->pc >= ctx->end) {
        return -202;
    }
    if (*ctx->pc == '$') {
        kind = ctx->pc[2];
        ctx->pc += 3;
        return kind;
    }
    if (code_skipspace(ctx) != 0) {
        return -202;
    }
    ch = *ctx->pc;
    ctx->pc++;
    switch (ch) {
    case ';':
        kind = 1;
        break;
    case ',':
        kind = 2;
        break;
    case '=':
        if (code_skipspace(ctx) != 0) {
            return -202;
        }
        if (*ctx->pc == '{') {
            ctx->pc++;
            kind = 3;
            break;
        }
        if (*ctx->pc == '"') {
            kind = 4;
            break;
        }
        ctx->pc++;
        /* fall through */
    default:
        ctx->pc = saved_pc;
        break;
    }
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('d');
        CLAMI_PUT_BYTE((char)kind);
    }
    return kind;
}

/* Reads the next operand token of an expression and returns its kind: 1 '(', 2 a script function's
   name with the '(' after it, 3 the same of a native function (index in *token), 4 number, character
   or constant (value in *token), 5 a variable's name, 6 an array's name with the '[' after it, 7
   string, 8 compiled string, or a prefix operator (9 '!', 10 '~', 11 '-', 12 '&', 13 '--', 14 '++');
   a negative error otherwise. For 2, 5, 6, 7 and 8 *token is where the text starts, from base, and
   *len its length. In compile mode it appends a '$i', '$k', '$f' or '$q' record, and leaves the '$y'
   record code_getsymbol appends for 2, 5 and 6. */
int __cdecl code_getprimary(clami_context *ctx, int *token, int *len)
{
    int compiled;
    int kind;
    long number;
    uchar *digits;
    int native;
    int constant;
    int length_pos;
    int end_pos;
    int escapes;
    int src;
    int ch;

    compiled = 0;
    if (ctx->pc >= ctx->end) {
        return -202;
    }
    if (*ctx->pc == '$') {
        compiled = 1;
        switch (ctx->pc[1]) {
        case 'k':
            *token = *(int *)(ctx->pc + 2);
            ctx->pc += 8;
            return 4;
        case 'f':
            *token = *(ushort *)(ctx->pc + 2);
            ctx->pc += 4;
            return 3;
        case 'i':
            kind = ctx->pc[2];
            ctx->pc += 3;
            return kind;
        case 'q':
            *len = *(ushort *)(ctx->pc + 2);
            *token = ctx->pc - ctx->base + 4;
            ctx->pc += *len + 5;
            return 8;
        default:
            break;
        }
    } else {
        if (code_skipspace(ctx) != 0) {
            return -202;
        }

        if (*ctx->pc == '-' && ctx->pc[1] == '-') {
            ctx->pc += 2;
            kind = 13;
            goto emit_prefix;
        }
        if (*ctx->pc == '+' && ctx->pc[1] == '+') {
            ctx->pc += 2;
            kind = 14;
            goto emit_prefix;
        }
        if (*ctx->pc == '(') {
            ctx->pc++;
            kind = 1;
            goto emit_prefix;
        }
        /* note: pc stays on these four; code_getoperator reads them again */
        if (*ctx->pc == '~') {
            kind = 10;
            goto emit_prefix;
        }
        if (*ctx->pc == '!') {
            kind = 9;
            goto emit_prefix;
        }
        if (*ctx->pc == '-') {
            kind = 11;
            goto emit_prefix;
        }
        if (*ctx->pc == '&') {
            kind = 12;
            goto emit_prefix;
        }

        if (*ctx->pc >= '0' && *ctx->pc <= '9') {
            if (*ctx->pc == '0' && ctx->pc[1] == 'x') {
                ctx->pc += 2;
                for (digits = ctx->pc;
                     ctx->pc < ctx->end
                     && ((*ctx->pc >= '0' && *ctx->pc <= '9')
                         || (*ctx->pc >= 'a' && *ctx->pc <= 'f')
                         || (*ctx->pc >= 'A' && *ctx->pc <= 'F'));
                     ctx->pc++) {
                }
                if (ctx->pc == digits) {
                    return -205;
                }
                sscanf((char *)digits, "%lx", &number);
            } else if (*ctx->pc == '0' && ctx->pc[1] >= '0' && ctx->pc[1] <= '9') {
                for (digits = ctx->pc;
                     ctx->pc < ctx->end && *ctx->pc >= '0' && *ctx->pc <= '7';
                     ctx->pc++) {
                }
                if (ctx->pc == digits) {
                    return -205;
                }
                sscanf((char *)digits, "%lo", &number);
            } else {
                for (digits = ctx->pc;
                     ctx->pc < ctx->end && *ctx->pc >= '0' && *ctx->pc <= '9';
                     ctx->pc++) {
                }
                if (ctx->pc == digits) {
                    return -205;
                }
                sscanf((char *)digits, "%ld", &number);
            }
            *token = number;
            goto emit_constant;
        }

        if (*ctx->pc == '\'') {
            if (ctx->pc[2] == '\'') {
                *token = ctx->pc[1];
                ctx->pc += 3;
                goto emit_constant;
            }
            if (ctx->pc[1] == '\\' && ctx->pc[3] == '\'') {
                switch (ctx->pc[2]) {
                case 't':
                    *token = '\t';
                    break;
                case 'r':
                    *token = '\r';
                    break;
                case 'n':
                    *token = '\n';
                    break;
                case '\\':
                    *token = '\\';
                    break;
                default:
                    return -201;
                }
                ctx->pc += 4;
                goto emit_constant;
            }
            /* '\ooo' */
            if (ctx->pc[1] == '\\' && ctx->pc[5] == '\''
                && ctx->pc[2] >= '0' && ctx->pc[2] <= '2') {
                *token = ((ctx->pc[2] - '0') << 6) | ((ctx->pc[3] - '0') * 8)
                         | (ctx->pc[4] - '0');
                ctx->pc += 6;
                goto emit_constant;
            }
        } else if (*ctx->pc == '"') {
            ctx->pc++;
            *token = ctx->pc - ctx->base;
            while (ctx->pc < ctx->end && *ctx->pc != '\0' && *ctx->pc != '"') {
                ctx->pc++;
            }
            if (*ctx->pc != '"') {
                return -215;
            }
            *len = ctx->pc - (ctx->base + *token);
            ctx->pc++;
            goto emit_string;
        }
    }

    /* a name: a function's (native or script), a variable's, an array's or a constant's */
    if (clami_compiling) {
        clami_symbol_mark = *clami_output_len;
    }
    kind = code_getsymbol(ctx, token, len);
    if (kind < 0) {
        return kind;
    }
    if (kind == 4) {
        if (!compiled) {
            for (native = 0; native < clami_num_natives; native++) {
                if (strncmp(clami_natives[native].name, (char *)ctx->base + *token, *len) == 0
                    && *len == (int)strlen(clami_natives[native].name)) {
                    *token = native;
                    if (clami_compiling) {
                        *clami_output_len = clami_symbol_mark;
                    }
                    goto emit_native;
                }
            }
        }
        return 2;
    }
    if (kind == 3) {
        return 6;
    }
    ctx->pc = ctx->base + *token + *len;
    if (!compiled) {
        for (constant = 0; constant < clami_num_constants; constant++) {
            if (*len == (int)strlen(clami_constants[constant].name)
                && strncmp((char *)ctx->base + *token, clami_constants[constant].name, *len) == 0) {
                *token = clami_constants[constant].value;
                if (clami_compiling) {
                    *clami_output_len = clami_symbol_mark;
                }
                goto emit_constant;
            }
        }
    }
    return 5;

emit_constant:
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('k');
        CLAMI_PUT_INT(*token);
    }
    return 4;

emit_native:
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('f');
        CLAMI_PUT_SHORT(*token);
    }
    return 3;

emit_prefix:
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('i');
        CLAMI_PUT_BYTE((char)kind);
    }
    return kind;

emit_string:
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('q');
        /* the length is written again below, without the escapes */
        length_pos = *clami_output_len;
        CLAMI_PUT_SHORT(*len);
        escapes = 0;
        for (src = 0; src < *len; src++) {
            ch = ctx->base[*token + src];
            if (ch == '\\' && src < *len - 1) {
                switch (ctx->base[*token + src + 1]) {
                case 't':
                    src++;
                    escapes++;
                    ch = '\t';
                    break;
                case 'r':
                    src++;
                    escapes++;
                    ch = '\r';
                    break;
                case 'n':
                    src++;
                    escapes++;
                    ch = '\n';
                    break;
                case '\\':
                    src++;
                    escapes++;
                    break;
                case '0':
                case '1':
                case '2':
                    if (src < *len - 3) {
                        ch = ((ctx->base[*token + src + 1] - '0') << 6)
                             | ((ctx->base[*token + src + 2] - '0') * 8)
                             | (ctx->base[*token + src + 3] - '0');
                        escapes += 3;
                        src += 3;
                    }
                    break;
                default:
                    break;
                }
            }
            CLAMI_PUT_BYTE((char)ch);
        }
        end_pos = *clami_output_len;
        *clami_output_len = length_pos;
        CLAMI_PUT_SHORT(*len - escapes);
        *clami_output_len = end_pos;
        CLAMI_PUT_BYTE('\0');
    }
    return 7;
}

/* Reads a binary or unary operator and returns its code (1 '!' .. 0x1c '--', op + 0x1e for 'op=';
   with unary, '&' and '-' are address-of 4 and negation 3); -207 for an illegal operator; appends
   a '$o' record in compile mode. */
int __cdecl code_getoperator(clami_context *ctx, int unary)
{
    int op;
    int ch;

    op = -207;
    if (ctx->pc >= ctx->end) {
        return -202;
    }
    if (*ctx->pc == '$') {
        op = ctx->pc[2];
        ctx->pc += 3;
        return op;
    }
    if (code_skipspace(ctx) != 0) {
        return -202;
    }
    ch = *ctx->pc;
    ctx->pc++;

    /* the operators that break out of the switch have an assignment form */
    switch (ch) {
    case ')':
        op = 0x1a;
        goto emit;
    case '+':
        if (*ctx->pc == '+') {
            ctx->pc++;
            op = 0x1b;
            goto emit;
        }
        op = 8;
        break;
    case '-':
        if (*ctx->pc == '-') {
            ctx->pc++;
            op = 0x1c;
            goto emit;
        }
        if (unary) {
            op = 3;
            goto emit;
        }
        op = 9;
        break;
    case '|':
        if (*ctx->pc == '|') {
            ctx->pc++;
            op = 0x16;
            goto emit;
        }
        op = 0x14;
        break;
    case '&':
        if (*ctx->pc == '&') {
            ctx->pc++;
            op = 0x15;
            goto emit;
        }
        if (unary) {
            op = 4;
            goto emit;
        }
        op = 0x12;
        break;
    case '>':
        if (*ctx->pc == '=') {
            ctx->pc++;
            op = 0xf;
            goto emit;
        }
        if (*ctx->pc == '>') {
            ctx->pc++;
            op = 0xb;
            break;
        }
        op = 0xe;
        goto emit;
    case '<':
        if (*ctx->pc == '=') {
            ctx->pc++;
            op = 0xd;
            goto emit;
        }
        if (*ctx->pc == '<') {
            ctx->pc++;
            op = 0xa;
            break;
        }
        op = 0xc;
        goto emit;
    case '!':
        if (*ctx->pc == '=') {
            ctx->pc++;
            op = 0x11;
        } else {
            op = 1;
        }
        goto emit;
    case '=':
        if (*ctx->pc == '=') {
            ctx->pc++;
            op = 0x10;
        } else {
            op = 0x19;
        }
        goto emit;
    case '~':
        op = 2;
        goto emit;
    case '*':
        op = 5;
        break;
    case '/':
        op = 6;
        break;
    case '%':
        op = 7;
        break;
    case '^':
        op = 0x13;
        break;
    case '?':
        op = 0x18;
        goto emit;
    case ':':
        op = 0x17;
        goto emit;
    default:
        return -207;
    }
    if (op >= 0 && *ctx->pc == '=') {
        ctx->pc++;
        op += 0x1e;
    }

emit:
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('o');
        CLAMI_PUT_BYTE((char)op);
    }
    return op;
}

/* Reads what ends an expression: 1 ')' (only at parenthesis level 0), 2 ',', 3 ';', 4 ']', 6 '};',
   7 '},', else 0 (not an end, which stays unread); -228 for a '}' without ';' or ',' behind it.
   Appends a '$t' record in compile mode. In compiled code that is being skipped, a '$j' record gives
   the token it stores. */
int __cdecl code_getterminator(clami_context *ctx, int level)
{
    int terminator;

    if (ctx->pc >= ctx->end) {
        return -202;
    }
    if (*ctx->pc == '$') {
        terminator = code_followjump(ctx, 0);
        if (terminator != 0) {
            return terminator;
        }
        terminator = ctx->pc[2];
        ctx->pc += 3;
        return terminator;
    }
    if (code_skipspace(ctx) != 0) {
        return -202;
    }
    switch (*ctx->pc) {
    case ')':
        if (level == 0) {
            ctx->pc++;
            terminator = 1;
        } else {
            terminator = 0;
        }
        break;
    case ',':
        ctx->pc++;
        terminator = 2;
        break;
    case ';':
        ctx->pc++;
        terminator = 3;
        break;
    case ']':
        ctx->pc++;
        terminator = 4;
        break;
    case '}':
        ctx->pc++;
        if (code_skipspace(ctx) != 0) {
            return -228;
        }
        switch (*ctx->pc) {
        case ',':
            ctx->pc++;
            terminator = 7;
            break;
        case ';':
            ctx->pc++;
            terminator = 6;
            break;
        default:
            return -228;
        }
        break;
    default:
        terminator = 0;
        break;
    }
    if (clami_compiling) {
        CLAMI_PUT_BYTE('$');
        CLAMI_PUT_BYTE('t');
        CLAMI_PUT_BYTE((char)terminator);
    }
    return terminator;
}
