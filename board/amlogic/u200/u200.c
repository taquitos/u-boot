// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2016 BayLibre, SAS
 * Author: Neil Armstrong <narmstrong@baylibre.com>
 */

#include <command.h>
#include <console.h>
#include <dm.h>
#include <env.h>
#include <init.h>
#include <net.h>
#include <usb.h>
#include <video.h>
#include <asm/io.h>
#include <asm/arch/axg.h>
#include <asm/arch/sm.h>
#include <asm/arch/eth.h>
#include <asm/arch/mem.h>

int misc_init_r(void)
{
	meson_generate_serial_ethaddr();

	return 0;
}

static int do_checkverbose(struct cmd_tbl *cmdtp, int flag, int argc,
			   char *const argv[])
{
	int mode = 0;

	if (CONFIG_IS_ENABLED(USB_KEYBOARD))
		mode = usb_kbd_check_verbose_key(500);

	if (mode > 0) {
		env_set("verbose_boot", "1");
		env_set("stdout", "vidconsole,serial");
		env_set("stderr", "vidconsole,serial");
		console_clear();
		if (mode == 1) {
			env_set("bootdelay", "0");
			printf("Verbose boot enabled (Shift/V held) - Apple splash disabled.\n");
		} else {
			env_set("bootdelay", "3");
			printf("Verbose/rescue boot enabled (Esc/Space pressed) - Apple splash disabled.\n");
		}
	} else {
		env_set("verbose_boot", "0");
		video_show_logo();
	}

	return 0;
}

U_BOOT_CMD(
	checkverbose, 1, 0, do_checkverbose,
	"check USB keyboard for verbose boot key or display centered splash logo",
	""
);
