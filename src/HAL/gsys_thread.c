#include "rs3d_platform.h"
#include "rs3d_decls.h"

/* gsys_thread: GSYS's threads and the messages between them. Two threads are made with it: the HAL thread,
   in which the game runs, and the data thread, which reads the resources; the messages are the requests for
   resources and their replies. Each thread has a ring of message pointers and two semaphores: access_sem
   guards the ring, and msg_sem, raised for each message put in, lets the thread wait for one. A thread is
   named by its id, a number from 1. */

/* the platform's names */
#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef INFINITE
#define INFINITE 0xffffffff
#endif
#ifndef CREATE_SUSPENDED
#define CREATE_SUSPENDED 4
#endif
#ifndef THREAD_PRIORITY_IDLE
#define THREAD_PRIORITY_IDLE (-15)
#endif
#ifndef THREAD_PRIORITY_LOWEST
#define THREAD_PRIORITY_LOWEST (-2)
#endif
#ifndef THREAD_PRIORITY_BELOW_NORMAL
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
#endif
#ifndef THREAD_PRIORITY_NORMAL
#define THREAD_PRIORITY_NORMAL 0
#endif
#ifndef THREAD_PRIORITY_ABOVE_NORMAL
#define THREAD_PRIORITY_ABOVE_NORMAL 1
#endif
#ifndef THREAD_PRIORITY_HIGHEST
#define THREAD_PRIORITY_HIGHEST 2
#endif
#ifndef THREAD_PRIORITY_TIME_CRITICAL
#define THREAD_PRIORITY_TIME_CRITICAL 15
#endif

/* the one lock of gsys_thread_lock */
#ifndef GSYS_NUM_THREAD_LOCKS
#define GSYS_NUM_THREAD_LOCKS 1
#endif

/* Initialises the thread lock and empties the thread list. */
bool __cdecl gsys_SetupThreadManager(void)
{
    int i;

    for (i = 0; i < GSYS_NUM_THREAD_LOCKS; i++) {
        InitializeCriticalSection(&gsys_thread_lock[i]);
    }
    gsys_last_thread_id = 0;
    gsys_msg_serial = 0;
    gsys_threads = NULL;
    gsys_threads_initialized = true;
    return true;
}

/* Deletes the thread lock. */
bool __cdecl gsys_ExitThreadManager(void)
{
    int i;

    for (i = 0; i < GSYS_NUM_THREAD_LOCKS; i++) {
        DeleteCriticalSection(&gsys_thread_lock[i]);
    }
    gsys_threads_initialized = false;
    return true;
}

/* Creates a suspended Win32 thread with a message queue and returns its GSYS thread id (0 on
   failure). */
int __stdcall gsys_CreateThread(ushort queue_size, uint stack_size, uchar priority,
                                LPTHREAD_START_ROUTINE proc)
{
    gsys_thread *thread;
    gsys_thread *last;
    gsys_thread *next;
    int id;
    int win_priority;

    if (queue_size == 0) {
        gsys_ErrorPrintf("gsys_CreateThread(): Please specify a size for the message queue!\n");
        return 0;
    }
    EnterCriticalSection(&gsys_thread_lock[0]);

    /* the queue's slots follow the record */
    thread = gsys_malloc(sizeof(gsys_thread) + queue_size * sizeof(void *), 0x81);
    if (thread == NULL) {
        gsys_ErrorPrintf("gsys_CreateThread(): No memory for thread structure!\n");
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return 0;
    }
    gsys_last_thread_id++;
    thread->id = gsys_last_thread_id;
    thread->priority = priority;
    thread->state = 1;
    thread->proc = proc;
    thread->stack_size = stack_size;
    thread->next = NULL;
    thread->queue.capacity = queue_size;
    thread->queue.count = 0;
    thread->queue.head = 0;
    thread->queue.owner_id = thread->id;
    thread->queue.slots = (void **)(thread + 1);

    sprintf(thread->access_sem_name, "SA%08x", thread->id);
    thread->access_sem = CreateSemaphoreA(NULL, 1, 1, thread->access_sem_name);
    if (thread->access_sem == NULL) {
        gsys_ErrorPrintf("gsys_CreateThread(): Could not create a new message queue semaphore!\n");
        gsys_free(thread);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return 0;
    }
    sprintf(thread->msg_sem_name, "SM%08x", thread->id);
    thread->msg_sem = CreateSemaphoreA(NULL, 0, thread->queue.capacity, thread->msg_sem_name);
    if (thread->msg_sem == NULL) {
        gsys_ErrorPrintf("gsys_CreateThread(): Could not create a new message queue semaphore!\n");
        CloseHandle(thread->access_sem);
        gsys_free(thread);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return 0;
    }

    if (gsys_threads == NULL) {
        gsys_threads = thread;
    } else {
        last = gsys_threads;
        for (next = last->next; next != NULL; next = last->next) {
            last = next;
        }
        last->next = thread;
    }

    thread->handle = CreateThread(NULL, thread->stack_size, thread->proc, thread, CREATE_SUSPENDED,
                                  &thread->win32_id);
    id = thread->id;
    win_priority = gsys_ConvertThreadPriority(thread->priority);
    if (!SetThreadPriority(thread->handle, win_priority)) {
        gsys_ErrorPrintf("gsys_CreateThread(): Failed to set thread priority!\n");
        TerminateThread(thread->handle, 0);
        /* note: the freed record stays in the thread list, and its semaphores stay open */
        gsys_free(thread);
        id = 0;
    }
    LeaveCriticalSection(&gsys_thread_lock[0]);
    return id;
}

/* Maps a GSYS priority (0..255) to a Win32 thread priority (-15..15). */
int __cdecl gsys_ConvertThreadPriority(uchar priority)
{
    if (priority == 0) {
        return THREAD_PRIORITY_IDLE;
    }
    if (priority < 5) {
        return THREAD_PRIORITY_LOWEST;
    }
    if (priority < 10) {
        return THREAD_PRIORITY_BELOW_NORMAL;
    }
    if (priority < 15) {
        return THREAD_PRIORITY_NORMAL;
    }
    if (priority < 20) {
        return THREAD_PRIORITY_ABOVE_NORMAL;
    }
    if (priority < 255) {
        return THREAD_PRIORITY_HIGHEST;
    }
    return THREAD_PRIORITY_TIME_CRITICAL;
}

/* Resumes a created thread. */
bool __stdcall gsys_StartThread(int thread_id)
{
    gsys_thread *thread;

    EnterCriticalSection(&gsys_thread_lock[0]);
    for (thread = gsys_threads; thread != NULL && thread->id != thread_id; thread = thread->next) {
    }
    if (thread == NULL) {
        gsys_ErrorPrintf("gsys_StartThread(): There is no thread #%d!\n", thread_id);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return false;
    }
    if (thread->state != 1) {
        gsys_ErrorPrintf(
            "gsys_StartThread(): Cannot start thread #%d. It is not in a startable state!\n",
            thread_id);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return false;
    }
    if (ResumeThread(thread->handle) == 0xffffffff) {
        gsys_ErrorPrintf("gsys_CreateThread(): Failed to resume thread #%d!\n", thread_id);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return false;
    }
    thread->state = 2;
    LeaveCriticalSection(&gsys_thread_lock[0]);
    return true;
}

/* Terminates a thread, closes its semaphores and frees its record; returns true when the thread
   existed and went away. */
bool __stdcall gsys_DeleteThread(int thread_id)
{
    gsys_thread *thread;
    gsys_thread *prev;
    BOOL terminated;
    BOOL access_closed;
    BOOL msg_closed;

    EnterCriticalSection(&gsys_thread_lock[0]);
    prev = gsys_threads;
    for (thread = gsys_threads; thread != NULL && thread->id != thread_id; thread = thread->next) {
        prev = thread;
    }
    if (thread == NULL) {
        gsys_ErrorPrintf("gsys_DeleteThread(): Cannot kill thread #%d. It does not exist!\n",
                         thread_id);
        LeaveCriticalSection(&gsys_thread_lock[0]);
        return false;
    }
    thread->state = 0;
    terminated = TerminateThread(thread->handle, 0);
    access_closed = CloseHandle(thread->access_sem);
    msg_closed = CloseHandle(thread->msg_sem);
    if (thread == gsys_threads) {
        gsys_threads = thread->next;
    } else {
        prev->next = thread->next;
    }
    gsys_free(thread);
    LeaveCriticalSection(&gsys_thread_lock[0]);
    if (!terminated) {
        gsys_ErrorPrintf("gsys_DeleteThread(): Failed to terminate thread #%d.\n\tIt might have been system terminated!\n",
                         thread_id);
        return false;
    }
    if (!access_closed || !msg_closed) {
        gsys_ErrorPrintf("gsys_DeleteThread(): Failed to close semaphore on thread #%d!\n",
                         thread_id);
        return false;
    }
    return true;
}

/* Gives up the thread's turn: nothing to do here, where the operating system schedules the
   threads. */
bool __stdcall gsys_YieldThread(int thread_id)
{
    (void)thread_id;
    return true;
}

/* Queues a message for a thread and signals it; returns true when both were done. For a full queue it
   would try again with flags bit 0 set and return false without, but _gsys_PutMsg never says that the
   queue is full. */
bool __stdcall gsys_SendMsg(int from_id, int to_id, gsys_msg *msg, uint flags)
{
    gsys_thread *target;
    gsys_thread *sender;
    int queued;
    BOOL released;
    LONG previous_count;

    for (target = gsys_threads; target != NULL && target->id != to_id; target = target->next) {
    }
    for (sender = gsys_threads; sender != NULL && sender->id != from_id; sender = sender->next) {
    }
    if (target == NULL) {
        gsys_ErrorPrintf(
            "gsys_SendMsg(): Cannot send message to thread #%d. It does not exist!\n", to_id);
        return false;
    }
    if (sender == NULL) {
        /* note: the text has no place for the id */
        gsys_ErrorPrintf("gsys_SendMsg(): Cannot send message. Your thread id is invalid!\n",
                         from_id);
        return false;
    }
    msg->status = 0;
    msg->serial = gsys_msg_serial;
    gsys_msg_serial++;
    msg->reply_queue = &sender->queue;

    WaitForSingleObject(target->access_sem, INFINITE);
    queued = _gsys_PutMsg(&target->queue, msg, flags, false);
    released = ReleaseSemaphore(target->access_sem, 1, &previous_count);
    while (released && queued == -1) {
        if (!(flags & 1)) {
            return false;
        }
        WaitForSingleObject(target->access_sem, INFINITE);
        queued = _gsys_PutMsg(&target->queue, msg, flags, false);
        released = ReleaseSemaphore(target->access_sem, 1, &previous_count);
    }
    if (!released) {
        gsys_ErrorPrintf("gsys_SendMsg(): Could not clear semaphore!\n");
        return false;
    }
    /* note: this fails when msg_sem has reached the queue's capacity, and the message is in the queue
       all the same */
    if (!ReleaseSemaphore(target->msg_sem, 1, &previous_count)) {
        gsys_ErrorPrintf("gsys_SendMsg(): Could not set message present semaphore!\n");
        return false;
    }
    return true;
}

/* Stores a message in a queue's ring buffer. Its callers treat -1 as 'queue full', which this build
   never returns: it does not look for room, and in a full queue the message takes the place of the
   one at the head. */
int __cdecl _gsys_PutMsg(gsys_msgqueue *queue, gsys_msg *msg, uint flags, bool at_head)
{
    (void)flags;
    if (at_head) {
        /* note: this overwrites the message at the head and still counts one more; what it returns
           is only what the register held, and no caller comes here */
        queue->slots[queue->head] = msg;
        queue->count++;
        return (int)queue;
    }
    queue->slots[(queue->head + queue->count) % queue->capacity] = msg;
    queue->count++;
    return queue->count;
}

/* Takes the next message of a thread's queue without waiting for one; NULL if none.
   note: it leaves msg_sem as it is, so a later gsys_WaitMsg returns at once for the message taken here,
   with whatever the slot at the head holds. */
gsys_msg * __stdcall gsys_GetMsg(int thread_id)
{
    gsys_thread *thread;
    gsys_msg *msg;
    LONG previous_count;

    for (thread = gsys_threads; thread != NULL && thread->id != thread_id; thread = thread->next) {
    }
    if (thread == NULL) {
        gsys_ErrorPrintf(
            "gsys_GetMsg(): Cannot get message for thread #%d. It does not exist!\n", thread_id);
        return NULL;
    }
    WaitForSingleObject(thread->access_sem, INFINITE);
    if (thread->queue.count == 0) {
        if (!ReleaseSemaphore(thread->access_sem, 1, &previous_count)) {
            gsys_ErrorPrintf("gsys_SendMsg(): Could not clear semaphore!\n");
        }
        return NULL;
    }
    msg = thread->queue.slots[thread->queue.head];
    thread->queue.head = (thread->queue.head + 1) % thread->queue.capacity;
    thread->queue.count--;
    if (!ReleaseSemaphore(thread->access_sem, 1, &previous_count)) {
        gsys_ErrorPrintf("gsys_SendMsg(): Could not clear semaphore!\n");
        return NULL;
    }
    return msg;
}

/* Waits for and takes the next message of a thread's queue. */
gsys_msg * __stdcall gsys_WaitMsg(int thread_id)
{
    gsys_thread *thread;
    gsys_msg *msg;

    for (thread = gsys_threads; thread != NULL && thread->id != thread_id; thread = thread->next) {
    }
    if (thread == NULL) {
        gsys_ErrorPrintf(
            "gsys_WaitMsg(): Cannot get message for thread #%d. It does not exist!\n", thread_id);
        return NULL;
    }
    /* note: unlike gsys_GetMsg, it changes the queue without its access semaphore */
    WaitForSingleObject(thread->msg_sem, INFINITE);
    msg = thread->queue.slots[thread->queue.head];
    thread->queue.head = (thread->queue.head + 1) % thread->queue.capacity;
    thread->queue.count--;
    return msg;
}

/* Puts a message back into a thread's own queue, at its end. */
bool __stdcall gsys_PutbackMsg(int thread_id, gsys_msg *msg)
{
    gsys_thread *thread;
    int queued;
    BOOL released;
    LONG previous_count;

    for (thread = gsys_threads; thread != NULL && thread->id != thread_id; thread = thread->next) {
    }
    if (thread == NULL) {
        /* note: the text has no place for the id */
        gsys_ErrorPrintf("gsys_PutbackMsg(): Cannot send message. Your thread id is invalid!\n",
                         thread_id);
        return false;
    }
    WaitForSingleObject(thread->access_sem, INFINITE);
    queued = _gsys_PutMsg(&thread->queue, msg, 1, false);
    released = ReleaseSemaphore(thread->access_sem, 1, &previous_count);
    while (released && queued == -1) {
        WaitForSingleObject(thread->access_sem, INFINITE);
        queued = _gsys_PutMsg(&thread->queue, msg, 1, false);
        released = ReleaseSemaphore(thread->access_sem, 1, &previous_count);
    }
    if (!released) {
        gsys_ErrorPrintf("gsys_PutbackMsg(): Could not clear semaphore!\n");
        return false;
    }
    if (!ReleaseSemaphore(thread->msg_sem, 1, &previous_count)) {
        gsys_ErrorPrintf("gsys_PutbackMsg(): Could not set message present semaphore!\n");
        return false;
    }
    return true;
}

/* Returns the result word of a reply message. */
int __stdcall gsys_GetMsgResult(gsys_reply *reply)
{
    return reply->result;
}

/* Returns whether the thread manager is set up. */
bool __cdecl gsys_IsThreadManagerSetup(void)
{
    return gsys_threads_initialized;
}
