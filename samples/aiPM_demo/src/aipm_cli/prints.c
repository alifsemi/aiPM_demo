#include <stdlib.h>
#include <inttypes.h>
#include <zephyr/shell/shell.h>
#include "prints.h"

#define SHELL_COL_WIDTH 22
#define SHELL_COL_WIDTH_BITFIELD 20

static uint32_t cpu_clk_freq_to_hz(clock_frequency_t cpu_clk_freq)
{
    switch (cpu_clk_freq) {
    case CLOCK_FREQUENCY_800MHZ:      return 800000000U;
    case CLOCK_FREQUENCY_400MHZ:      return 400000000U;
    case CLOCK_FREQUENCY_300MHZ:      return 300000000U;
    case CLOCK_FREQUENCY_200MHZ:      return 200000000U;
    case CLOCK_FREQUENCY_160MHZ:      return 160000000U;
    case CLOCK_FREQUENCY_120MHZ:      return 120000000U;
    case CLOCK_FREQUENCY_100MHZ:      return 100000000U;
    case CLOCK_FREQUENCY_80MHZ:       return 80000000U;
    case CLOCK_FREQUENCY_60MHZ:       return 60000000U;
    case CLOCK_FREQUENCY_50MHZ:       return 50000000U;
    case CLOCK_FREQUENCY_20MHZ:       return 20000000U;
    case CLOCK_FREQUENCY_10MHZ:       return 10000000U;
    case CLOCK_FREQUENCY_76_8_RC_MHZ: return 76800000U;
    case CLOCK_FREQUENCY_38_4_RC_MHZ: return 38400000U;
    case CLOCK_FREQUENCY_76_8_XO_MHZ: return 76800000U;
    case CLOCK_FREQUENCY_38_4_XO_MHZ: return 38400000U;
    case CLOCK_FREQUENCY_DISABLED:    return 0U;
    default:                          return 0U;
    }
}

float cpu_clk_freq_ratio_to_160mhz(clock_frequency_t cpu_clk_freq)
{
    const uint32_t hz = cpu_clk_freq_to_hz(cpu_clk_freq);

    return 160000000.0f/(float)hz;
}

float run_profile_cpu_clk_ratio_to_160mhz(const run_profile_t *profile)
{
    if (profile == NULL) {
        return 0.0f;
    }

    return cpu_clk_freq_ratio_to_160mhz(profile->cpu_clk_freq);
}

void shell_print_bits(const struct shell *shell,
                             const char *title,
                             uint32_t value,
                             const bit_desc_t *desc,
                             size_t count)
{
    shell_print(shell, "%s:", title);
    for (size_t i = 0; i < count; i++) 
    {
        shell_print(shell, "  %-*s : %s", SHELL_COL_WIDTH_BITFIELD,
                    desc[i].name,
                    (value & desc[i].mask) ? "ON" : "OFF");
    }
}

void shell_print_enum(const struct shell *shell,
                             const char *title,
                             uint32_t value,
                             const enum_desc_t *desc,
                             size_t count)
{
    // shell_print(shell, "%s:", title);
    for (size_t i = 0; i < count; i++) {
        if (value == desc[i].value) {
            shell_print(shell, "%-*s : %s", SHELL_COL_WIDTH, title, desc[i].name);
         // shell_print(shell, "%s        : %s", title, desc[i].name);
            return;
        }
    }

    shell_print(shell, "  UNKNOWN (0x%08x)", value);
}

void shell_print_run_profile(const struct shell *shell, const run_profile_t *p)
{
    shell_print(shell, "=== RUN Profile ===");

    shell_print_bits(shell, "Power Domains",
                     p->power_domains, power_domain_desc,
                     ARRAY_SIZE(power_domain_desc));

    // shell_print(shell, "DCDC Voltage     : %u mV", p->dcdc_voltage);
    shell_print(shell, "%-*s : %u mV", SHELL_COL_WIDTH, "DCDC Voltage", p->dcdc_voltage);

    // shell_print(shell, "DCDC Mode        : %d", p->dcdc_mode);
    shell_print_enum(shell,
                 "DCDC Mode",
                 p->dcdc_mode,
                 dcdc_mode_desc,
                 ARRAY_SIZE(dcdc_mode_desc));

    // shell_print(shell, "AON Clock        : %d", p->aon_clk_src);
    shell_print_enum(shell,
                 "AON Clock",
                 p->aon_clk_src,
                 lfclock_desc,
                 ARRAY_SIZE(lfclock_desc));

    // shell_print(shell, "Run Clock        : %d", p->run_clk_src);
    shell_print_enum(shell,
                 "Run Clock",
                 p->run_clk_src,
                 hfclock_desc,
                 ARRAY_SIZE(hfclock_desc));

    // shell_print(shell, "CPU Freq         : %d", p->cpu_clk_freq);
    shell_print_enum(shell,
                 "CPU Clk",
                 p->cpu_clk_freq,
                 clock_frequency_desc,
                 ARRAY_SIZE(clock_frequency_desc));

    // shell_print(shell, "Scaled Freq      : %d", p->scaled_clk_freq);
    shell_print_enum(shell,
                    "Scaled Clks",
                    p->scaled_clk_freq,
                    scaled_clk_freq_desc,
                    ARRAY_SIZE(scaled_clk_freq_desc));

    // shell_print(shell, "Memory Blocks    : 0x%08x", p->memory_blocks);
    shell_print_bits(shell,
                    "Memory Blocks",
                    p->memory_blocks,
                    memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));

    // shell_print(shell, "IP Clock Gating  : 0x%08x", p->ip_clock_gating);
    // shell_print(shell, "PHY Power Gating : 0x%08x", p->phy_pwr_gating);
    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "IP Clock Gating", p->ip_clock_gating);
    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "PHY Power Gating", p->phy_pwr_gating);

    // shell_print(shell, "IOFLEX 3V3       : %d", p->vdd_ioflex_3V3);
    shell_print_enum(shell,
                     "IO Flex Level",
                     p->vdd_ioflex_3V3,
                     ioflex_mode_desc,
                     ARRAY_SIZE(ioflex_mode_desc));                     
}


void shell_print_off_profile(const struct shell *shell, const off_profile_t *p)
{
    shell_print(shell, "=== OFF Profile ===");

    shell_print_bits(shell, "Power Domains",
                     p->power_domains, power_domain_desc,
                     ARRAY_SIZE(power_domain_desc));
    
    shell_print(shell, "%-*s : %u mV", SHELL_COL_WIDTH, "DCDC Voltage", p->dcdc_voltage);

    shell_print_enum(shell,
                 "DCDC Mode",
                 p->dcdc_mode,
                 dcdc_mode_desc,
                 ARRAY_SIZE(dcdc_mode_desc));

    shell_print_enum(shell,
                 "AON Clock Src",
                 p->aon_clk_src,
                 lfclock_desc,
                 ARRAY_SIZE(lfclock_desc));
    
    shell_print_enum(shell,
                 "Stby Clk Src",
                 p->stby_clk_src,
                 hfclock_desc,
                 ARRAY_SIZE(hfclock_desc));
    
    shell_print_enum(shell,
                 "Stby Clk Freq",
                 p->stby_clk_freq,
                 scaled_clk_freq_desc,
                 ARRAY_SIZE(scaled_clk_freq_desc));

    shell_print_bits(shell,
                    "Memory Blocks",
                    p->memory_blocks,
                    memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));

    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "IP Clock Gating", p->ip_clock_gating);
    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "PHY Power Gating", p->phy_pwr_gating);

    shell_print_enum(shell,
                     "IO Flex Level",
                     p->vdd_ioflex_3V3,
                     ioflex_mode_desc,
                     ARRAY_SIZE(ioflex_mode_desc));                     

    shell_print_bits(shell,
                     "Wakeup Events",
                     p->wakeup_events,
                     wake_event_desc,
                     ARRAY_SIZE(wake_event_desc));

    // shell_print(shell, "  %-*s : 0x%08X", "EWIC Config", p->ewic_cfg);
    shell_print_bits(shell,
                     "EWIC Config",
                     p->ewic_cfg,
                     ewic_desc,
                     ARRAY_SIZE(ewic_desc));

    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "VTOR Addr (S)", p->vtor_address);
    shell_print(shell, "%-*s : 0x%08X", SHELL_COL_WIDTH, "VTOR Addr (NS)", p->vtor_address_ns);
}
 