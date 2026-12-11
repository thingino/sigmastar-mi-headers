/*
 * mi3_scl.h -- the scaler (SCL) module: channels that crop, scale, rotate and
 * convert frames, one output port per stream size.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_SCL_H
#define MI3_SCL_H

#include <stdint.h>

#include "mi3_common.h"

/* Rotation applied by a channel. */
typedef enum {
    MI3_SYS_ROTATE_NONE = 0,
} mi3_rotate_t;

/* Run-time channel settings. */
typedef struct {
    mi3_rotate_t rot;
} mi3_scl_chn_param_t;

/* An output port: input crop, output size, orientation and format. */
typedef struct {
    mi3_rect_t scl_out_crop_rect;
    mi3_size_t scl_output_size;
    uint8_t mirror; /* flag */
    uint8_t flip;   /* flag */
    mi3_pixel_format_t pixel_format;
    mi3_compress_t compress_mode;
} mi3_scl_port_param_t;

#endif /* MI3_SCL_H */
