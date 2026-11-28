/*
 * Copyright (c) 2025 The FreeBSD Foundation
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef	_LINUXKPI_LINUX_STRING_HELPERS_H_
#define	_LINUXKPI_LINUX_STRING_HELPERS_H_

#include <linux/string_choices.h>
#include <linux/kernel.h>
#include <linux/string.h>

enum string_size_units {
	STRING_UNITS_10,
	STRING_UNITS_2,
	STRING_UNITS_MASK	= 0x01,
};

static inline int
string_get_size(uint64_t size, uint64_t blk, const enum string_size_units unit,
	char *buf, int bufsz)
{
	static const char * const sizestr_units_10[]
		= { "B", "kB",  "MB",  "GB",  "TB",  "PB",  "EB",  "ZB",  "YB" };
	static const char * const sizestr_units_2[]
		= { "B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB", "ZiB", "YiB" };

	const char * const *sizestr_units;
	uint64_t base, value, mod;
	int index = 0;
	int len;

	if ((bufsz<=0) || (buf==NULL))
		return (0);

	if (4 > bufsz) {
		*(buf + 0) = '\0';
		return (0);
	}

	if (unit == STRING_UNITS_10) {
		sizestr_units = sizestr_units_10;
		base = 1000;
	} else if (unit == STRING_UNITS_2) {
		sizestr_units = sizestr_units_2;
		base = 1024;
	} else {
		blk = size = 0;
		sizestr_units = sizestr_units_10;
		base = 1000;
	}

	value = size * blk;
	mod = 0;
	while( base <= value ) {
		mod = value % base;
		value /= base;
		index++;
	}

	len = snprintf(buf, bufsz, "%ju", (uintmax_t)value);
	bufsz -= len;

	if ((len<3) && (index>0)) {
		int remain = 3 - len;

		snprintf(&buf[len++], bufsz--, ".");

		mod = (mod * 1000) / base;
		for (uint64_t u=100; (remain>0) && (bufsz>0); remain--, u/=10)	{
			snprintf(&buf[len++], bufsz--, "%ju", (uintmax_t)(mod/u));
			mod %= u;
		}
	}

	return (len + snprintf(&buf[len], bufsz, " %s", sizestr_units[index]));
}

#endif
