/*
 * mi3_common.h -- types every MI 3.0 module shares: rectangles and sizes,
 * pixel formats, frame compression modes and the module identifiers.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_COMMON_H
#define MI3_COMMON_H

#include <stdint.h>

/* A rectangle in pixels: top-left corner, then width and height. */
typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t width;
    uint16_t height;
} mi3_rect_t;

/* A picture size in pixels. */
typedef struct {
    uint16_t width;
    uint16_t height;
} mi3_size_t;

/* Layout of the pixels in a frame buffer. */
typedef enum {
    MI3_SYS_PIXEL_FRAME_YUV422_YUYV = 0,
    MI3_SYS_PIXEL_FRAME_YUV_SEMIPLANAR_420 = 11,
    MI3_SYS_PIXEL_FRAME_YUV_SEMIPLANAR_420_NV21 = 12,
    MI3_SYS_PIXEL_FRAME_YUV422_UYVY = 14,
    MI3_SYS_PIXEL_FRAME_YUV420_PLANAR = 18,
    /* Raw Bayer formats are numbered upward from this base. */
    MI3_SYS_PIXEL_FRAME_RGB_BAYER_BASE = 20,
} mi3_pixel_format_t;

/* How a frame buffer is compressed in memory. */
typedef enum {
    MI3_SYS_COMPRESS_MODE_NONE = 0,
    MI3_SYS_COMPRESS_MODE_IFC = 6,
} mi3_compress_t;

/* Module identifiers, used to name a channel port or the module a memory pool belongs to. */
typedef enum {
    MI3_MODULE_ID_VENC = 2,
    MI3_MODULE_ID_AI = 4,
    MI3_MODULE_ID_VIF = 6,
    MI3_MODULE_ID_ISP = 33,
    MI3_MODULE_ID_SCL = 34,
} mi3_module_t;

#endif /* MI3_COMMON_H */
