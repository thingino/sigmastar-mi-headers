/*
 * mi3_vif.h -- the video input (VIF) module: groups of capture devices fed by
 * a sensor bus, each device's input crop and its output ports.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_VIF_H
#define MI3_VIF_H

#include <stdint.h>

#include "mi3_common.h"
#include "mi3_sensor.h"

/* How many sensors share one capture group. */
typedef enum {
    MI3_VIF_WORK_MODE_1MULTIPLEX = 0,
} mi3_vif_work_mode_t;

/* Sensor master clock the group drives. An enumeration in MI; holds MI's value. */
typedef uint32_t mi3_vif_mclk_t;

/* Share of the input frames an output port passes on. */
typedef enum {
    MI3_VIF_FRAMERATE_FULL = 0,
} mi3_vif_frame_rate_t;

/* A capture group: the bus, multiplexing, HDR mode and clocking. */
typedef struct {
    mi3_intf_mode_t intf_mode;
    mi3_vif_work_mode_t work_mode;
    mi3_hdr_t hdr_type;
    mi3_clk_edge_t clk_edge;
    mi3_vif_mclk_t mclk;
    int32_t scan_mode;
    uint32_t group_stitch_mask;
} mi3_vif_group_attr_t;

/* A capture device: input pixel format and crop. */
typedef struct {
    mi3_pixel_format_t input_pixel;
    mi3_rect_t input_rect;
    int32_t field;
    uint8_t h2t1p_mode; /* flag */
} mi3_vif_dev_attr_t;

/* A device's output port: capture window, output size and format. */
typedef struct {
    mi3_rect_t cap_rect;
    mi3_size_t dest_size;
    mi3_pixel_format_t pix_format;
    mi3_vif_frame_rate_t frame_rate;
    mi3_compress_t compress_mode;
} mi3_vif_port_attr_t;

#endif /* MI3_VIF_H */
