// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2026 Danro / danrogit
/*
 * simpledrm's turned (and zoomed) copy with NEON.
 *
 * Four upright rows of four XRGB8888 pixels are loaded, transposed in
 * registers (VTRN), and stored as four runs of scanout rows.  At zoom 2 each
 * transposed vector is doubled horizontally with VZIP and stored to two
 * scanout rows, so the 2x2 enlargement costs no extra pass.  The stores go
 * straight to the scanout (a cached mapping, cleaned by the caller), in
 * ascending addresses along each scanout row.
 *
 * Based on the 4x4 transpose of OrchardLinux/linux#163 (iPad 3), extended to
 * fuse the zoom and both turns, and to write the scanout directly.
 *
 * Only the compiler's arm_neon.h here: its stdint.h and the kernel's types do
 * not mix, as in crypto/aegis128-neon-inner.c.  uint32_t is u32 on ARM.
 * Built with CC_FLAGS_FPU; call between kernel_neon_begin() and
 * kernel_neon_end().
 */

#include <arm_neon.h>

void simpledrm_neon_turn(uint32_t *dst, int dst_pitch, int x_step,
			 const uint8_t *src, unsigned int src_pitch,
			 unsigned int w, unsigned int h, unsigned int zoom,
			 int reverse);

static inline __attribute__((always_inline)) void
turn_block(uint32_t *dst, int dst_pitch, int x_step, const uint8_t *src,
	   unsigned int src_pitch, unsigned int w, unsigned int h,
	   const unsigned int z, const int reverse)
{
	unsigned int bx, q, i, nq = h / 4;

	for (bx = 0; bx < w; bx += 4) {
		/* the four scanout row groups of upright columns bx..bx+3 */
		uint32_t *o0 = dst + (int)bx * x_step;
		const uint8_t *s = src + bx * 4;

		for (q = 0; q < nq; q++) {
			/* scanout order along the row: block q, ascending */
			unsigned int by = reverse ? h - 4 - 4 * q : 4 * q;
			const uint8_t *r = s + by * src_pitch;
			uint32x4_t a, b, c, d, col[4];
			uint32x4x2_t ab, cd;
			uint32_t *o = o0 + q * 4 * z;

			if (reverse) {
				/* bottom up: lane order is then the scanout's */
				a = vld1q_u32((const uint32_t *)(r + 3 * src_pitch));
				b = vld1q_u32((const uint32_t *)(r + 2 * src_pitch));
				c = vld1q_u32((const uint32_t *)(r + src_pitch));
				d = vld1q_u32((const uint32_t *)r);
			} else {
				a = vld1q_u32((const uint32_t *)r);
				b = vld1q_u32((const uint32_t *)(r + src_pitch));
				c = vld1q_u32((const uint32_t *)(r + 2 * src_pitch));
				d = vld1q_u32((const uint32_t *)(r + 3 * src_pitch));
			}
			ab = vtrnq_u32(a, b);
			cd = vtrnq_u32(c, d);
			col[0] = vcombine_u32(vget_low_u32(ab.val[0]), vget_low_u32(cd.val[0]));
			col[1] = vcombine_u32(vget_low_u32(ab.val[1]), vget_low_u32(cd.val[1]));
			col[2] = vcombine_u32(vget_high_u32(ab.val[0]), vget_high_u32(cd.val[0]));
			col[3] = vcombine_u32(vget_high_u32(ab.val[1]), vget_high_u32(cd.val[1]));

			for (i = 0; i < 4; i++, o += x_step) {
				if (z == 1) {
					vst1q_u32(o, col[i]);
				} else {
					uint32x4x2_t zz = vzipq_u32(col[i], col[i]);

					vst1q_u32(o, zz.val[0]);
					vst1q_u32(o + 4, zz.val[1]);
					vst1q_u32(o + dst_pitch, zz.val[0]);
					vst1q_u32(o + dst_pitch + 4, zz.val[1]);
				}
			}
		}
	}
}

/*
 * Turn the w x h upright tile at SRC (XRGB8888, SRC_PITCH bytes a line; w and
 * h multiples of 4) into the scanout.  Upright pixel (i, j) of the tile is a
 * ZOOM x ZOOM block whose top left scanout pixel is
 *	dst + i * x_step + col * zoom,	col = reverse ? h - 1 - j : j
 * and whose further rows are dst_pitch pixels apart.  DST_PITCH and X_STEP
 * count pixels; X_STEP is negative for a turn of 270 degrees.
 */
void simpledrm_neon_turn(uint32_t *dst, int dst_pitch, int x_step,
			 const uint8_t *src, unsigned int src_pitch,
			 unsigned int w, unsigned int h, unsigned int zoom,
			 int reverse)
{
	if (zoom == 2) {
		if (reverse)
			turn_block(dst, dst_pitch, x_step, src, src_pitch, w, h, 2, 1);
		else
			turn_block(dst, dst_pitch, x_step, src, src_pitch, w, h, 2, 0);
	} else {
		if (reverse)
			turn_block(dst, dst_pitch, x_step, src, src_pitch, w, h, 1, 1);
		else
			turn_block(dst, dst_pitch, x_step, src, src_pitch, w, h, 1, 0);
	}
}
