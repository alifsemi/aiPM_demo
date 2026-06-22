/* Copyright (C) 2025 Alif Semiconductor - All Rights Reserved.
 * Use, distribution and modification of this code is permitted under the
 * terms stated in the Alif Semiconductor Software License Agreement
 *
 * You should have received a copy of the Alif Semiconductor Software
 * License Agreement with this file. If not, please write to:
 * contact@alifsemi.com, or visit: https://alifsemi.com/license
 */

/* This application demonstrates the communication and control of a device
 * allowing to remotely control an LED, and to transmit the state of a button.
 */

// NOTE:
// 		- HE(TCM->S2RAM; MRAM->SOFT_OFF), HP(TCM/MRAM->SOFT_OFF only).
//		- Use HP core for OFF profile or STOP1-5 modes...

// For HE (MRAM): (LPUART) : prj.conf => {CONFIG_RTSS_HE=y, CONFIG_RTSS_HP=n}
// $ west build -p always -b alif_e7_dk/ae722f80f55d5xx/rtss_he . -DCMAKE_BUILD_TYPE=Debug -d build_e7 -DDTC_OVERLAY_FILE=app.overlay
// $ west build -p always -b alif_e8_dk/ae822fa0e5597xx0/rtss_he . -DCMAKE_BUILD_TYPE=Debug -d build_e8 -DDTC_OVERLAY_FILE=app.overlay

// HE (TCM with retention) : prj.conf => {CONFIG_RTSS_HE=y, CONFIG_RTSS_HP=n}
// $ west build -p auto -b alif_b1_dk/ab1c1f4m51820ph0/rtss_he . -DCMAKE_BUILD_TYPE=Debug -d build_b1_tcm -DCONFIG_FLASH_BASE_ADDRESS=0x0 -DCONFIG_FLASH_LOAD_OFFSET=0x0 -DCONFIG_FLASH_SIZE=256

// DK-E8: LPUART P7_6 = RX, P7_7 = TX. J11-8, 10
// DK-E7: LPUART P7_6 = RX, P7_7 = TX. J15-8, 10

// For HP (TCM): (U4) : prj.conf => {CONFIG_RTSS_HE=n, CONFIG_RTSS_HP=y}
// $ west build -p auto -b alif_e8_dk/ae822fa0e5597xx0/rtss_hp . -DCONFIG_FLASH_BASE_ADDRESS=0x0 -DCONFIG_FLASH_LOAD_OFFSET=0x0 -DCONFIG_FLASH_SIZE=256
// $ west build -p auto -b alif_e7_dk/ae722f80f55d5xx/rtss_hp . -DCMAKE_BUILD_TYPE=Debug -d build_e7_tcm -DCONFIG_FLASH_BASE_ADDRESS=0x0 -DCONFIG_FLASH_LOAD_OFFSET=0x0 -DCONFIG_FLASH_SIZE=256

// UART:
// HE = (LPUART)
// HP = (UART4)

// For STANDBY or STOP modes:
// - edit alif_b1_pm.dtsi, 
// - set the &standby_s2ram node to "okay"
// - set the &stop_s2ram node to "okay"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zephyr/device.h>
#include <zephyr/init.h>
#include <zephyr/drivers/counter.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/pm/pm.h>
#include <zephyr/pm/policy.h>
#include <zephyr/sys/poweroff.h>
#include <cmsis_core.h>
#include <soc.h>
#include <se_service.h>
#include <es0_power_manager.h>

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>


/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   100

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static int app_pre_kernel_init(void)
{

	pm_policy_state_lock_get(PM_STATE_SOFT_OFF, PM_ALL_SUBSTATES);
	pm_policy_state_lock_get(PM_STATE_SUSPEND_TO_RAM, PM_ALL_SUBSTATES);

	return 0;
}
SYS_INIT(app_pre_kernel_init, PRE_KERNEL_1, 39);

#if defined(CONFIG_GPIO)

int app_set_hfrc_params(void)
{
	run_profile_t runp;
	int ret;

	runp.power_domains = PD_SSE700_AON_MASK ;
	runp.dcdc_voltage  = 775;
	runp.dcdc_mode     = DCDC_MODE_PFM_FORCED;
	runp.aon_clk_src   = CLK_SRC_LFXO;
	runp.run_clk_src   = CLK_SRC_HFRC;
	runp.scaled_clk_freq = SCALED_FREQ_RC_ACTIVE_0_6_MHZ;
	runp.vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8;
	runp.ip_clock_gating = 0;
	runp.phy_pwr_gating = 0;
	runp.cpu_clk_freq  = CLOCK_FREQUENCY_76_8_RC_MHZ;
	runp.memory_blocks =  SERAM_MASK;

	ret = se_service_set_run_cfg(&runp);
	__ASSERT(ret == 0, "SE: set_run_cfg failed = %d", ret);
	

	return ret;
}
SYS_INIT(app_set_hfrc_params, PRE_KERNEL_1, 46);
#endif

/* Macros */
LOG_MODULE_REGISTER(main, LOG_LEVEL_DBG);

int main(void)
{
	#if defined (CONFIG_GPIO)
	
	int ret;
	bool led_state = true;

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	while (1) {
		ret = gpio_pin_toggle_dt(&led);
		if (ret < 0) {
			return 0;
		}

		led_state = !led_state;
		printf("LED state: %s\n", led_state ? "ON" : "OFF");
		k_msleep(SLEEP_TIME_MS);
	}
	
	#else
	printk("PM_SHELL test app boot\n");

	while (1) {
		/*  Sleep Long period */
		k_sleep(K_MSEC(1000000));

	}
	#endif
	return 0;
}
