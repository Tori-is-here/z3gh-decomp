#ifndef DBZ_TASK_CALLBACK_H
#define DBZ_TASK_CALLBACK_H

typedef void (*TaskCallback)();

/* Every place that gives a task its next callback compiles to a test for null
 * followed by a store, as an inlined helper like this one does. */
static inline TaskCallback checked_callback(TaskCallback callback)
{
    if (!callback)
        callback = 0;
    return callback;
}

/* The store included, for a task whose callback is at 0x1C. */
static inline void set_task_callback(void *task, TaskCallback callback)
{
    *(TaskCallback *)((char *)task + 0x1C) = (callback == 0) ? 0 : callback;
}

#endif
