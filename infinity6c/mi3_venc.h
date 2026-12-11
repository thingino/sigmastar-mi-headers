/*
 * mi3_venc.h -- the video encoder (VENC) module: H.264, H.265 and JPEG
 * channels, their rate control, and the packets an encoded frame comes in.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 the sigmastar-mi-headers authors
 */

#ifndef MI3_VENC_H
#define MI3_VENC_H

#include <stdint.h>

#include "mi3_common.h"

/* Encoder devices: one serves H.264 and H.265, the other JPEG and MJPEG. */
#define MI3_VENC_DEV_H26X 0
#define MI3_VENC_DEV_JPEG 8

/* Codec of a channel. */
typedef enum {
    MI3_VENC_MODTYPE_H264E = 2,
    MI3_VENC_MODTYPE_H265E = 3,
    MI3_VENC_MODTYPE_JPEGE = 4,
} mi3_venc_type_t;

/* How a channel takes its input frames. */
typedef enum {
    MI3_VENC_INPUT_MODE_RING_UNIFIED_DMA = 4,
} mi3_venc_src_mode_t;

/*
 * Rate-control modes, as the shipped Infinity6C encoder driver numbers them:
 * H.264 1 to 6, JPEG 7 to 9, H.265 10 to 14. An earlier release of the
 * vendor's interface used other numbers, so never take these values from a
 * different release. The rc_mode field of mi3_venc_rc_t holds one of them.
 */
typedef enum {
    MI3_VENC_RC_MODE_H264CBR = 1,
    MI3_VENC_RC_MODE_H264VBR = 2,
    MI3_VENC_RC_MODE_H264FIXQP = 5,
    MI3_VENC_RC_MODE_H264AVBR = 6,
    MI3_VENC_RC_MODE_MJPEGCBR = 7,
    MI3_VENC_RC_MODE_MJPEGFIXQP = 9,
    MI3_VENC_RC_MODE_H265CBR = 10,
    MI3_VENC_RC_MODE_H265VBR = 11,
    MI3_VENC_RC_MODE_H265FIXQP = 13,
    MI3_VENC_RC_MODE_H265AVBR = 14,
} mi3_venc_rc_mode_t;

/* H.264 NAL unit types a packet may carry. */
typedef enum {
    MI3_VENC_H264E_NALU_PSLICE = 1,
    MI3_VENC_H264E_NALU_ISLICE = 5,
    MI3_VENC_H264E_NALU_SEI = 6,
    MI3_VENC_H264E_NALU_SPS = 7,
    MI3_VENC_H264E_NALU_PPS = 8,
    MI3_VENC_H264E_NALU_IPSLICE = 9,
} mi3_venc_h264_nal_t;

/* JPEG packet kind. An enumeration in MI; holds MI's value. */
typedef uint32_t mi3_venc_jpeg_pack_t;

/* H.265 NAL unit types a packet may carry. */
typedef enum {
    MI3_VENC_H265E_NALU_PSLICE = 1,
    MI3_VENC_H265E_NALU_ISLICE = 19,
    MI3_VENC_H265E_NALU_VPS = 32,
    MI3_VENC_H265E_NALU_SPS = 33,
    MI3_VENC_H265E_NALU_PPS = 34,
    MI3_VENC_H265E_NALU_SEI = 39,
} mi3_venc_h265_nal_t;

/* Codec settings shared by H.264 and H.265 channels. */
typedef struct {
    uint32_t max_pic_width;
    uint32_t max_pic_height;
    uint32_t buf_size;
    uint32_t profile;
    uint8_t by_frame; /* flag: hand out whole frames */
    uint32_t pic_width;
    uint32_t pic_height;
    uint32_t b_frame_num;
    uint32_t ref_num;
} mi3_venc_h26x_attr_t;

/* Codec settings of a JPEG or MJPEG channel. */
typedef struct {
    uint32_t max_pic_width;
    uint32_t max_pic_height;
    uint32_t buf_size;
    uint8_t by_frame; /* flag: hand out whole frames */
    uint32_t pic_width;
    uint32_t pic_height;
    uint8_t support_dcf; /* flag */
    uint32_t restart_maker_per_row_cnt;
} mi3_venc_jpeg_attr_t;

/* Codec and its settings; the union member follows type. */
typedef struct {
    mi3_venc_type_t type;
    union {
        mi3_venc_h26x_attr_t attr_h264e;
        mi3_venc_jpeg_attr_t attr_jpeg;
        mi3_venc_h26x_attr_t attr_h265e;
    };
} mi3_venc_attr_t;

/* Constant bit rate. */
typedef struct {
    uint32_t gop;
    uint32_t stat_time;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
    uint32_t bit_rate;
    uint32_t fluctuate_level;
} mi3_venc_rc_cbr_t;

/* Variable bit rate, and its adaptive form. */
typedef struct {
    uint32_t gop;
    uint32_t stat_time;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
    uint32_t max_bit_rate;
    uint32_t max_qp;
    uint32_t min_qp;
} mi3_venc_rc_vbr_t;

/* Fixed quantiser. */
typedef struct {
    uint32_t gop;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
    uint32_t i_qp;
    uint32_t p_qp;
} mi3_venc_rc_fixqp_t;

/* Average bit rate. */
typedef struct {
    uint32_t gop;
    uint32_t stat_time;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
    uint32_t avg_bit_rate;
    uint32_t max_bit_rate;
} mi3_venc_rc_abr_t;

/* MJPEG constant bit rate. */
typedef struct {
    uint32_t bit_rate;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
} mi3_venc_rc_jpeg_cbr_t;

/* MJPEG variable bit rate. */
typedef struct {
    uint32_t max_bit_rate;
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
} mi3_venc_rc_jpeg_vbr_t;

/* MJPEG fixed quality. */
typedef struct {
    uint32_t src_frm_rate_num;
    uint32_t src_frm_rate_den;
    uint32_t qfactor;
} mi3_venc_rc_jpeg_fixqp_t;

/* Rate control; the union member follows rc_mode (a mi3_venc_rc_mode_t). */
typedef struct {
    int32_t rc_mode;
    union {
        mi3_venc_rc_cbr_t attr_h264_cbr;
        mi3_venc_rc_vbr_t attr_h264_vbr;
        mi3_venc_rc_fixqp_t attr_h264_fix_qp;
        mi3_venc_rc_abr_t attr_h264_abr;
        mi3_venc_rc_vbr_t attr_h264_avbr;
        mi3_venc_rc_jpeg_cbr_t attr_mjpeg_cbr;
        mi3_venc_rc_jpeg_vbr_t attr_mjpeg_vbr;
        mi3_venc_rc_jpeg_fixqp_t attr_mjpeg_fix_qp;
        mi3_venc_rc_cbr_t attr_h265_cbr;
        mi3_venc_rc_vbr_t attr_h265_vbr;
        mi3_venc_rc_fixqp_t attr_h265_fix_qp;
        mi3_venc_rc_vbr_t attr_h265_avbr;
    };
    void *rc_attr; /* extra rate-control settings, or NULL */
} mi3_venc_rc_t;

/* Everything a channel is created with. */
typedef struct {
    mi3_venc_attr_t ve_attr;
    mi3_venc_rc_t rc_attr;
} mi3_venc_chn_attr_t;

/* Largest frame an encoder device will be given. */
typedef struct {
    uint32_t max_width;
    uint32_t max_height;
} mi3_venc_dev_init_t;

/* JPEG quality and quantisation tables. */
typedef struct {
    uint32_t qfactor;
    uint8_t y_qt[64];
    uint8_t cb_cr_qt[64];
    uint32_t mcu_per_ecs;
} mi3_venc_jpeg_param_t;

/* Kind of payload in a packet; the member follows the channel's codec. */
typedef union {
    mi3_venc_h264_nal_t h264e_type;
    mi3_venc_jpeg_pack_t jpege_type;
    mi3_venc_h265_nal_t h265e_type;
} mi3_venc_data_type_t;

/* One NAL unit or JPEG part inside a packet. */
typedef struct {
    mi3_venc_data_type_t pack_type;
    uint32_t pack_offset;
    uint32_t pack_length;
    uint32_t slice_id;
} mi3_venc_pack_slice_t;

/* One packet of encoded data. */
typedef struct {
    uint64_t phy_addr; /* physical address */
    uint8_t *addr;     /* mapped address */
    uint32_t len;
    uint64_t pts;
    uint8_t frame_end; /* flag: last packet of the frame */
    mi3_venc_data_type_t data_type;
    uint32_t offset; /* where the payload starts in addr */
    uint32_t data_num;
    uint8_t frame_qp;
    int32_t poc_num;
    uint32_t gradient;
    mi3_venc_pack_slice_t info[8];
} mi3_venc_pack_t;

/* Channel status: frames and bytes waiting. */
typedef struct {
    uint32_t left_pics;
    uint32_t left_stream_bytes;
    uint32_t left_stream_frames;
    uint32_t left_stream_millisec;
    uint32_t cur_packs;
    uint32_t left_recv_pics;
    uint32_t left_enc_pics;
    uint32_t frm_rate_num;
    uint32_t frm_rate_den;
    uint32_t bit_rate;
} mi3_venc_chn_stat_t;

/* H.264 frame statistics. */
typedef struct {
    uint32_t pic_bytes_num;
    uint32_t p_skip_mb_num;
    uint32_t ipcm_mb_num;
    uint32_t inter16x8_mb_num;
    uint32_t inter16x16_mb_num;
    uint32_t inter8x16_mb_num;
    uint32_t inter8x8_mb_num;
    uint32_t intra16_mb_num;
    uint32_t intra8_mb_num;
    uint32_t intra4_mb_num;
    uint32_t ref_slice_type;
    uint32_t ref_type;
    uint32_t update_attr_cnt;
    uint32_t start_qp;
} mi3_venc_h264_stream_info_t;

/* JPEG frame statistics. */
typedef struct {
    uint32_t pic_bytes_num;
    uint32_t update_attr_cnt;
    uint32_t qfactor;
} mi3_venc_jpeg_stream_info_t;

/* H.265 frame statistics. */
typedef struct {
    uint32_t pic_bytes_num;
    uint32_t inter64x64_cu_num;
    uint32_t inter32x32_cu_num;
    uint32_t inter16x16_cu_num;
    uint32_t inter8x8_cu_num;
    uint32_t intra32x32_cu_num;
    uint32_t intra16x16_cu_num;
    uint32_t intra8x8_cu_num;
    uint32_t intra4x4_cu_num;
    uint32_t ref_type;
    uint32_t update_attr_cnt;
    uint32_t start_qp;
} mi3_venc_h265_stream_info_t;

/*
 * One encoded frame: the caller points pack at room for pack_count packets
 * before the call, and hands the same structure back to release it.
 */
typedef struct {
    mi3_venc_pack_t *pack;
    uint32_t pack_count;
    uint32_t seq;
    uint32_t mi_sys; /* the library's own handle: leave it as filled */
    union {
        mi3_venc_h264_stream_info_t h264_info;
        mi3_venc_jpeg_stream_info_t jpeg_info;
        mi3_venc_h265_stream_info_t h265_info;
    };
} mi3_venc_stream_t;

/* What the encoder does with a frame over its size threshold. */
typedef enum {
    MI3_VENC_SUPERFRM_NONE = 0,
    MI3_VENC_SUPERFRM_DISCARD = 1,
    MI3_VENC_SUPERFRM_REENCODE = 2,
} mi3_venc_super_frm_mode_t;

/*
 * Whether rate control favours the bit rate or the per-frame size limits.
 * MI_VENC_SetRcPriority and MI_VENC_GetRcPriority take a pointer to it.
 */
typedef enum {
    MI3_VENC_RC_PRIORITY_BITRATE_FIRST = 1,
    MI3_VENC_RC_PRIORITY_FRAMEBITS_FIRST = 2,
} mi3_venc_rc_priority_t;

/* Fine rate-control limits for H.264 and H.265 CBR. */
typedef struct {
    uint32_t max_qp;
    uint32_t min_qp;
    int32_t ip_qp_delta;
    uint32_t max_i_qp;
    uint32_t min_i_qp;
    uint32_t max_ip_prop;
    uint32_t max_i_size;
    uint32_t max_p_size;
} mi3_venc_rc_param_cbr_t;

/* Fine rate-control limits for H.264 and H.265 VBR. */
typedef struct {
    int32_t ip_qp_delta;
    int32_t change_pos;
    uint32_t max_i_qp;
    uint32_t min_i_qp;
    uint32_t max_ip_prop;
    uint32_t max_i_size;
    uint32_t max_p_size;
} mi3_venc_rc_param_vbr_t;

/* Fine rate-control limits for H.264 and H.265 AVBR. min_i_qp comes before max_i_qp here. */
typedef struct {
    int32_t ip_qp_delta;
    int32_t change_pos;
    uint32_t min_i_qp;
    uint32_t max_ip_prop;
    uint32_t max_i_qp;
    uint32_t max_i_size;
    uint32_t max_p_size;
    uint32_t min_still_percent;
    uint32_t max_still_qp;
    uint32_t motion_sensitivity;
} mi3_venc_rc_param_avbr_t;

/*
 * The argument of MI_VENC_GetRcParam and MI_VENC_SetRcParam. The union member
 * that applies follows the channel's rc_mode. rc_param is a pointer in MI,
 * reserved: carried as a uint32_t (the same four bytes on the target) and
 * written 0.
 */
typedef struct {
    uint32_t thrd_i[1];
    uint32_t thrd_p[1];
    uint32_t row_qp_delta;
    union {
        mi3_venc_rc_param_cbr_t param_h264_cbr;
        mi3_venc_rc_param_vbr_t param_h264_vbr;
        mi3_venc_rc_param_avbr_t param_h264_avbr;
        mi3_venc_rc_param_cbr_t param_h265_cbr;
        mi3_venc_rc_param_vbr_t param_h265_vbr;
        mi3_venc_rc_param_avbr_t param_h265_avbr;
    };
    uint32_t rc_param;
} mi3_venc_rc_param_t;

/* The argument of MI_VENC_GetSuperFrameCfg and MI_VENC_SetSuperFrameCfg. */
typedef struct {
    uint32_t super_frm_mode;       /* mi3_venc_super_frm_mode_t */
    uint32_t super_i_frm_bits_thr; /* thresholds in bits */
    uint32_t super_p_frm_bits_thr;
    uint32_t super_b_frm_bits_thr;
} mi3_venc_super_frame_cfg_t;

#endif /* MI3_VENC_H */
