/*
 * mi3_isp.h -- the image signal processor (ISP) module: devices and channels
 * that turn a sensor's raw frames into YUV, their output ports, exposure
 * limits, the live custom-3A status, and the sizes and byte offsets of the
 * tuning blocks it takes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_ISP_H
#define MI3_ISP_H

#include <stdint.h>

#include "mi3_common.h"
#include "mi3_sensor.h"

/* Initial image-quality parameters handed to a new channel. */
typedef struct {
    uint32_t revision;
    uint32_t size;
    uint8_t data[64];
} mi3_isp_iq_param_t;

/* A channel: the sensor it serves and its starting tuning. */
typedef struct {
    uint32_t sensor_bind_id;
    mi3_isp_iq_param_t isp_cust_iq_param;
    uint32_t sync_3a_type;
} mi3_isp_chn_attr_t;

/* Range the auto-exposure may move in. Gains are 1024 per unit (1x). */
typedef struct {
    uint32_t min_shutter_us;
    uint32_t max_shutter_us;
    uint32_t min_fn_x10; /* aperture f-number x 10 */
    uint32_t max_fn_x10;
    uint32_t min_sensor_gain;
    uint32_t min_isp_gain;
    uint32_t max_sensor_gain;
    uint32_t max_isp_gain;
} mi3_isp_expo_limit_t;

/* Run-time channel settings. */
typedef struct {
    mi3_hdr_t hdr_type;
    int32_t level_3dnr;
    uint8_t mirror; /* flag */
    uint8_t flip;   /* flag */
    int32_t rot;
    uint8_t y2b_enable; /* flag */
} mi3_isp_chn_param_t;

/* A channel's output port: crop and output format. */
typedef struct {
    mi3_rect_t crop_rect;
    mi3_pixel_format_t pixel_format;
    mi3_compress_t compress_mode;
    uint32_t buf_layout; /* buffer layout; 0 = one plane */
} mi3_isp_port_param_t;

/* Whether a tuning module follows its per-gain table or its manual block. */
typedef enum {
    MI3_ISP_OP_TYPE_AUTO = 0,   /* the per-gain table of the tuning applies */
    MI3_ISP_OP_TYPE_MANUAL = 1, /* the manual block applies */
} mi3_isp_op_type_t;

/*
 * Two different flicker enumerations. They order 60 Hz and 50 Hz differently:
 * never pass a value of one where the other is expected.
 */

/* Anti-flicker setting: the 4-byte argument of MI_ISP_AE_GetFlicker/SetFlicker. */
typedef enum {
    MI3_ISP_AE_FLICKER_TYPE_DISABLE = 0,
    MI3_ISP_AE_FLICKER_TYPE_60HZ = 1,
    MI3_ISP_AE_FLICKER_TYPE_50HZ = 2,
} mi3_isp_ae_flicker_type_t;

/* Mains frequency for flicker detection: mi3_isp_ae_flicker_ex_t.flicker_type. */
typedef enum {
    MI3_ISP_AE_FLICKER_DETECT_60HZ = 0,
    MI3_ISP_AE_FLICKER_DETECT_50HZ = 1,
} mi3_isp_ae_flicker_detect_type_t;

/*
 * The custom-3A status blocks below are packed. Where the library has a
 * pointer they carry a uint32_t: the same four bytes on the 32-bit target,
 * and the layout then also holds when compiled on a 64-bit host.
 */

/* What MI_ISP_CUS3A_GetAeStatus fills: the running auto-exposure's state. */
typedef struct __attribute__((packed)) {
    uint32_t size;
    uint32_t hist1; /* pointer */
    uint32_t hist2; /* pointer */
    uint32_t avg_blk_x;
    uint32_t avg_blk_y;
    uint32_t avgs;        /* pointer */
    uint32_t shutter;     /* microseconds */
    uint32_t sensor_gain; /* 1024 = 1x */
    uint32_t isp_gain;    /* 1024 = 1x */
    uint32_t shutter_hdr_short;
    uint32_t sensor_gain_hdr_short;
    uint32_t isp_gain_hdr_short;
    uint32_t pre_avg_y; /* the previous frame's average brightness */
    uint8_t hdr_ctl_mode;
    uint32_t fn_x10;
    uint32_t cur_fps;
    uint32_t pre_weight_y;
    uint8_t ch_group_id;
    uint32_t ch_sync_3a_type;
    uint8_t group_sync_ch_num;
    uint8_t sync_3a_ch_map[8][2];
} mi3_isp_cus3a_ae_info_t;

/* What MI_ISP_CUS3A_GetAwbStatus fills: the running white balance's state. */
typedef struct __attribute__((packed)) {
    uint32_t size;
    uint32_t avg_blk_x;
    uint32_t avg_blk_y;
    uint32_t cur_r_gain; /* 1024 = 1x */
    uint32_t cur_g_gain;
    uint32_t cur_b_gain;
    uint32_t avgs; /* pointer */
    uint8_t hdr_mode;
    uint32_t awb_statis_short; /* pointer */
    uint32_t bv_x16384;
    int32_t weight_y;
    uint8_t ch_group_id;
    uint32_t ch_sync_3a_type;
    uint8_t group_sync_ch_num;
    uint8_t sync_3a_ch_map[8][2];
} mi3_isp_cus3a_awb_info_t;

/* The argument of MI_ISP_AE_GetFlickerEx and MI_ISP_AE_SetFlickerEx. */
typedef struct {
    uint32_t enable;  /* 0 or 1 */
    uint32_t op_type; /* mi3_isp_op_type_t */
    uint8_t amp_sensitivity;
    uint8_t score_thd;
    uint8_t refresh_cycles;
    uint8_t valid_times_thd;
    uint32_t flicker_type; /* mi3_isp_ae_flicker_detect_type_t, not mi3_isp_ae_flicker_type_t */
} mi3_isp_ae_flicker_ex_t;

/*
 * Tuning blocks passed by pointer to the IQ and AE get/set calls. Each _SIZE
 * is the length of the whole argument; each _OFF is a byte offset from its
 * start unless said otherwise.
 */

/* Every block with an auto/manual mode starts with these two 32-bit words. */
#define MI3_ISP_IQ_ENABLE_OFF 0  /* 0 or 1: the module on */
#define MI3_ISP_IQ_OP_TYPE_OFF 4 /* mi3_isp_op_type_t */

/* AE exposure compensation (Get/SetEvComp). */
#define MI3_ISP_AE_EV_COMP_SIZE 8
/* AE anti-flicker (Get/SetFlicker): one mi3_isp_ae_flicker_type_t. */
#define MI3_ISP_AE_FLICKER_SIZE 4

/* Colour transform, extended form (Get/SetColorTrans_EX). */
#define MI3_ISP_CT_EX_SIZE 8
#define MI3_ISP_CT_EX_MODE_OFF 4 /* mode byte; the manual block starts here */

/* Colour transform (Get/SetColorTrans). */
#define MI3_ISP_CT_SIZE 28
#define MI3_ISP_CT_Y_OFFSET_OFF 4 /* Y, U, V offsets, 16 bits each; manual block starts here */
#define MI3_ISP_CT_MATRIX_OFF 10  /* 3x3 RGB-to-YUV matrix, 16-bit entries */
#define MI3_ISP_CT_MATRIX_N 9
#define MI3_ISP_CT_MATRIX_MOD 1024 /* entries are 10-bit two's complement */
#define MI3_ISP_CT_OFFSET_MOD 2048 /* offsets are 11-bit two's complement */

/* Defog (Get/SetDefog). */
#define MI3_ISP_DEFOG_SIZE 28
#define MI3_ISP_DEFOG_MANUAL_OFF 24 /* manual strength byte */

/* Colour to grey (Get/SetColorToGray): one 4-byte enum. */
#define MI3_ISP_GRAY_SIZE 4

/*
 * 3D noise reduction (Get/SetNr3d): 16 per-gain auto entries from offset 8,
 * then the manual entry at 8 + 16 * 112 = 1800, all with the same layout.
 */
#define MI3_ISP_NR3D_SIZE 1912
#define MI3_ISP_NR3D_AUTO_OFF 8
#define MI3_ISP_NR3D_AUTO_N 16
#define MI3_ISP_NR3D_ENTRY_SIZE 112
#define MI3_ISP_NR3D_TF_STR_Y_OFF 0 /* within an entry: luma temporal-filter strength */

/* Sharpness (Get/SetSharpness). */
#define MI3_ISP_SHARPNESS_SIZE 6264
#define MI3_ISP_SHARPNESS_MANUAL_OFF 5896
#define MI3_ISP_SHARPNESS_STRENGTH_OFF 0 /* within the manual block: first band */
#define MI3_ISP_SHARPNESS_STRENGTH_N 6   /* one byte per band */
#define MI3_ISP_SHARPNESS_STRENGTH_MAX 127

/* Wide dynamic range (Get/SetWdr). */
#define MI3_ISP_WDR_SIZE 1912
#define MI3_ISP_WDR_MANUAL_OFF 1800
#define MI3_ISP_WDR_STRENGTH_OFF 34 /* within the manual block: strength, 0..255 */
#define MI3_ISP_WDR_AUTO_OFF 8
#define MI3_ISP_WDR_ENTRY_SIZE 112

/* Sharpness's 16 per-gain auto entries, each laid out as the manual block. */
#define MI3_ISP_SHARPNESS_AUTO_OFF 8
#define MI3_ISP_SHARPNESS_AUTO_N 16
#define MI3_ISP_SHARPNESS_ENTRY_SIZE 368

/*
 * Brightness and contrast (Get/SetBrightness, Get/SetContrast): one 32-bit
 * level, 0..100, in each of 16 per-gain auto entries, then the manual level.
 */
#define MI3_ISP_LEVEL_SIZE 76
#define MI3_ISP_LEVEL_AUTO_OFF 8
#define MI3_ISP_LEVEL_AUTO_N 16
#define MI3_ISP_LEVEL_ENTRY_SIZE 4
#define MI3_ISP_LEVEL_MAX 100

/*
 * Saturation (Get/SetSaturation): 16 per-gain auto entries of 24 bytes, then
 * the manual entry. The overall strength, 0..127, leads each entry.
 */
#define MI3_ISP_SATURATION_SIZE 416
#define MI3_ISP_SATURATION_AUTO_OFF 8
#define MI3_ISP_SATURATION_AUTO_N 16
#define MI3_ISP_SATURATION_ENTRY_SIZE 24
#define MI3_ISP_SATURATION_ALLSTR_OFF 0
#define MI3_ISP_SATURATION_ALLSTR_MAX 127

/*
 * AE exposure strategy, extended form (Get/SetStrategyEx). A bright-tone and a
 * dark-tone set of 16 points each; every table is 32-bit. The thresholds
 * are 8-bit luma, the targets 8-bit luma times ten, and the offsets the AE's
 * own 10-bit luma (an offset of 100 moves the AE's average about 100).
 */
#define MI3_ISP_AE_STRATEGY_EX_SIZE 660
#define MI3_ISP_AE_STRATEGY_EX_ENABLE_OFF 0
#define MI3_ISP_AE_STRATEGY_EX_MODE_OFF 4     /* 0 count mode, 1 target mode */
#define MI3_ISP_AE_STRATEGY_EX_PRIORITY_OFF 8 /* 0 bright tone, 1 dark tone, 2 HDR auto */
#define MI3_ISP_AE_STRATEGY_EX_BT_NUM_OFF 12  /* 16-bit */
#define MI3_ISP_AE_STRATEGY_EX_BT_BV_OFF 16
#define MI3_ISP_AE_STRATEGY_EX_BT_THDY_OFF 80
#define MI3_ISP_AE_STRATEGY_EX_BT_PERCENT_OFF 144
#define MI3_ISP_AE_STRATEGY_EX_BT_TARGET_OFF 208
#define MI3_ISP_AE_STRATEGY_EX_BT_OFFSET_DOWN_OFF 272
#define MI3_ISP_AE_STRATEGY_EX_DT_NUM_OFF 336 /* 16-bit */
#define MI3_ISP_AE_STRATEGY_EX_DT_BV_OFF 340
#define MI3_ISP_AE_STRATEGY_EX_DT_THDY_OFF 404
#define MI3_ISP_AE_STRATEGY_EX_DT_PERCENT_OFF 468
#define MI3_ISP_AE_STRATEGY_EX_DT_TARGET_OFF 532
#define MI3_ISP_AE_STRATEGY_EX_DT_OFFSET_UP_OFF 596
#define MI3_ISP_AE_STRATEGY_EX_N 16

/*
 * White balance (Get/SetAttr of the AWB): the state, the mode (0 auto,
 * 1 manual gains, 2 manual colour temperature), the four manual gains at 1024
 * per unit, then the auto parameters.
 */
#define MI3_ISP_AWB_ATTR_SIZE 1464
#define MI3_ISP_AWB_ATTR_MODE_OFF 4
#define MI3_ISP_AWB_ATTR_RGAIN_OFF 8 /* 16-bit each: R, Gr, Gb, B */
#define MI3_ISP_AWB_ATTR_GRGAIN_OFF 10
#define MI3_ISP_AWB_ATTR_GBGAIN_OFF 12
#define MI3_ISP_AWB_ATTR_BGAIN_OFF 14
/*
 * The largest manual gain the 1230 library takes: 8191. The vendor header says
 * [0, 0x2000], but a gain of 8192 is dropped whole -- the call returns success
 * and the AWB stays as it was, mode and the other gains included (measured on
 * an SSC378DE); the vendor IQ tool's range is 0..8191.
 */
#define MI3_ISP_AWB_GAIN_MAX 8191

#endif /* MI3_ISP_H */
