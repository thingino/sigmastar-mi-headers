/*
 * mi3_sensor.h -- the sensor (SNR) module: a sensor pad's resolutions, frame
 * rate, orientation and bus interface. It also holds the HDR, interface,
 * Bayer-order, precision and clock-edge types that VIF and ISP use too.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_SENSOR_H
#define MI3_SENSOR_H

#include <stdint.h>

#include "mi3_common.h"

/* HDR mode of a sensor stream. */
typedef enum {
    MI3_HDR_TYPE_OFF = 0,
} mi3_hdr_t;

/* The bus a sensor is attached by. */
typedef enum {
    MI3_INTF_MODE_BT656 = 0,
} mi3_intf_mode_t;

/* Colour order of the sensor's raw mosaic. */
typedef enum {
    MI3_SYS_PIXEL_BAYERID_MAX = 12,
} mi3_bayer_t;

/* Bits per raw sample. An enumeration in MI; holds MI's value. */
typedef uint32_t mi3_precision_t;

/* Pixel clock edge data is sampled on. */
typedef enum {
    MI3_CLK_EDGE_DOUBLE = 2,
} mi3_clk_edge_t;

/* How a MIPI sensor carries its HDR exposures. An enumeration in MI; holds MI's value. */
typedef uint32_t mi3_snr_hw_hdr_t;

/* One resolution a sensor offers. Packed, 4-byte aligned, as the library has it. */
typedef struct __attribute__((packed, aligned(4))) {
    mi3_rect_t crop_rect;
    mi3_size_t output_size;
    uint32_t max_fps;
    uint32_t min_fps;
    uint8_t str_res_desc[32]; /* NUL-terminated description */
} mi3_snr_res_t;

/* Sync signal polarities and delays of a parallel or BT.656 bus. */
typedef struct {
    int32_t vsync_polarity;
    int32_t hsync_polarity;
    int32_t pclk_polarity;
    uint32_t vsync_delay;
    uint32_t hsync_delay;
    uint32_t pclk_delay;
} mi3_snr_sync_t;

/* Parallel bus settings. */
typedef struct {
    mi3_snr_sync_t sync_attr;
} mi3_snr_parallel_t;

/* MIPI CSI-2 settings. */
typedef struct {
    uint32_t lane_num;
    uint32_t data_format;
    uint32_t hsync_mode;
    uint32_t sampling_delay;
    mi3_snr_hw_hdr_t hdr_hw_mode;
    uint32_t hdr_virchn_num;
    uint32_t long_packet_type[2];
} mi3_snr_mipi_t;

/* BT.656 settings. */
typedef struct {
    uint32_t multiplex_num;
    mi3_snr_sync_t sync_attr;
    mi3_clk_edge_t clk_edge;
    int32_t bit_swap;
} mi3_snr_bt656_t;

/* Bus settings; the member that applies follows the pad's interface mode. */
typedef union {
    mi3_snr_parallel_t parallel_attr;
    mi3_snr_mipi_t mipi_attr;
    mi3_snr_bt656_t bt656_attr;
} mi3_snr_intf_attr_t;

/* What a sensor pad is: plane count, bus and HDR mode. */
typedef struct {
    uint32_t plane_count;
    mi3_intf_mode_t intf_mode;
    mi3_hdr_t hdr_mode;
    mi3_snr_intf_attr_t intf_attr;
    uint8_t early_init; /* flag */
} mi3_snr_pad_info_t;

/* One plane (exposure) of a sensor pad: its name, raw format and exposure. */
typedef struct {
    uint32_t plane_id;
    uint8_t sensor_name[32];
    mi3_rect_t cap_rect;
    mi3_bayer_t bayer_id;
    mi3_precision_t pix_precision;
    int32_t hdr_src;
    uint32_t shutter_us;
    uint32_t sensor_gain_x1024; /* 1024 = 1x */
    uint32_t comp_gain;
    mi3_pixel_format_t pixel;
} mi3_snr_plane_info_t;

#endif /* MI3_SENSOR_H */
