/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 *  KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#include <errno.h>
#include <stdbool.h>

#include "celix_bundle_activator.h"
#include "celix_bundle_context.h"
#include "celix_compiler.h"
#include "celix_threads.h"

#define RELEASE_SERVICE_NAME "celix.test.blocking_start.release"
#define MAX_BLOCK_TIME_IN_SECONDS 5.0

typedef struct blocking_start_activator {
    celix_thread_mutex_t mutex;
    celix_thread_cond_t cond;
    bool released;
    long trackerId;
} blocking_start_activator_t;

static void blockingStart_releaseAdded(void* handle, void* svc CELIX_UNUSED) {
    blocking_start_activator_t* act = handle;
    celixThreadMutex_lock(&act->mutex);
    act->released = true;
    celixThreadCondition_broadcast(&act->cond);
    celixThreadMutex_unlock(&act->mutex);
}

static celix_status_t blockingStartActivator_start(blocking_start_activator_t* act, celix_bundle_context_t* ctx) {
    act->trackerId = -1L;
    act->released = false;
    celixThreadMutex_create(&act->mutex, NULL);
    celixThreadCondition_init(&act->cond, NULL);

    celix_service_tracking_options_t opts = CELIX_EMPTY_SERVICE_TRACKING_OPTIONS;
    opts.filter.serviceName = RELEASE_SERVICE_NAME;
    opts.callbackHandle = act;
    opts.add = blockingStart_releaseAdded;
    act->trackerId = celix_bundleContext_trackServicesWithOptionsAsync(ctx, &opts);

    /*
     * Block the bundle start and keep the bundle state transition lock held until the test registers the
     * release service. The timeout ensures a failing test cannot hang forever.
     */
    struct timespec deadline = celixThreadCondition_getDelayedTime(MAX_BLOCK_TIME_IN_SECONDS);
    celixThreadMutex_lock(&act->mutex);
    while (!act->released) {
        celix_status_t status = celixThreadCondition_waitUntil(&act->cond, &act->mutex, &deadline);
        if (status == ETIMEDOUT) {
            break;
        }
    }
    celixThreadMutex_unlock(&act->mutex);
    return CELIX_SUCCESS;
}

static celix_status_t blockingStartActivator_stop(blocking_start_activator_t* act, celix_bundle_context_t* ctx) {
    if (act->trackerId >= 0) {
        celix_bundleContext_stopTracker(ctx, act->trackerId);
        act->trackerId = -1L;
    }
    celixThreadMutex_destroy(&act->mutex);
    celixThreadCondition_destroy(&act->cond);
    return CELIX_SUCCESS;
}

CELIX_GEN_BUNDLE_ACTIVATOR(blocking_start_activator_t, blockingStartActivator_start, blockingStartActivator_stop);
