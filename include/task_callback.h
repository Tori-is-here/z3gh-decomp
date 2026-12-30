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

#endif
