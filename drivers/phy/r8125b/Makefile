# SPDX-License-Identifier: GPL-2.0-only
################################################################################
#
# r8125 is the Linux device driver released for Realtek 2.5Gigabit Ethernet
# controllers with PCI-Express interface.
#
# Copyright(c) 2022 Realtek Semiconductor Corp. All rights reserved.
#
# This program is free software; you can redistribute it and/or modify it
# under the terms of the GNU General Public License as published by the Free
# Software Foundation; either version 2 of the License, or (at your option)
# any later version.
#
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
# more details.
#
# You should have received a copy of the GNU General Public License along with
# this program; if not, see <http://www.gnu.org/licenses/>.
#
# Author:
# Realtek NIC software team <nicfae@realtek.com>
# No. 2, Innovation Road II, Hsinchu Science Park, Hsinchu 300, Taiwan
#
################################################################################

################################################################################
#  This product is covered by one or more of the following patents:
#  US6,570,884, US6,115,776, and US6,327,625.
################################################################################

# EXTRA_CFLAGS += -DCONFIG_SOC_LAN
# EXTRA_CFLAGS += -DCONFIG_DOWN_SPEED_100
# EXTRA_CFLAGS += -DCONFIG_ASPM
# EXTRA_CFLAGS += -DENABLE_S5WOL
# EXTRA_CFLAGS += -DENABLE_EEE
# EXTRA_CFLAGS += -DENABLE_S0_MAGIC_PACKET
# EXTRA_CFLAGS += -DENABLE_MULTIPLE_TX_QUEUE
# EXTRA_CFLAGS += -DENABLE_PTP_MASTER_MODE
# EXTRA_CFLAGS += -DDISABLE_PM_SUPPORT
# EXTRA_CFLAGS += -DDISABLE_MULTI_MSIX_VECTOR
# EXTRA_CFLAGS += -DENABLE_DOUBLE_VLAN
# EXTRA_CFLAGS += -DENABLE_PAGE_REUSE
# EXTRA_CFLAGS += -DENABLE_RX_PACKET_FRAGMENT

ifneq ($(CONFIG_REALTEK_8125B_PCIE_PHY),)
	obj-m := r8125.o
	r8125-objs := r8125_n.o rtl_eeprom.o rtltool.o
	EXTRA_CFLAGS += -DENABLE_S5WOL -DENABLE_S5_KEEP_CURR_MAC -DENABLE_TX_NO_CLOSE -DCONFIG_R8125_NAPI -DCONFIG_R8125_VLAN
endif

ifeq ($(CONFIG_R8125_ENABLE_REALWOW_SUPPORT), y)
	r8125-objs += r8125_realwow.o
	EXTRA_CFLAGS += -DENABLE_REALWOW_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_DASH_SUPPORT), y)
	r8125-objs += r8125_dash.o
	EXTRA_CFLAGS += -DENABLE_DASH_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_DASH_PRINTER_SUPPORT), y)
	r8125-objs += r8125_dash.o
	EXTRA_CFLAGS += -DENABLE_DASH_SUPPORT -DENABLE_DASH_PRINTER_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_RSS_SUPPORT), y)
	r8125-objs += r8125_rss.o
	EXTRA_CFLAGS += -DENABLE_RSS_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_PTP_SUPPORT), y)
	r8125-objs += r8125_ptp.o
	EXTRA_CFLAGS += -DENABLE_PTP_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_LIB_SUPPORT), y)
	r8125-objs += r8125_lib.o
	EXTRA_CFLAGS += -DENABLE_LIB_SUPPORT
endif

ifeq ($(CONFIG_R8125_ENABLE_USE_FIRMWARE_FILE), y)
	r8125-objs += r8125_firmware.o
	EXTRA_CFLAGS += -DENABLE_USE_FIRMWARE_FILE
endif