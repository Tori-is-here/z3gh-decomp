#include "async_read_request.h"

#include <string.h>

/* Target 0x0021D120. */
void build_async_read_request_and_advance_slot(
    const AsyncReadRequestSource *source);

/* Target 0x0021D1F0. The mode field remains zero from memset in the observed
 * code, so its guarded counter/slot updates do not run in this reconstruction. */
void build_async_read_request_with_optional_slot(const AsyncReadRequestSource *source)
{
    AsyncReadRequest request;
    memset(&request, 0, sizeof(request));
    request.source_34 = source->source_0c;
    request.source_30 = source->source_08;
    request.selected_profile_48 = (uintptr_t)(((uint8_t *)g_async_read_runtime_config_pointer_00427A00) +
                                              *((const int32_t *)(source->source_08 + 0x1350u)) * 0x30);
    request.source_38 = source->source_10;
    request.option_54 = 0;
    request.option_56 = 8;
    dispatch_async_read_request_through_manager(&request);
}
