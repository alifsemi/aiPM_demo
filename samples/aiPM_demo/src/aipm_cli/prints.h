#ifndef __PRINTS_H__
#define __PRINTS_H__

#include "aipm.h"

typedef struct {
    const char *name;
    uint32_t mask;
} bit_desc_t;

typedef struct {
    const char *name;
    uint32_t value;
} enum_desc_t;

#if 0
static const bit_desc_t power_domain_desc[] = {
    {"PD_VBAT_AON",         PD0_MASK},
    {"PD_SRAM_CTRL_AON",    PD1_MASK},
    {"PD_SSE700_AON",       PD2_MASK},
    {"PD_RTSS_HE",          PD3_MASK},
    {"PD_SRAMS",            PD4_MASK},
    {"PD_SESS",             PD5_MASK},
    {"PD_SYST",             PD6_MASK},
    {"PD_RTSS_HP",          PD7_MASK},
    {"PD_DBSS",             PD8_MASK},
    {"PD2_APPS",            PD9_MASK}
};
#endif

static const bit_desc_t power_domain_desc[] = {
    {"VBAT_AON",      PD_VBAT_AON_MASK},
    {"SRAM_AON",      PD_SRAM_CTRL_AON_MASK},
    {"SSE700_AON",    PD_SSE700_AON_MASK},
    {"RTSS_HE",       PD_RTSS_HE_MASK},
    {"SRAMS",         PD_SRAMS_MASK},
    {"SESS",          PD_SESS_MASK},
    {"SYST",          PD_SYST_MASK},
    {"RTSS_HP",       PD_RTSS_HP_MASK},
    {"DBSS",          PD_DBSS_MASK},
    {"APPS",          PD2_APPS_MASK},
    {"none",          0},
};

#if 0
static const bit_desc_t memory_block_desc[] = {
    {"SRAM0",        SRAM0_MASK},
    {"SRAM1",        SRAM1_MASK},
    {"SRAM2",        SRAM2_MASK},
    {"SRAM3",        SRAM3_MASK},
    {"SRAM4_1",      SRAM4_1_MASK},
    {"SRAM4_2",      SRAM4_2_MASK},
    {"SRAM5_1",      SRAM5_1_MASK},
    {"SRAM5_2",      SRAM5_2_MASK},
    {"SRAM6A",       SRAM6A_MASK},
    {"SRAM6B",       SRAM6B_MASK},
    {"SRAM7_1",      SRAM7_1_MASK},
    {"SRAM7_2",      SRAM7_2_MASK},
    {"SRAM7_3",      SRAM7_3_MASK},
    {"SRAM8",        SRAM8_MASK},
    {"SRAM9",        SRAM9_MASK},
    {"MRAM",         MRAM_MASK},
    {"OSPI0",        OSPI0_MASK},
    {"OSPI1",        OSPI1_MASK},
    {"SERAM_1",      SERAM_1_MASK},
    {"SERAM_2",      SERAM_2_MASK},
    {"FWRAM",        FWRAM_MASK},
    {"BACKUP4K",     BACKUP4K_MASK},
    {"SRAM0_1_RET",  SRAM0_1_RET_MASK},
    {"SRAM0_2_RET",  SRAM0_2_RET_MASK},
    {"SRAM0_3_RET",  SRAM0_3_RET_MASK},
    {"SRAM0_4_RET",  SRAM0_4_RET_MASK},
    {"SRAM1_RET",    SRAM1_RET_MASK},
};
#endif

#if defined(CONFIG_SOC_SERIES_E1C) || defined(CONFIG_SOC_SERIES_B1)
static const bit_desc_t memory_block_desc[] = {
    {"SRAM2",      SRAM2_MASK},
    {"SRAM3",      SRAM3_MASK},
    {"SRAM4_1",    SRAM4_1_MASK},
    {"SRAM4_2",    SRAM4_2_MASK},
    {"SRAM4_3",    SRAM4_3_MASK},
    {"SRAM4_4",    SRAM4_4_MASK},
    {"SRAM5_1",    SRAM5_1_MASK},
    {"SRAM5_2",    SRAM5_2_MASK},
    {"SRAM5_3",    SRAM5_3_MASK},
    {"SRAM5_4",    SRAM5_4_MASK},
    {"SRAM5_5",    SRAM5_5_MASK},
    {"MRAM",       MRAM_MASK},
    {"OSPI0",      OSPI0_MASK},
    {"OSPI1",      OSPI1_MASK},
    {"SERAM_1",    SERAM_1_MASK},
    {"SERAM_2",    SERAM_2_MASK},
    {"SERAM_3",    SERAM_3_MASK},
    {"SERAM_4",    SERAM_4_MASK},
    {"FWRAM",      FWRAM_MASK},
    {"BACKUP4K",   BACKUP4K_MASK},
    {"none",       0},
};

#else
static const bit_desc_t memory_block_desc[] = {
    {"SRAM0",      SRAM0_MASK},
    {"SRAM1",      SRAM1_MASK},
    {"SRAM2",      SRAM2_MASK},
    {"SRAM3",      SRAM3_MASK},
    {"SRAM4_1",    SRAM4_1_MASK},
    {"SRAM4_2",    SRAM4_2_MASK},
    {"SRAM5_1",    SRAM5_1_MASK},
    {"SRAM5_2",    SRAM5_2_MASK},
    {"SRAM6A",     SRAM6A_MASK},
    {"SRAM6B",     SRAM6B_MASK},
    {"SRAM7_1",    SRAM7_1_MASK},
    {"SRAM7_2",    SRAM7_2_MASK},
    {"SRAM7_3",    SRAM7_3_MASK},
    {"SRAM8",      SRAM8_MASK},
    {"SRAM9",      SRAM9_MASK},
    {"MRAM",       MRAM_MASK},
    {"OSPI0",      OSPI0_MASK},
    {"OSPI1",      OSPI1_MASK},
    {"SERAM",      SERAM_MASK},
    {"FWRAM",      FWRAM_MASK},
    {"BACKUP4K",   BACKUP4K_MASK},
    {"none",       0},
};
#endif // CONFIG_SOC_SERIES_E1C || CONFIG_SOC_SERIES_B1

static const enum_desc_t dcdc_mode_desc[] = {
    { "OFF",        DCDC_MODE_OFF },
    { "PFM_AUTO",   DCDC_MODE_PFM_AUTO },
    { "PFM_FORCED", DCDC_MODE_PFM_FORCED },
    { "PWM",        DCDC_MODE_PWM },
};

static const enum_desc_t ioflex_mode_desc[] = {
    { "3.3V", IOFLEX_LEVEL_3V3 },
    { "1.8V", IOFLEX_LEVEL_1V8 },
};
static const enum_desc_t lfclock_desc[] = {
    { "LFRC", CLK_SRC_LFRC },
    { "LFXO", CLK_SRC_LFXO },
};

static const enum_desc_t hfclock_desc[] = {
    { "HFRC", CLK_SRC_HFRC },
    { "HFXO", CLK_SRC_HFXO },
    { "PLL",  CLK_SRC_PLL  },
};

static const enum_desc_t clock_frequency_desc[] = {
    { "800 MHz",        CLOCK_FREQUENCY_800MHZ },
    { "400 MHz",        CLOCK_FREQUENCY_400MHZ },
    { "300 MHz",        CLOCK_FREQUENCY_300MHZ },
    { "200 MHz",        CLOCK_FREQUENCY_200MHZ },
    { "160 MHz",        CLOCK_FREQUENCY_160MHZ },
    { "120 MHz",        CLOCK_FREQUENCY_120MHZ },
    { "100 MHz",        CLOCK_FREQUENCY_100MHZ },
    { "80 MHz",         CLOCK_FREQUENCY_80MHZ  },
    { "60 MHz",         CLOCK_FREQUENCY_60MHZ  },
    { "50 MHz",         CLOCK_FREQUENCY_50MHZ  },
    { "20 MHz",         CLOCK_FREQUENCY_20MHZ  },
    { "10 MHz",         CLOCK_FREQUENCY_10MHZ  },
    { "76.8 MHz RC",    CLOCK_FREQUENCY_76_8_RC_MHZ },
    { "38.4 MHz RC",    CLOCK_FREQUENCY_38_4_RC_MHZ },
    { "76.8 MHz XO",    CLOCK_FREQUENCY_76_8_XO_MHZ },
    { "38.4 MHz XO",    CLOCK_FREQUENCY_38_4_XO_MHZ },
    { "DISABLED",       CLOCK_FREQUENCY_DISABLED },
};

static const enum_desc_t scaled_clk_freq_desc[] = {
    /* RC ACTIVE */
    { "RC ACTIVE 76.8 MHz",   SCALED_FREQ_RC_ACTIVE_76_8_MHZ },
    { "RC ACTIVE 38.4 MHz",   SCALED_FREQ_RC_ACTIVE_38_4_MHZ },
    { "RC ACTIVE 19.2 MHz",   SCALED_FREQ_RC_ACTIVE_19_2_MHZ },
    { "RC ACTIVE 9.6 MHz",    SCALED_FREQ_RC_ACTIVE_9_6_MHZ },
    { "RC ACTIVE 4.8 MHz",    SCALED_FREQ_RC_ACTIVE_4_8_MHZ },
    { "RC ACTIVE 2.4 MHz",    SCALED_FREQ_RC_ACTIVE_2_4_MHZ },
    { "RC ACTIVE 1.2 MHz",    SCALED_FREQ_RC_ACTIVE_1_2_MHZ },
    { "RC ACTIVE 0.6 MHz",    SCALED_FREQ_RC_ACTIVE_0_6_MHZ },

    /* RC STANDBY */
    { "RC STDBY 76.8 MHz",    SCALED_FREQ_RC_STDBY_76_8_MHZ },
    { "RC STDBY 38.4 MHz",    SCALED_FREQ_RC_STDBY_38_4_MHZ },
    { "RC STDBY 19.2 MHz",    SCALED_FREQ_RC_STDBY_19_2_MHZ },
    { "RC STDBY 4.8 MHz",     SCALED_FREQ_RC_STDBY_4_8_MHZ },
    { "RC STDBY 1.2 MHz",     SCALED_FREQ_RC_STDBY_1_2_MHZ },
    { "RC STDBY 0.6 MHz",     SCALED_FREQ_RC_STDBY_0_6_MHZ },
    { "RC STDBY 0.3 MHz",     SCALED_FREQ_RC_STDBY_0_3_MHZ },
    { "RC STDBY 0.075 MHz",   SCALED_FREQ_RC_STDBY_0_075_MHZ },

    /* XO LOW DIV */
    { "XO LOW 38.4 MHz",      SCALED_FREQ_XO_LOW_DIV_38_4_MHZ },
    { "XO LOW 19.2 MHz",      SCALED_FREQ_XO_LOW_DIV_19_2_MHZ },
    { "XO LOW 9.6 MHz",       SCALED_FREQ_XO_LOW_DIV_9_6_MHZ },
    { "XO LOW 4.8 MHz",       SCALED_FREQ_XO_LOW_DIV_4_8_MHZ },
    { "XO LOW 2.4 MHz",       SCALED_FREQ_XO_LOW_DIV_2_4_MHZ },
    { "XO LOW 1.2 MHz",       SCALED_FREQ_XO_LOW_DIV_1_2_MHZ },
    { "XO LOW 0.6 MHz",       SCALED_FREQ_XO_LOW_DIV_0_6_MHZ },
    { "XO LOW 0.3 MHz",       SCALED_FREQ_XO_LOW_DIV_0_3_MHZ },

    /* XO HIGH DIV */
    { "XO HIGH 38.4 MHz",     SCALED_FREQ_XO_HIGH_DIV_38_4_MHZ },
    { "XO HIGH 19.2 MHz",     SCALED_FREQ_XO_HIGH_DIV_19_2_MHZ },
    { "XO HIGH 9.6 MHz",      SCALED_FREQ_XO_HIGH_DIV_9_6_MHZ },
    { "XO HIGH 2.4 MHz",      SCALED_FREQ_XO_HIGH_DIV_2_4_MHZ },
    { "XO HIGH 0.6 MHz",      SCALED_FREQ_XO_HIGH_DIV_0_6_MHZ },
    { "XO HIGH 0.3 MHz",      SCALED_FREQ_XO_HIGH_DIV_0_3_MHZ },
    { "XO HIGH 0.15 MHz",     SCALED_FREQ_XO_HIGH_DIV_0_15_MHZ },
    { "XO HIGH 0.0375 MHz",   SCALED_FREQ_XO_HIGH_DIV_0_0375_MHZ },

    { "NONE",                 SCALED_FREQ_NONE },
};

static const bit_desc_t wake_event_desc[] = {
    { "SERTC",    WE_SERTC    },
    { "LPRTC",    WE_LPRTC    },
    { "LPCMP",    WE_LPCMP    },
    { "BOD",      WE_BOD      },

    { "LPTIMER0", WE_LPTIMER0 },
    { "LPTIMER1", WE_LPTIMER1 },
    { "LPTIMER2", WE_LPTIMER2 },
    { "LPTIMER3", WE_LPTIMER3 },

    { "LPGPIO0",  WE_LPGPIO0  },
    { "LPGPIO1",  WE_LPGPIO1  },
    { "LPGPIO2",  WE_LPGPIO2  },
    { "LPGPIO3",  WE_LPGPIO3  },
    { "LPGPIO4",  WE_LPGPIO4  },
    { "LPGPIO5",  WE_LPGPIO5  },
    { "LPGPIO6",  WE_LPGPIO6  },
    { "LPGPIO7",  WE_LPGPIO7  },
    { "none",     0},
};

static const bit_desc_t wake_event_group_desc[] = {
    { "ANY_LPTIMER", WE_LPTIMER },
    { "ANY_LPGPIO",  WE_LPGPIO  },
    { "none",        0},
};

#if E8
static const bit_desc_t ewic_desc[] = {
    { "RTC_SE",                 EWIC_RTC_SE              },
    { "UNUSED_1   (bit3:1)",    EWIC_UNUSED_1            },
    { "LPGPIO     (bit5:4)",    EWIC_LPGPIO              },
    { "RTC_A",                  EWIC_RTC_A               },
    { "VBAT_TIMER (bit10:7)",   EWIC_VBAT_TIMER          },
    { "VBAT_GPIO  (bit18:11)",  EWIC_VBAT_GPIO           },
    { "VBAT_LP_CMP_IRQ",        EWIC_VBAT_LP_CMP_IRQ     },
    { "ES1_LP_I2C_IRQ",         EWIC_ES1_LP_I2C_IRQ      },
    { "ES1_LP_UART_IRQ",        EWIC_ES1_LP_UART_IRQ     },
    { "BROWN_OUT",              EWIC_BROWN_OUT           },
    { "none",                   0},
};
#endif

static const bit_desc_t ewic_desc[] = {
    { "RTC_SE",                 0x1         },
    { "RTC_A",                  0x40        },
    { "VBAT_TIMER",             0x780       },
    { "VBAT_GPIO",              0x7F800     },
    { "VBAT_LP_CMP_IRQ",        0x00080000UL},
    { "ES1_LP_I2C_IRQ",         0x00100000UL},
    { "ES1_LP_UART_IRQ",        0x00200000UL},
    { "BROWN_OUT",              0x00400000UL},
    { "none",                   0},
};

static const char *off_profile_params[] = {
    "power_domains",
    "dcdc_voltage",
    "dcdc_mode",
    "aon_clk_src",
    "stby_clk_src",
    "stby_clk_freq",
    "memory_blocks",
    "ip_clock_gating",
    "phy_pwr_gating",
    "vdd_ioflex_3V3",
    "wakeup_events",
    "ewic_cfg",
    "vtor_address",
    "vtor_address_ns",
};

static const char *run_profile_params[] = {
    "power_domains",
    "dcdc_voltage",
    "dcdc_mode",
    "aon_clk_src",
    "run_clk_src",
    "cpu_clk_freq",
    "scaled_clk_freq",
    "memory_blocks",
    "ip_clock_gating",
    "phy_pwr_gating",
    "vdd_ioflex_3V3",
};

void shell_print_run_profile(const struct shell *shell, const run_profile_t *p);
void shell_print_off_profile(const struct shell *shell, const off_profile_t *p);

void shell_print_bits(const struct shell *shell,
                             const char *title,
                             uint32_t value,
                             const bit_desc_t *desc,
                             size_t count);

void shell_print_enum(const struct shell *shell,
                             const char *title,
                             uint32_t value,
                             const enum_desc_t *desc,
                             size_t count);

float cpu_clk_freq_ratio_to_160mhz(clock_frequency_t cpu_clk_freq);
float run_profile_cpu_clk_ratio_to_160mhz(const run_profile_t *profile);
#endif // __PRINTS_H__