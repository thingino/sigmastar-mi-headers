/*
 * mi3_rgn.h -- the region (RGN) module: on-screen bitmaps and solid covers
 * drawn over a channel port's frames.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_RGN_H
#define MI3_RGN_H

#include <stdint.h>

#include "mi3_common.h"
#include "mi3_sys.h"

/* Kind of region. */
typedef enum {
    MI3_RGN_TYPE_OSD = 0,
    MI3_RGN_TYPE_COVER = 1,
} mi3_rgn_type_t;

/* Pixel format of a region's bitmap. */
typedef enum {
    MI3_RGN_PIXEL_FORMAT_ARGB1555 = 0,
    MI3_RGN_PIXEL_FORMAT_ARGB4444 = 1,
    MI3_RGN_PIXEL_FORMAT_ARGB8888 = 6,
} mi3_rgn_pixel_format_t;

/* Where an OSD's transparency comes from. */
typedef enum {
    MI3_RGN_PIXEL_ALPHA = 0,
} mi3_rgn_alpha_mode_t;

typedef struct {
    uint32_t width;
    uint32_t height;
} mi3_rgn_size_t;

typedef struct {
    uint32_t x;
    uint32_t y;
} mi3_rgn_point_t;

/* A solid rectangle. */
typedef struct {
    uint32_t layer;
    mi3_rgn_size_t size;
    uint32_t color;
} mi3_rgn_cover_t;

/* Background and foreground alpha, used with per-pixel alpha. */
typedef struct {
    uint8_t bg_alpha;
    uint8_t fg_alpha;
} mi3_rgn_alpha_bgfg_t;

/* Alpha values; the member follows the alpha mode. */
typedef union {
    mi3_rgn_alpha_bgfg_t argb1555_alpha;
    uint8_t constant_alpha;
} mi3_rgn_alpha_param_t;

typedef struct {
    mi3_rgn_alpha_mode_t alpha_mode;
    mi3_rgn_alpha_param_t alpha_para;
} mi3_rgn_osd_alpha_t;

/* A bitmap overlay. */
typedef struct {
    uint32_t layer;
    mi3_rgn_osd_alpha_t osd_alpha_attr;
} mi3_rgn_osd_t;

/* One colour of the index palette. */
typedef struct {
    uint8_t alpha;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} mi3_rgn_palette_entry_t;

/* The palette the indexed formats look colours up in. */
typedef struct {
    mi3_rgn_palette_entry_t element[256];
} mi3_rgn_palette_t;

/* What a region is, set when it is created. */
typedef struct {
    mi3_rgn_type_t type;
    mi3_rgn_pixel_format_t pixel_fmt;
    mi3_rgn_size_t size;
} mi3_rgn_attr_t;

/* Pixels to load into an OSD region. */
typedef struct {
    mi3_rgn_pixel_format_t pixel_format;
    mi3_rgn_size_t size;
    void *data;
} mi3_rgn_bitmap_t;

/* How a region shows on one channel port; the union member follows its type. */
typedef struct {
    uint8_t show; /* flag */
    mi3_rgn_point_t point;
    union {
        mi3_rgn_cover_t cover_chn_port;
        mi3_rgn_osd_t osd_chn_port;
    };
} mi3_rgn_chn_param_t;

#endif /* MI3_RGN_H */
