/* Profiles extracted into a separate translation unit so they don't modify
 * existing aiPM_modes.* files. These are canonical, static defaults; callers
 * should copy and adjust runtime fields like vtor_address before applying.
 */

#include "aipm_profiles.h"
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(aipm_profiles, LOG_LEVEL_INF);

/* Initialize run profiles based on the original app_set_* functions. */
const run_profile_t run_profiles[AIPM_POWER_MODE_COUNT] = {
    [AIPM_GOMODE1] = {
        .power_domains = PD_SYST_MASK | PD_SESS_MASK,
        .dcdc_voltage = 825,
        .dcdc_mode = DCDC_MODE_PWM,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_PLL,
        .scaled_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
#if defined(CONFIG_RTSS_HP)
        .cpu_clk_freq = CLOCK_FREQUENCY_400MHZ,
#else
        .cpu_clk_freq = CLOCK_FREQUENCY_160MHZ,
#endif
        .memory_blocks = SRAM2_MASK | SRAM3_MASK | MRAM_MASK,
    },
    [AIPM_GOMODE3] = {
        .power_domains = PD_SYST_MASK,
        .dcdc_voltage = 825,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_PLL,
        .scaled_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
#if defined(CONFIG_RTSS_HP)
        .cpu_clk_freq = CLOCK_FREQUENCY_400MHZ,
#else
        .cpu_clk_freq = CLOCK_FREQUENCY_160MHZ,
#endif
        .memory_blocks = SERAM_MASK,
    },
    [AIPM_GOMODE4] = {
        .power_domains = PD_SSE700_AON_MASK,
        .dcdc_voltage = 775,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_HFRC,
        .cpu_clk_freq = CLOCK_FREQUENCY_76_8_RC_MHZ,
        .phy_pwr_gating = 0,
        .ip_clock_gating = 0,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .scaled_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .memory_blocks = SERAM_MASK,
    },
    [AIPM_READYMODE1_WITH_SYSTOP] = {
        .power_domains = PD_SYST_MASK,
        .dcdc_voltage = 825,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_PLL,
        .scaled_clk_freq = SCALED_FREQ_RC_STDBY_0_6_MHZ,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
#if defined(CONFIG_RTSS_HP)
        .cpu_clk_freq = CLOCK_FREQUENCY_400MHZ,
#else
        .cpu_clk_freq = CLOCK_FREQUENCY_160MHZ,
#endif
        .memory_blocks = SRAM3_MASK,
    },
    [AIPM_READYMODE1_WITHOUT_SYSTOP] = {
        .power_domains = PD_SSE700_AON_MASK,
        .dcdc_voltage = 825,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_PLL,
        .scaled_clk_freq = SCALED_FREQ_RC_STDBY_0_6_MHZ,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
#if defined(CONFIG_RTSS_HP)
        .cpu_clk_freq = CLOCK_FREQUENCY_400MHZ,
#else
        .cpu_clk_freq = CLOCK_FREQUENCY_160MHZ,
#endif
        .memory_blocks = SRAM3_MASK,
    },
    [AIPM_READY2] = {
        .power_domains = PD_SSE700_AON_MASK,
        .dcdc_voltage = 825,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .aon_clk_src = CLK_SRC_LFXO,
        .run_clk_src = CLK_SRC_HFRC,
        .scaled_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
        .cpu_clk_freq = CLOCK_FREQUENCY_76_8_RC_MHZ,
        .memory_blocks = 0,
    },
    [AIPM_STANDBYMODE] = {
#if defined(CONFIG_RTSS_HP)
        .cpu_clk_freq = CLOCK_FREQUENCY_76_8_RC_MHZ,
#else
        .cpu_clk_freq = CLOCK_FREQUENCY_76_8_RC_MHZ,
#endif
        .scaled_clk_freq = SCALED_FREQ_RC_STDBY_0_6_MHZ,
        .run_clk_src = CLK_SRC_HFRC,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = 0,
        .power_domains = PD_SSE700_AON_MASK,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .dcdc_voltage = 760,        
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .ip_clock_gating = 0,
        .phy_pwr_gating = 0,
        
    },    
};

const off_profile_t off_profiles[AIPM_POWER_MODE_COUNT] = {
    /* run-only modes removed from off_profiles (complementary arrays) */
    [AIPM_STANDBYMODE] = {
        .wakeup_events = 0,
        .ewic_cfg = 0,
        .aon_clk_src = CLK_SRC_LFXO,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_STDBY_0_6_MHZ,
        .memory_blocks = SRAM4_1_MASK | SRAM4_2_MASK | SRAM5_1_MASK | SRAM5_2_MASK | SERAM_MASK,
        .power_domains = PD_SSE700_AON_MASK,
        .dcdc_mode = DCDC_MODE_PFM_FORCED,
        .dcdc_voltage = 760,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
    },

    [AIPM_STOPMODE1] = {
        .ewic_cfg = 0,
        .wakeup_events = 0,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .power_domains = 0,
        .dcdc_mode = DCDC_MODE_PWM,
        .dcdc_voltage = DCDC_VOUT_0825,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = SRAM4_1_MASK | SRAM4_2_MASK | SRAM5_1_MASK | SRAM5_2_MASK | BACKUP4K_MASK,
    },

    [AIPM_STOPMODE2] = {
        .ewic_cfg = 0,
        .wakeup_events = 0,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .power_domains = 0,
        .dcdc_mode = DCDC_MODE_PWM,
        .dcdc_voltage = DCDC_VOUT_0825,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = BACKUP4K_MASK,
    },

    [AIPM_STOPMODE3] = {
        .ewic_cfg = 0,
        .wakeup_events = 0,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .power_domains = 0,
        .dcdc_mode = DCDC_MODE_PWM,
        .dcdc_voltage = DCDC_VOUT_0825,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = 0,
    },

    [AIPM_STOPMODE4] = {
        .ewic_cfg = 0,
        .wakeup_events = 0,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .power_domains = 0,
        .dcdc_mode = DCDC_MODE_PWM,
        .dcdc_voltage = DCDC_VOUT_0825,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = 0,
    },

    [AIPM_STOPMODE5] = {
        .ewic_cfg = 0,
        .wakeup_events = 0,
        .stby_clk_src = CLK_SRC_HFRC,
        .stby_clk_freq = SCALED_FREQ_RC_ACTIVE_76_8_MHZ,
        .dcdc_mode = DCDC_MODE_PWM,
        .dcdc_voltage = DCDC_VOUT_0825,
        .vdd_ioflex_3V3 = IOFLEX_LEVEL_1V8,
        .aon_clk_src = CLK_SRC_LFXO,
        .memory_blocks = 0,
    },
};

