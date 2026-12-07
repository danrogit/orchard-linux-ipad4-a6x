/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2026 Danro / danrogit */
#ifndef SIMPLEDRM_NEON_H
#define SIMPLEDRM_NEON_H

#include <linux/types.h>

/*
 * Turn the w x h upright tile at src (XRGB8888, src_pitch bytes a line; w and
 * h multiples of 4) into the scanout, each pixel a zoom x zoom block (zoom 1
 * or 2).  Upright pixel (i, j) lands at dst + i * x_step + col * zoom, with
 * col = reverse ? h - 1 - j : j; its further zoomed rows are dst_pitch
 * pixels apart.  Between kernel_neon_begin() and kernel_neon_end().
 */
void simpledrm_neon_turn(u32 *dst, int dst_pitch, int x_step,
			 const u8 *src, unsigned int src_pitch,
			 unsigned int w, unsigned int h, unsigned int zoom,
			 int reverse);

#endif
