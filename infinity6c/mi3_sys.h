/*
 * mi3_sys.h -- the SYS module: library version, binding one module's output
 * port to another's input, and the private memory pools the modules draw on.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_SYS_H
#define MI3_SYS_H

#include <stdint.h>

#include "mi3_common.h"

/* The library's version string, NUL-terminated. */
typedef struct {
    uint8_t version[128];
} mi3_version_t;

/* One port of one channel of one device of a module. */
typedef struct {
    mi3_module_t mod_id;
    uint32_t dev_id;
    uint32_t chn_id;
    uint32_t port_id;
} mi3_chn_port_t;

/* How frames pass across a binding. */
typedef enum {
    MI3_SYS_BIND_TYPE_FRAME_BASE = 1,
    MI3_SYS_BIND_TYPE_REALTIME = 4,
    MI3_SYS_BIND_TYPE_HW_RING = 16,
} mi3_bind_type_t;

/* Which member of mi3_pool_config_t's union a pool request uses. */
typedef enum {
    MI3_SYS_PER_DEV_PRIVATE_RING_POOL = 4,
} mi3_pool_type_t;

/* A pool for one channel of a device. */
typedef struct {
    mi3_module_t module;
    uint32_t devid;
    uint32_t channel;
    uint8_t mma_heap_name[32];
    uint32_t private_heap_size;
} mi3_pool_chn_t;

/* A pool for a whole device. */
typedef struct {
    mi3_module_t module;
    uint32_t devid;
    uint32_t reserve;
    uint8_t mma_heap_name[32];
    uint32_t private_heap_size;
} mi3_pool_dev_t;

/* The encoder's input ring buffer. */
typedef struct {
    uint32_t venc_input_ring_pool_static_size;
    uint8_t mma_heap_name[32];
} mi3_pool_venc_t;

/* A pool for one output port of a channel. */
typedef struct {
    mi3_module_t module;
    uint32_t devid;
    uint32_t channel;
    uint32_t port;
    uint8_t mma_heap_name[32];
    uint32_t private_heap_size;
} mi3_pool_port_t;

/* A ring of picture lines for a device, sized by its largest frame. */
typedef struct {
    mi3_module_t module;
    uint32_t devid;
    uint16_t max_width;
    uint16_t max_height;
    uint16_t ring_line;
    uint8_t mma_heap_name[32];
} mi3_pool_ring_t;

/* A request to create (create = 1) or destroy (0) a private pool. */
typedef struct {
    mi3_pool_type_t config_type;
    uint8_t create;
    union {
        mi3_pool_chn_t pre_chn_priv_pool_config;
        mi3_pool_dev_t pre_dev_priv_pool_config;
        mi3_pool_venc_t pre_vpe2_venc_ring_priv_pool_config;
        mi3_pool_port_t pre_chn_port_output_priv_pool;
        mi3_pool_ring_t pre_dev_priv_ring_pool_config;
    } config;
} mi3_pool_config_t;

#endif /* MI3_SYS_H */
