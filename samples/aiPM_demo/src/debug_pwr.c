/* Copyright (C) 2025 Alif Semiconductor - All Rights Reserved.
 * Use, distribution and modification of this code is permitted under the
 * terms stated in the Alif Semiconductor Software License Agreement
 *
 * You should have received a copy of the Alif Semiconductor Software
 * License Agreement with this file. If not, please write to:
 * contact@alifsemi.com, or visit: https://alifsemi.com/license
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/shell/shell.h>
#include <stdio.h>
#include <stdint.h>
#include <cmsis_compiler.h>
#include <soc.h>

#include "debug_pwr.h"

LOG_MODULE_REGISTER(debug_pwr);

void debug_pwr_print(const struct shell *shell) {
    uint32_t reg_data;

    /* power domains list */
    shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "=== DBG Power Domains: ===\n");
    reg_data = *((volatile uint32_t *)0x1A60A004);// VBATSEC PWR_CTRL
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD0=AON_STOP\n");
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD1=%u\n",                  (reg_data & 1U));
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD2=AON_STBY\n");
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD3=%u\n",                  (*((volatile uint32_t *)0x1A601008) & 15U) > 0 ? 1 : 0); // PPU-HE
#if !(defined(CONFIG_ENSEMBLE_GEN2) || defined(CONFIG_SOC_SERIES_E1C))
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD4=%u\n",                  (*((volatile uint32_t *)0x1A605058) & 0xFFFU) > 1 ? 1 : 0);
#endif
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tSRAM0=%u\n",                (reg_data >> 8) & 1U ? 0 : 1);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tSRAM1=%u\n",                (reg_data >> 12) & 1U ? 0 : 1);
    reg_data = (reg_data >> 16) & 3U;
    if ((reg_data == 0) || (reg_data == 3)) reg_data = 1;
    else reg_data = 0;
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tMRAM=%u\n",                 reg_data);
    /* insert a delay to let PD6 idle before getting the power state */
    for(volatile uint32_t loop_cnt = 0; loop_cnt < 10000; loop_cnt++) __NOP();
    reg_data = *((volatile uint32_t *)0x1A010404);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD6=%u\n",                  (reg_data >> 3) & 7U);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD7=%u\n",                  (*((volatile uint32_t *)0x1A600008) & 15U) > 0 ? 1 : 0); // PPU-HP
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD8=%u\n",                  (reg_data >> 2) & 1U);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPD9=n/a\n\n");

    /* get m55 vtor addresses */
    reg_data = *((volatile uint32_t *)0x1A605014);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "M55_HP VTOR=0x%08X\n", reg_data);
    reg_data = *((volatile uint32_t *)0x1A60A024);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "M55_HE VTOR=0x%08X\n\n", reg_data);

    /* retention settings & stop mode wakeup source enables */
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "RETENTON Settings:\n");
    reg_data = *((volatile uint32_t *)0x1A60A038);   // VBAT_ANA_REG1
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tRET LDO VOUT=%d\n",               (reg_data >> 4) & 15U);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tRET LDO VBAT_EN=%u; MAIN_EN=%u\n", (reg_data >> 8) & 1U, (reg_data >> 10) & 1U);
#if defined(CONFIG_SOC_SERIES_E1C)
    reg_data = *((volatile uint32_t *)0x1A60900C);   // VBATALL RET_CTRL
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tBK RAM=0x%X; HE TCM=0x%X; BLE MEM=0x%X\n", (reg_data & 1U), (reg_data >> 1) & 63U, (reg_data >> 7) & 15U);
    reg_data = *((volatile uint32_t *)0x1A60A018);   // VBATSEC RET_CTRL
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tFW RAM=0x%X; SE RAM=0x%X\n",   (reg_data & 1U), (reg_data >> 4) & 15U);
#else
    reg_data = *((volatile uint32_t *)0x1A60900C);   // VBATALL RET_CTRL
#if defined(CONFIG_ENSEMBLE_GEN2)
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tSRAM0=0x%02X; SRAM1=0x%02X\n",   (reg_data >> 8) & 255U, (reg_data >> 16) & 3U);
#endif
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tBK RAM=0x%X; HE TCM=0x%X\n",   (reg_data & 3U), (reg_data >> 4) & 15U);
    reg_data = *((volatile uint32_t *)0x1A60A018);   // VBATSEC RET_CTRL
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tFW RAM=0x%X; SE RAM=0x%X\n",   (reg_data & 3U), (reg_data >> 4) & 3U);
#endif
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tVBAT_WKUP=0x%08X\n\n",       *((volatile uint32_t *)0x1A60A008));// VBATSEC WKUP_CTRL

    shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "PHY Power:\n");
    reg_data = *((volatile uint32_t *)0x1A609008);   // VBATALL PWR_CTRL
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tPWR_CTRL=0x%08X\n\n", reg_data);

    /* bandgap trim settings */
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "TRIM Settings:\n");
    reg_data = *((volatile uint32_t *)0x1A60A038);   // VBAT_ANA_REG1
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tRC OSC 32.768k=%u\n",       (reg_data & 15U));
    reg_data = *((volatile uint32_t *)0x1A60A03C);   // VBAT_ANA_REG2
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tRC OSC 76.800M=%u\n",       ((reg_data >> 13) & 62U) | ((reg_data >> 10) & 1U));
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tDIG LDO VOUT=%u; EN=%u\n",   (reg_data >> 6) & 15U, (reg_data >> 5) & 1U);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tBandgap PMU=%u\n",          (reg_data >> 1) & 15U);
    reg_data = *((volatile uint32_t *)0x1A60A040);   // VBAT_ANA_REG2
#if defined(CONFIG_ENSEMBLE_GEN2)
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tBandgap AON=%u\n", ((reg_data >> 22) & 30U) | ((reg_data >> 3) & 1U));
#else
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tBandgap AON=%u\n", (reg_data >> 23) & 15U);
#endif
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tAON LDO VOUT=%u\n",    (reg_data >> 27) & 15U);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tMAIN LDO VOUT=%u\n\n", (reg_data & 7U));

    /* miscellaneous */
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "MISC Settings:\n");
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tGPIO_FLEX=%s\n", ((volatile uint32_t *)0x1A609000) ? "1.8V" : "3.3V");// VBATALL GPIO_CTRL
#if defined(CONFIG_SOC_SERIES_E1C)
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tDCDC_MODE=PFM\n");
#else
    reg_data = *((volatile uint32_t *)0x1A60A034);
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tDCDC_MODE=%s\n", (reg_data >> 23) & 1U ? "PFM" : "PWM");
#endif
    reg_data = (*((volatile uint32_t *)0x1A60A030) >> 3) & 63U;
        shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\tDCDC_TRIM[8:3]=%u (0x%02X)\n", reg_data, reg_data);
    #if 0
#if !(defined(CONFIG_ENSEMBLE_GEN2) || defined(CONFIG_SOC_SERIES_E1C))
    reg_data = *((volatile uint32_t *)0x1A60B000);
    shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "MDM_RET=0x%08X", reg_data);
   reg_data = *((volatile uint32_t *)0x1A60B008);
    shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "MDM_CTRL=0x%08X", reg_data);
#endif
#endif
    shell_fprintf(shell, SHELL_VT100_COLOR_DEFAULT, "\n");
}
