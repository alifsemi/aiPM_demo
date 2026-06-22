#include <stdlib.h>
#include <inttypes.h>
#include <zephyr/shell/shell.h>
#include <ctype.h>

#include "aipm.h"
#include <soc_common.h>
#include <se_service.h>
#include "prints.h"
#include "../aipm_apply.h"
#include "../aipm_profiles.h"

#include <zephyr/sys/util.h>
 #include <zephyr/pm/pm.h>

#if 1
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/devicetree.h>
#include <errno.h>
#endif

#define HOST_BASE_SYS_CTRL		0x1A010000
#define HOST_BSYS_PWR_REQ		(HOST_BASE_SYS_CTRL + 0x400)

#define MRAM_LDO_REG 0x1A60A03C
#define MRAM_LDO_BIT 5

static off_profile_t g_off_profile_wr;
static off_profile_t g_off_profile_rd;
static run_profile_t g_run_profile_wr;
static run_profile_t g_run_profile_rd;

#if 1
// Dynamic baudrate configuration for the console UART (LPUART). 
// This is optional and just for demonstration purposes. 
// It allows changing the baudrate at runtime via application, 
// which can be useful for testing or if you want to switch to a higher baudrate after initial setup.
// Note that not all UART drivers support runtime reconfiguration, 
// so this function may return -ENOSYS if it's not supported.
int lpuart_set_baudrate(uint32_t new_baud)
{
    /* Prefer node label matching your DTS, e.g. &lpuart0 */
    const struct device *uart_dev = DEVICE_DT_GET(DT_NODELABEL(lpuart));
    struct uart_config cfg;
    int ret;

    if (!device_is_ready(uart_dev)) {
        return -ENODEV;
    }

    ret = uart_config_get(uart_dev, &cfg);
    if (ret) {
        return ret;
    }

    cfg.baudrate = new_baud;   /* only change baud; keep parity/stop/data/flow */
    ret = uart_configure(uart_dev, &cfg);
    return ret; /* 0 on success, -ENOSYS if driver doesn't support runtime reconfig */
}
#endif

// static int cmd_get_run_prof(const struct shell *shell, size_t argc, char **argv);
// static int cmd_get_off_prof(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_run_prof(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_off_prof(const struct shell *shell, size_t argc, char **argv);

// static int cmd_set_power_domains(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_dcdc_voltage(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_dcdc_mode(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_aon_clk_src(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_stby_clk_src(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_stby_clk_freq(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_memory_blocks(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_ip_clk_gating(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_wakeup_events(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_ewic_cfg(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_vtor_address(const struct shell *shell, size_t argc, char **argv);
// static int cmd_set_vtor_address_ns(const struct shell *shell, size_t argc, char **argv);
// static int cmd_apply_off_profile(const struct shell *shell, size_t argc, char **argv);

static int cmd_get_run_prof(const struct shell *shell, size_t argc, char **argv)
{
	run_profile_t runp;
	int ret;

    shell_print(shell, "Getting RUN Profile");
    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);
   
    shell_print_run_profile(shell, &runp);

    return ret;
}

static int cmd_get_off_prof(const struct shell *shell, size_t argc, char **argv)
{
	// off_profile_t offp;
	int ret;

    shell_print(shell, "Getting OFF Profile");
    ret = se_service_get_off_cfg(&g_off_profile_rd); // offp
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
   
    shell_print_off_profile(shell, &g_off_profile_rd); // offp

    return ret;
}

// static int cmd_set_run_prof(const struct shell *shell, size_t argc, char **argv)
// {
//     shell_print(shell, "SET RUN Profile");
//     return 0;
// }

// static int cmd_set_off_prof(const struct shell *shell, size_t argc, char **argv)
// {
//     shell_print(shell, "SET OFF Profile");
//     return 0;
// }

//--------------------------------------------------------------------------------
static int cmd_run_profile_set(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    shell_print(shell, "set run-profile param...");
    
    shell_print(shell, "  %s", argv[1]);

    for (size_t j = 0; j < ARRAY_SIZE(run_profile_params); j++) {
        if (strcmp(argv[1], run_profile_params[j]) == 0) {            
            found = true;
            break;
        }
    }  

    if (!found) {
        shell_error(shell, "Unknown param: %s", argv[1]);
    }

    return 0;
}

static int cmd_run_profile_get(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    shell_print(shell, "get run-profile param...");
    shell_print(shell, "  %s", argv[1]);

    for (size_t j = 0; j < ARRAY_SIZE(run_profile_params); j++) {
        if (strcmp(argv[1], run_profile_params[j]) == 0) {            
            found = true;
            break;
        }
    }  

    if (!found) {
        shell_error(shell, "Unknown param: %s", argv[1]);
    }

    return 0;
}

static int cmd_run_profile_list(const struct shell *shell, size_t argc, char **argv)
{
    shell_print(shell, "List Run params...");
    for (size_t i = 0; i < ARRAY_SIZE(run_profile_params); i++) 
    {
        shell_print(shell, "  %s", run_profile_params[i]);
    }    
    return 0;
}
//--------------------------------------------------------------------------------
static int cmd_off_profile_set(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    shell_print(shell, "set off-profile param...");
    
    // shell_print(shell, "%d", argc);
    // shell_print(shell, "%s", argv[0]);
    shell_print(shell, "  %s", argv[1]);

    for (size_t j = 0; j < ARRAY_SIZE(off_profile_params); j++) {
        if (strcmp(argv[1], off_profile_params[j]) == 0) {            
            found = true;
            break;
        }
    }  

    if (!found) {
        shell_error(shell, "Unknown param: %s", argv[1]);
    }

    return 0;
}

static int cmd_off_profile_get(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    shell_print(shell, "get off-profile param...");
    shell_print(shell, "  %s", argv[1]);

    for (size_t j = 0; j < ARRAY_SIZE(off_profile_params); j++) {
        if (strcmp(argv[1], off_profile_params[j]) == 0) {            
            found = true;
            break;
        }
    }  

    if (!found) {
        shell_error(shell, "Unknown param: %s", argv[1]);
    }

    return 0;
}

static int cmd_off_profile_list(const struct shell *shell, size_t argc, char **argv)
{
    shell_print(shell, "List Off params...");
    for (size_t i = 0; i < ARRAY_SIZE(off_profile_params); i++) 
    {
        shell_print(shell, "  %s", off_profile_params[i]);
    }    
    return 0;
}
//--------------------------------------------------------------------------------

static int cmd_get_power_domains(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    // shell_print(shell, "%d", argc);
    // shell_print(shell, "%s", argv[0]);

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.power_domains;

    // if (mask == 0) {
    //     shell_error(shell, "No valid PD selected");
    //     return -EINVAL;
    // }

    shell_print(shell, "Power domains mask: 0x%08x", mask);
    shell_print_bits(shell, "Power Domains",
                    offp.power_domains, power_domain_desc,
                    ARRAY_SIZE(power_domain_desc));
    return 0;    
}

static int cmd_get_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    // shell_print(shell, "%d", argc);
    // shell_print(shell, "%s", argv[0]);

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.dcdc_voltage;
    shell_print(shell, "DCDC Voltage: %d mV", mask);
    return 0;
}

static int cmd_get_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    shell_print_enum(shell,
                 "DCDC Mode",
                 offp.dcdc_mode,
                 dcdc_mode_desc,
                 ARRAY_SIZE(dcdc_mode_desc));    
    return 0;
}

static int cmd_get_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    shell_print_enum(shell,
                 "AON clk src",
                 offp.aon_clk_src,
                 lfclock_desc,
                 ARRAY_SIZE(lfclock_desc));  
    return 0;
}

static int cmd_get_stby_clk_src(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    shell_print_enum(shell,
                 "STBY clk src",
                 offp.stby_clk_src,
                 hfclock_desc,
                 ARRAY_SIZE(hfclock_desc));
    return 0;
}

static int cmd_get_stby_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    shell_print_enum(shell,
                 "STBY clk freq",
                 offp.stby_clk_freq,
                 scaled_clk_freq_desc,
                 ARRAY_SIZE(scaled_clk_freq_desc));
    return 0;
}

static int cmd_get_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    uint32_t mask = offp.memory_blocks;

    shell_print(shell, "Memory blocks mask: 0x%08x", mask);
    shell_print_bits(shell, "Memory blocks",
                    offp.memory_blocks, memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));

    return 0;
}

static int cmd_get_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.ip_clock_gating;
    shell_print(shell, "IP clock gating: 0x%08x", mask);
    return 0;
}

static int cmd_get_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.phy_pwr_gating;
    shell_print(shell, "PHY pwr gating: 0x%08x", mask);
    return 0;
}

static int cmd_get_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    shell_print_enum(shell,
                 "IOFlex mode",
                 offp.vdd_ioflex_3V3,
                 ioflex_mode_desc,
                 ARRAY_SIZE(ioflex_mode_desc));
    return 0;
}

static int cmd_get_wakeup_events(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    uint32_t mask = offp.wakeup_events;

    shell_print(shell, "Wakeup events mask: 0x%08x", mask);
    shell_print_bits(shell, "Wakeup events",
                    offp.wakeup_events, wake_event_desc,
                    ARRAY_SIZE(wake_event_desc));
    return 0;
}

static int cmd_get_ewic_cfg(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
    int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);
    
    uint32_t mask = offp.ewic_cfg;

    shell_print(shell, "EWIC cfg mask: 0x%08x", mask);
    shell_print_bits(shell, "EWIC cfg",
                    offp.ewic_cfg, ewic_desc,
                    ARRAY_SIZE(ewic_desc));
    return 0;
}

static int cmd_get_vtor_address(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.vtor_address;
    shell_print(shell, "VTOR address: 0x%08x", mask);    
    return 0;
}

static int cmd_get_vtor_address_ns(const struct shell *shell, size_t argc, char **argv)
{
	off_profile_t offp;
	int ret;

    if (argc < 1) {
        shell_error(shell, "Usage: offp get param_name");
        return -EINVAL;
    }
    
    ret = se_service_get_off_cfg(&offp);
    __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

    uint32_t mask = offp.vtor_address_ns;
    shell_print(shell, "VTOR address NS: 0x%08x", mask); 
    return 0;
}

//--------------------------------------------------------------------------------
static uint32_t parse_power_domains(const struct shell *shell, size_t argc, char **argv)
{
    uint32_t mask = 0;

    for (size_t i = 1; i < argc; i++) {
        bool found = false;

        for (size_t j = 0; j < ARRAY_SIZE(power_domain_desc); j++) {
            if (strcmp(argv[i], power_domain_desc[j].name) == 0) 
            {                
                if (strcmp(argv[i], "none") == 0)
                {
                    mask = 0;
                    found = true;
                    break;
                }
                mask |= power_domain_desc[j].mask;  // OR operation
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown domain: %s", argv[i]);
        }
    }

    return mask;
}

static int cmd_set_power_domains(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set power_domains <domain...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    /* Read current OFF profile so we perform read-modify-write */
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.power_domains;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(power_domain_desc); j++) {
            if (strcmp(arg, power_domain_desc[j].name) == 0) {
                uint32_t m = power_domain_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown domain: %s", argv[i]);
        }
    }

    g_off_profile_wr.power_domains = mask_cur;
    shell_print_bits(shell, "Power Domains",
                    g_off_profile_wr.power_domains, power_domain_desc,
                    ARRAY_SIZE(power_domain_desc));
    return 0;
}

static int cmd_set_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
    g_off_profile_wr.dcdc_voltage = strtoul(argv[1], NULL, 0);
    shell_print(shell, "dcdc_voltage = %u mV", g_off_profile_wr.dcdc_voltage);
    return 0;
}

static int cmd_set_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    
    for (size_t j = 0; j < ARRAY_SIZE(dcdc_mode_desc); j++) {
        if (strcmp(argv[1], dcdc_mode_desc[j].name) == 0) {
            g_off_profile_wr.dcdc_mode = dcdc_mode_desc[j].value;
            found = true;
            break;
        }
    }   
    
    if (!found) {
        shell_error(shell, "Unknown mode: %s", argv[1]);
    }
    else
        shell_print(shell, "dcdc_mode = %u", g_off_profile_wr.dcdc_mode);
    
    return 0;
}

static int cmd_set_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    // g_off_profile_wr.aon_clk_src = (lfclock_t)strtoul(argv[1], NULL, 0);
    bool found = false;
    
    for (size_t j = 0; j < ARRAY_SIZE(lfclock_desc); j++) {
        if (strcmp(argv[1], lfclock_desc[j].name) == 0) {
            g_off_profile_wr.aon_clk_src = lfclock_desc[j].value;
            found = true;
            break;
        }
    }   
    
    if (!found) {
        shell_error(shell, "Unknown source: %s", argv[1]);
    }
    else    
        shell_print(shell, "aon_clk_src = %u", g_off_profile_wr.aon_clk_src);
    return 0;
}

static int cmd_set_stby_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    
    for (size_t j = 0; j < ARRAY_SIZE(hfclock_desc); j++) {
        if (strcmp(argv[1], hfclock_desc[j].name) == 0) {
            g_off_profile_wr.stby_clk_src = hfclock_desc[j].value;
            found = true;
            break;
        }
    }   
    
    if (!found) {
        shell_error(shell, "Unknown source: %s", argv[1]);
    }
    else    
        shell_print(shell, "stby_clk_src = %u", g_off_profile_wr.stby_clk_src);

    return 0;
}

static int cmd_set_stby_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    
    for (size_t j = 0; j < ARRAY_SIZE(scaled_clk_freq_desc); j++) {
        if (strcmp(argv[1], scaled_clk_freq_desc[j].name) == 0) {
            g_off_profile_wr.stby_clk_freq = scaled_clk_freq_desc[j].value;
            found = true;
            break;
        }
    }   
    
    if (!found) {
        shell_error(shell, "Unknown freq: %s", argv[1]);
    }
    else    
        shell_print(shell, "stby_clk_freq = %u", g_off_profile_wr.stby_clk_freq);

    return 0;
}

static uint32_t parse_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    uint32_t mask = 0;

    for (size_t i = 1; i < argc; i++) {
        bool found = false;

        for (size_t j = 0; j < ARRAY_SIZE(memory_block_desc); j++) {
            if (strcmp(argv[i], memory_block_desc[j].name) == 0) 
            {
                // mask |= (1 << memory_block_desc[j].mask);   // OR operation
                if (strcmp(argv[i], "none") == 0)
                {
                    mask = 0;
                    found = true;
                    break;
                }                
                mask |= memory_block_desc[j].mask;          // OR operation
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown mem block: %s", argv[i]);
        }
    }

    return mask;
}

static int cmd_set_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set memory_blocks <block...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.memory_blocks;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(memory_block_desc); j++) {
            if (strcmp(arg, memory_block_desc[j].name) == 0) {
                uint32_t m = memory_block_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown mem block: %s", argv[i]);
        }
    }

    g_off_profile_wr.memory_blocks = mask_cur;
    shell_print_bits(shell, "Memory blocks",
                    g_off_profile_wr.memory_blocks, memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));
    return 0;
}

static int cmd_set_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set ip_clock_gating <mask>\n" \
                    "Prefixes: +<hex> to set bits, -<hex> to clear bits, <hex> to set bits, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.ip_clock_gating;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        uint32_t v = strtoul(arg, NULL, 0);
        if (clear) {
            mask_cur &= ~v;
        } else {
            mask_cur |= v;
        }
    }

    g_off_profile_wr.ip_clock_gating = mask_cur;
    shell_print(shell, "ip_clock_gating = 0x%08X", g_off_profile_wr.ip_clock_gating);
    return 0;
}

static int cmd_set_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set phy_pwr_gating <mask>\n" \
                    "Prefixes: +<hex> to set bits, -<hex> to clear bits, <hex> to set bits, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.phy_pwr_gating;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        uint32_t v = strtoul(arg, NULL, 0);
        if (clear) {
            mask_cur &= ~v;
        } else {
            mask_cur |= v;
        }
    }

    g_off_profile_wr.phy_pwr_gating = mask_cur;
    shell_print(shell, "phy_pwr_gating = 0x%08X", g_off_profile_wr.phy_pwr_gating);
    return 0;
}

static int cmd_set_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    
    for (size_t j = 0; j < ARRAY_SIZE(ioflex_mode_desc); j++) {
        if (strcmp(argv[1], ioflex_mode_desc[j].name) == 0) {
            g_off_profile_wr.vdd_ioflex_3V3 = ioflex_mode_desc[j].value;
            found = true;
            break;
        }
    }   
    
    if (!found) {
        shell_error(shell, "Unknown mode: %s", argv[1]);
    }
    else    
        shell_print(shell, "vdd_ioflex_3V3 = %u", g_off_profile_wr.vdd_ioflex_3V3);

    return 0;
}

static uint32_t parse_wakeup_events(const struct shell *shell, size_t argc, char **argv)
{
    uint32_t mask = 0;

    for (size_t i = 1; i < argc; i++) {
        bool found = false;

        for (size_t j = 0; j < ARRAY_SIZE(wake_event_desc); j++) {
            if (strcmp(argv[i], wake_event_desc[j].name) == 0) 
            {
                if (strcmp(argv[i], "none") == 0)
                {
                    mask = 0;
                    found = true;
                    break;
                }                
                // mask |= (1 << wake_event_desc[j].mask);  // OR operation
                mask |= wake_event_desc[j].mask;            // OR operation
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown wakeup event: %s", argv[i]);
        }
    }

    return mask;
}

static int cmd_set_wakeup_events(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set wakeup_events <event...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.wakeup_events;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(wake_event_desc); j++) {
            if (strcmp(arg, wake_event_desc[j].name) == 0) {
                uint32_t m = wake_event_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown wakeup event: %s", argv[i]);
        }
    }

    g_off_profile_wr.wakeup_events = mask_cur;
    shell_print(shell, "Wakeup Events mask: 0x%08x", g_off_profile_wr.wakeup_events);
    shell_print_bits(shell, "Wakeup events",
                    g_off_profile_wr.wakeup_events, wake_event_desc,
                    ARRAY_SIZE(wake_event_desc));
    return 0;
}

static uint32_t parse_ewic_cfg(const struct shell *shell, size_t argc, char **argv)
{
    uint32_t mask = 0;

    for (size_t i = 1; i < argc; i++) {
        bool found = false;

        for (size_t j = 0; j < ARRAY_SIZE(ewic_desc); j++) {
            if (strcmp(argv[i], ewic_desc[j].name) == 0) 
            {
                if (strcmp(argv[i], "none") == 0)
                {
                    mask = 0;
                    found = true;
                    break;
                }
                // mask |= (1 << ewic_desc[j].mask);  // OR operation
                mask |= ewic_desc[j].mask;            // OR operation
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown EWIC cfg: %s", argv[i]);
        }
    }

    return mask;
}

static int cmd_set_ewic_cfg(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: offp set ewic_cfg <cfg...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    off_profile_t cur;
    ret = se_service_get_off_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.ewic_cfg;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(ewic_desc); j++) {
            if (strcmp(arg, ewic_desc[j].name) == 0) {
                uint32_t m = ewic_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown EWIC cfg: %s", argv[i]);
        }
    }

    g_off_profile_wr.ewic_cfg = mask_cur;
    shell_print(shell, "EWIC cfg mask: 0x%08x", g_off_profile_wr.ewic_cfg);
    shell_print_bits(shell, "EWIC cfg",
                    g_off_profile_wr.ewic_cfg, ewic_desc,
                    ARRAY_SIZE(ewic_desc));
    return 0;
}

static int cmd_set_vtor_address(const struct shell *shell, size_t argc, char **argv)
{
    g_off_profile_wr.vtor_address = strtoul(argv[1], NULL, 0);
    shell_print(shell, "vtor_address = 0x%08X", g_off_profile_wr.vtor_address);
    return 0;
}

static int cmd_set_vtor_address_ns(const struct shell *shell, size_t argc, char **argv)
{
    g_off_profile_wr.vtor_address_ns = strtoul(argv[1], NULL, 0);
    shell_print(shell, "vtor_address_ns = 0x%08X", g_off_profile_wr.vtor_address_ns);
    return 0;
}

static int cmd_apply_off_profile(const struct shell *shell, size_t argc, char **argv)
{
    int ret;

    /* If no extra argument, preserve existing behavior: apply staged profile */
    if (argc < 2) {
        shell_print(shell, "Applying the OFF profile...");    
        ret = se_service_set_off_cfg(&g_off_profile_wr); // offp write
        __ASSERT(ret == 0, "SE: set_off_cfg failed = %d", ret);

        ret = se_service_get_off_cfg(&g_off_profile_rd); // offp
        __ASSERT(ret == 0, "SE: get_off_cfg failed = %d", ret);

        shell_print(shell, "Verify the applied OFF profile...");    
        shell_print_off_profile(shell, &g_off_profile_rd);

        // shell_print(shell, "\n=== Debug Power & Clock Settings ====");
        // debug_pwr_print(shell);
        // DEBUG_frequencies(shell);

        // se_service_se_sleep_req(0);         // Amol: Turn off SE.
        // app_pm_lock_deeper_states(false);   // false

        return 0;
    }

    /* If an argument is provided, attempt to parse it as either an integer index
     * or one of the enum names (case-insensitive). We accept numeric indexes
     * (0..AIPM_POWER_MODE_COUNT-1) or textual names like "AIPM_GOMODE1" or
     * simpler variants (gomode1, stopmode3).
     */
    const char *arg = argv[1];

    /* Try numeric parse first */
    char *endptr = NULL;
    long idx = strtol(arg, &endptr, 0);
    if (endptr != arg && idx >= 0 && idx < AIPM_POWER_MODE_COUNT) {
        return aipm_apply_off_profile_mode(shell, (AIPM_POWER_MODE)idx);
    }

    /* Try to match known enum textual forms (case-insensitive, allow without prefix)
     * We'll compare against the canonical names defined in aipm_profiles.h.
     */
    /* Simple mapping: compare lowercased arg with known names */
    char lower[64];
    size_t i;
    for (i = 0; i < sizeof(lower) - 1 && arg[i]; i++) {
        lower[i] = tolower((unsigned char)arg[i]);
    }
    lower[i] = '\0';

    /* Try prefix-less matches like gomode1, readymode1_with_systop, stopmode3 */
    for (int m = 0; m < AIPM_POWER_MODE_COUNT; m++) {
        const char *ename = NULL;
        switch ((AIPM_POWER_MODE)m) {
        case AIPM_GOMODE1: ename = "gomode1"; break;
        case AIPM_GOMODE3: ename = "gomode3"; break;
        case AIPM_GOMODE4: ename = "gomode4"; break;
        case AIPM_READYMODE1_WITH_SYSTOP: ename = "readymode1_with_systop"; break;
        case AIPM_READYMODE1_WITHOUT_SYSTOP: ename = "readymode1_without_systop"; break;
        case AIPM_READY2: ename = "ready2"; break;
        case AIPM_STANDBYMODE: ename = "standbymode"; break;
        case AIPM_STOPMODE1: ename = "stopmode1"; break;
        case AIPM_STOPMODE2: ename = "stopmode2"; break;
        case AIPM_STOPMODE3: ename = "stopmode3"; break;
        case AIPM_STOPMODE4: ename = "stopmode4"; break;
        case AIPM_STOPMODE5: ename = "stopmode5"; break;
        default: ename = NULL; break;
        }

        if (ename && strcmp(lower, ename) == 0) {
            return aipm_apply_off_profile_mode(shell, (AIPM_POWER_MODE)m);
        }
    }

    shell_error(shell, "Unknown mode: %s", arg);
    return -EINVAL;
}

static int cmd_offp_help(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(shell, "offp - OFF profile configuration commands:");
    shell_print(shell, "  offp get <param>        - Show current applied OFF param");
    shell_print(shell, "  offp set <param> <...>  - Stage OFF param (use 'offp apply' to write)");
    shell_print(shell, "  offp list               - List available parameters/values");
    shell_print(shell, "  offp apply              - Apply OFF profile. No-arg = apply staged profile; 'offp apply <mode>' = apply canonical OFF mode by index/name");
    shell_print(shell, "  offp modes              - List available AIPM modes");
    shell_print(shell, "Notes: For bitfields accept +name to set, -name to clear, 'none' to clear all.");
    return 0;
}

static int cmd_apply_run_profile(const struct shell *shell, size_t argc, char **argv)
{
    int ret;

    /* Preserve existing behavior when no mode argument is provided */
    if (argc < 2) {
        shell_print(shell, "Applying the RUN profile...");    
        // shell_print_run_profile(shell, &g_run_profile_wr);     
        
        float ratio = cpu_clk_freq_ratio_to_160mhz(g_run_profile_wr.cpu_clk_freq);
        shell_print(shell, "Baudrate ratio based on CPU clock freq: %f", ratio);
        uint32_t new_baudrate = (uint32_t)(115200*ratio);
        shell_print(shell, "New Baudrate: %u", new_baudrate);

        ret = se_service_set_run_cfg(&g_run_profile_wr); // runp write
        __ASSERT(ret == 0, "SE: set_run_cfg failed = %d", ret);

        ret = se_service_get_run_cfg(&g_run_profile_rd); // runp read-back
        __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);
        
        lpuart_set_baudrate(new_baudrate); // Match baudrate to HFRC = 76.8MHz.
        
        shell_print(shell, "Verify the applied RUN profile...");    
        shell_print_run_profile(shell, &g_run_profile_rd);

        cmd_apply_off_profile(shell, 0, NULL); // Apply OFF profile with default settings for the mode.

        shell_print(shell, "\n=== Debug Power & Clock Settings ====");
        debug_pwr_print(shell);
        DEBUG_frequencies(shell);

        // ------------- Experimental-----------------
        // //disabling the systop in host reg
        // uint32_t regdata = sys_read32(HOST_BSYS_PWR_REQ);
        // regdata &= 0;
        // sys_write32(regdata, (HOST_BSYS_PWR_REQ));

        // // ------------- Experimental-----------------
        // uint32_t reg = sys_read32(MRAM_LDO_REG);
        // reg &= ~(1U << MRAM_LDO_BIT);
        // sys_write32(reg, MRAM_LDO_REG);
        //--------------------------------------------

        se_service_se_sleep_req(0);         // Amol: Turn off SE.        
        k_busy_wait(200);  // ~200 microseconds (busy wait)
        k_sleep(K_MSEC(1));    // ~1 millisecond, scheduler-friendly

        app_pm_lock_deeper_states(false);   // false        

        // ------------- Experimental-----------------

        // Following items are not available in Zephyr PM framework.

        // /* Disable the MRAM LDO */
        // *((volatile uint32_t *)0x1A60A03C) &= ~(1U << 5);   // Experimental 

        // __disable_irq();
        // pm_core_enter_deep_sleep();
        // __enable_irq();

        // __disable_irq();
        // pm_core_enter_deep_sleep_request_subsys_off();
        // __enable_irq();

        return 0;
    }

    /* If argument present, parse as numeric index or textual mode and call helper */
    const char *arg = argv[1];
    char *endptr = NULL;
    long idx = strtol(arg, &endptr, 0);
    if (endptr != arg && idx >= 0 && idx < AIPM_POWER_MODE_COUNT) {
        return aipm_apply_run_profile_mode(shell, (AIPM_POWER_MODE)idx);
    }

    char lower[64];
    size_t i;
    for (i = 0; i < sizeof(lower) - 1 && arg[i]; i++) {
        lower[i] = tolower((unsigned char)arg[i]);
    }
    lower[i] = '\0';

    for (int m = 0; m < AIPM_POWER_MODE_COUNT; m++) {
        const char *ename = NULL;
        switch ((AIPM_POWER_MODE)m) {
        case AIPM_GOMODE1: ename = "gomode1"; break;
        case AIPM_GOMODE3: ename = "gomode3"; break;
        case AIPM_GOMODE4: ename = "gomode4"; break;
        case AIPM_READYMODE1_WITH_SYSTOP: ename = "readymode1_with_systop"; break;
        case AIPM_READYMODE1_WITHOUT_SYSTOP: ename = "readymode1_without_systop"; break;
        case AIPM_READY2: ename = "ready2"; break;
        case AIPM_STANDBYMODE: ename = "standbymode"; break;
        case AIPM_STOPMODE1: ename = "stopmode1"; break;
        case AIPM_STOPMODE2: ename = "stopmode2"; break;
        case AIPM_STOPMODE3: ename = "stopmode3"; break;
        case AIPM_STOPMODE4: ename = "stopmode4"; break;
        case AIPM_STOPMODE5: ename = "stopmode5"; break;
        default: ename = NULL; break;
        }

        if (ename && strcmp(lower, ename) == 0) {
            return aipm_apply_run_profile_mode(shell, (AIPM_POWER_MODE)m);
        }
    }

    shell_error(shell, "Unknown mode: %s", arg);
    return -EINVAL;
}

static int cmd_runp_help(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(shell, "runp - RUN profile configuration commands:");
    shell_print(shell, "  runp get <param>        - Show current applied RUN param");
    shell_print(shell, "  runp set <param> <...>  - Stage RUN param (use 'runp apply' to write)");
    shell_print(shell, "  runp list               - List available parameters/values");
    shell_print(shell, "  runp apply              - Apply RUN profile. No-arg = apply staged profile; 'runp apply <mode>' = apply canonical RUN mode by index/name");
    shell_print(shell, "  runp modes              - List available AIPM modes");
    shell_print(shell, "Notes: For bitfields accept +name to set, -name to clear, 'none' to clear all.");
    return 0;
}

//--------------------------------------------------------------------------------
static int cmd_list_power_domains(const struct shell *shell, size_t argc, char **argv)
{    
    shell_print(shell, "Available power_domains:");
    for (size_t i = 0; i < ARRAY_SIZE(power_domain_desc); i++) 
    {
        shell_print(shell, "  %s", power_domain_desc[i].name);
    }
    return 0;
}

/* 2. DCDC Voltage */
static int cmd_list_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "DCDC Voltage (mV):");
    shell_print(shell, "  800");
    shell_print(shell, "  825");
    shell_print(shell, "  850");
    return 0;
}

/* 3. DCDC Mode */
static int cmd_list_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "DCDC Mode:");
    // shell_print(shell, "  PWM");
    // shell_print(shell, "  PFM");
    for (size_t i = 0; i < ARRAY_SIZE(dcdc_mode_desc); i++) 
    {
        shell_print(shell, "  %s", dcdc_mode_desc[i].name);
    }    
    return 0;
}

/* 4. AON Clock Source */
static int cmd_list_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "AON Clock Sources:");
    // shell_print(shell, "  RC Oscillator");
    // shell_print(shell, "  Crystal");
    for (size_t i = 0; i < ARRAY_SIZE(lfclock_desc); i++) 
    {
        shell_print(shell, "  %s", lfclock_desc[i].name);
    }     
    return 0;
}

/* 5. STBY Clock Source */
static int cmd_list_stby_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "STBY Clock Sources:");
    // shell_print(shell, "  RC");
    // shell_print(shell, "  XTAL");
    for (size_t i = 0; i < ARRAY_SIZE(hfclock_desc); i++) 
    {
        shell_print(shell, "  %s", hfclock_desc[i].name);
    }     
    return 0;
}

/* 6. STBY Clock Frequency */
static int cmd_list_stby_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "STBY Clock Frequencies:");
    // shell_print(shell, "  32 kHz");
    // shell_print(shell, "  1 MHz");
    for (size_t i = 0; i < ARRAY_SIZE(scaled_clk_freq_desc); i++) 
    {
        shell_print(shell, "  %s", scaled_clk_freq_desc[i].name);
    } 
    return 0;
}

/* 7. Memory Blocks */
static int cmd_list_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "Memory Blocks:");
    // shell_print(shell, "  SRAM0");
    // shell_print(shell, "  SRAM1");
    for (size_t i = 0; i < ARRAY_SIZE(memory_block_desc); i++) 
    {
        shell_print(shell, "  %s", memory_block_desc[i].name);
    } 
    return 0;
}

/* 8. IP Clock Gating */
static int cmd_list_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "IP Clock Gating:");
    // shell_print(shell, "  UART: Enabled");
    // shell_print(shell, "  SPI: Disabled");
    // for (size_t i = 0; i < ARRAY_SIZE(dcdc_mode_desc); i++) 
    // {
    //     shell_print(shell, "  %s", dcdc_mode_desc[i].name);
    // }     
    return 0;
}

/* 9. PHY Power Gating */
static int cmd_list_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "PHY Power Gating:");
    // shell_print(shell, "  PHY0: ON");
    // shell_print(shell, "  PHY1: OFF");
    // for (size_t i = 0; i < ARRAY_SIZE(dcdc_mode_desc); i++) 
    // {
    //     shell_print(shell, "  %s", dcdc_mode_desc[i].name);
    // }     
    return 0;
}

/* 10. VDD_IOFLEX_3V3 */
static int cmd_list_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "VDD_IOFLEX_3V3:");
    // shell_print(shell, "  Enabled");
    for (size_t i = 0; i < ARRAY_SIZE(ioflex_mode_desc); i++) 
    {
        shell_print(shell, "  %s", ioflex_mode_desc[i].name);
    }     
    return 0;
}

/* 11. Wakeup Events */
static int cmd_list_wakeup_events(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "Wakeup Events:");
    // shell_print(shell, "  GPIO");
    // shell_print(shell, "  RTC");
    for (size_t i = 0; i < ARRAY_SIZE(wake_event_desc); i++) 
    {
        shell_print(shell, "  %s", wake_event_desc[i].name);
    }     
    return 0;
}

/* 12. EWIC Config */
static int cmd_list_ewic_cfg(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "EWIC Configuration:");
    // shell_print(shell, "  Enabled");
    for (size_t i = 0; i < ARRAY_SIZE(ewic_desc); i++) 
    {
        shell_print(shell, "  %s", ewic_desc[i].name);
    }     
    return 0;
}

/* 13. VTOR Address */
static int cmd_list_vtor_address(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "VTOR Address:");
    shell_print(shell, "  0x00000000");
    return 0;
}

/* 14. VTOR Address NS */
static int cmd_list_vtor_address_ns(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(shell, "VTOR Address (Non-Secure):");
    shell_print(shell, "  0x10000000");
    return 0;
}

//--------------------------------------------------------------------------------
static int cmd_list_off_modes(const struct shell *shell, size_t argc, char **argv)
{
    static struct { AIPM_POWER_MODE m; const char *name; } off_modes[] = {
        { AIPM_STANDBYMODE, "standbymode" },
        { AIPM_STOPMODE1,   "stopmode1"   },
        { AIPM_STOPMODE2,   "stopmode2"   },
        { AIPM_STOPMODE3,   "stopmode3"   },
        { AIPM_STOPMODE4,   "stopmode4"   },
        { AIPM_STOPMODE5,   "stopmode5"   },
    };

    /* Optional usage: offp modes <index|name>
     * - no arg: list available off modes
     * - arg: print the canonical profile for the selected mode
     */
    if (argc > 1) {
        // Try to parse as index
        if (argc > 1) {
            int found = -1;
            // Try to match by name
            for (size_t i = 0; i < sizeof(off_modes)/sizeof(off_modes[0]); i++) {
                if (strcmp(argv[1], off_modes[i].name) == 0) {
                    found = off_modes[i].m;
                    break;
                }
            }
            if (found == -1) {
                // Try as enum value
                char *endptr;
                long val = strtol(argv[1], &endptr, 0);
                if (*endptr == '\0' && val >= 0 && val < AIPM_POWER_MODE_COUNT) {
                    // Check if this enum value is in our off_modes list
                    for (size_t i = 0; i < sizeof(off_modes)/sizeof(off_modes[0]); i++) {
                        if (off_modes[i].m == val) {
                            found = (int)val;
                            break;
                        }
                    }
                }
            }
            if (found >= 0) {
                // Find the name for display
                const char *name = NULL;
                for (size_t i = 0; i < sizeof(off_modes)/sizeof(off_modes[0]); i++) {
                    if (off_modes[i].m == found) { name = off_modes[i].name; break; }
                }
                shell_print(shell, "OFF mode %d : %s", found, name ? name : "<unknown>");
                const off_profile_t *offp = aipm_get_off_profile((AIPM_POWER_MODE)found);
                if (offp) {
                    shell_print_off_profile(shell, offp);
                } else {
                    shell_error(shell, "Profile not found.");
                }
                return 0;
            } else {
                shell_error(shell, "Unknown mode: %s", argv[1]);
                return -EINVAL;
            }
        }
    }

    // No arg: list available off modes
    shell_print(shell, "Available OFF modes (index : name):");
    for (size_t i = 0; i < sizeof(off_modes)/sizeof(off_modes[0]); i++) {
        shell_print(shell, "  %d : %s", off_modes[i].m, off_modes[i].name);
    }
    
    return 0;

#if 0        
    ARG_UNUSED(argv);
    shell_print(shell, "Available OFF modes (index : name):");
    shell_print(shell, "  %2d : %s", AIPM_STANDBYMODE, "standbymode");
    shell_print(shell, "  %2d : %s", AIPM_STOPMODE1, "stopmode1");
    shell_print(shell, "  %2d : %s", AIPM_STOPMODE2, "stopmode2");
    shell_print(shell, "  %2d : %s", AIPM_STOPMODE3, "stopmode3");
    shell_print(shell, "  %2d : %s", AIPM_STOPMODE4, "stopmode4");
    shell_print(shell, "  %2d : %s", AIPM_STOPMODE5, "stopmode5");
    return 0;
#endif     
}

static int cmd_list_run_modes(const struct shell *shell, size_t argc, char **argv)
{
    /* Optional usage: runp modes <index|name>
     * - no arg: list available run modes
     * - arg: print the canonical profile for the selected mode
     */
    struct { AIPM_POWER_MODE m; const char *name; } run_modes[] = {
        { AIPM_GOMODE1, "gomode1" },
        { AIPM_GOMODE3, "gomode3" },
        { AIPM_GOMODE4, "gomode4" },
        { AIPM_READYMODE1_WITH_SYSTOP, "readymode1_with_systop" },
        { AIPM_READYMODE1_WITHOUT_SYSTOP, "readymode1_without_systop" },
        { AIPM_READY2, "ready2" },
    };

    if (argc > 1) {
        /* user requested a specific mode */
        const char *arg = argv[1];
        int found = -1;
        /* try parse as number first */
        char *endptr = NULL;
        long v = strtol(arg, &endptr, 0);
        if (endptr != arg && *endptr == '\0') {
            if (v >= 0 && v < AIPM_POWER_MODE_COUNT) {
                /* ensure it's one of the run_modes we expose */
                for (size_t i = 0; i < sizeof(run_modes)/sizeof(run_modes[0]); i++) {
                    if (run_modes[i].m == (AIPM_POWER_MODE)v) { found = (int)v; break; }
                }
            }
        } else {
            /* treat as short-name */
            for (size_t i = 0; i < sizeof(run_modes)/sizeof(run_modes[0]); i++) {
                if (strcmp(arg, run_modes[i].name) == 0) { found = (int)run_modes[i].m; break; }
            }
        }

        if (found < 0) {
            shell_error(shell, "Unknown run mode: %s", arg);
            return -EINVAL;
        }

        const run_profile_t *p = aipm_get_run_profile((AIPM_POWER_MODE)found);
        if (!p) {
            shell_error(shell, "No canonical profile for mode %d", found);
            return -ENOENT;
        }

        shell_print(shell, "Mode %d (%s) parameters:", found, run_modes[0].name);
        shell_print_run_profile(shell, p);
        return 0;
    }

    /* no arg: list available run modes */
    shell_print(shell, "Available RUN modes (index : name):");
    for (size_t i = 0; i < sizeof(run_modes)/sizeof(run_modes[0]); i++) {
        shell_print(shell, "  %2d : %s", run_modes[i].m, run_modes[i].name);
    }
    return 0;
}

SHELL_CMD_REGISTER(GET_RUN, NULL, "GET aiPM RUN profile", cmd_get_run_prof);
SHELL_CMD_REGISTER(GET_OFF, NULL, "GET aiPM OFF profile", cmd_get_off_prof);

// SHELL_CMD_REGISTER(SET_RUN, NULL, "SET aiPM RUN profile", cmd_set_run_prof);
// SHELL_CMD_REGISTER(SET_OFF, NULL, "SET aiPM OFF profile", cmd_set_off_prof);

SHELL_STATIC_SUBCMD_SET_CREATE(off_profile_cmds_get,
    SHELL_CMD(power_domains, NULL, "Get power domains", cmd_get_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "Get DCDC voltage",  cmd_get_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "Get DCDC mode",     cmd_get_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "Get AON Clk src",   cmd_get_aon_clk_src),
    SHELL_CMD(stby_clk_src,  NULL, "Get STBY Clk src",  cmd_get_stby_clk_src),
    SHELL_CMD(stby_clk_freq, NULL, "Get STBY Clk freq", cmd_get_stby_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "Get Memory Blocks", cmd_get_memory_blocks),
    SHELL_CMD(ip_clk_gating, NULL, "Get IP Clk gating", cmd_get_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "Get PHY Pwr gating",cmd_get_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "Get VDD_IOFLEX_3V3",cmd_get_vdd_ioflex_3v3),
    SHELL_CMD(wakeup_events, NULL, "Get Wakeup Events", cmd_get_wakeup_events),
    SHELL_CMD(ewic_cfg,      NULL, "Get EWIC cfg",      cmd_get_ewic_cfg),
    SHELL_CMD(vtor_addr,     NULL, "Get VTOR address",  cmd_get_vtor_address),
    SHELL_CMD(vtor_addr_ns,  NULL, "Get VTOR address NS",  cmd_get_vtor_address_ns),    
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(off_profile_cmds_set,
    SHELL_CMD(power_domains, NULL, "Set power domains", cmd_set_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "Set DCDC voltage",  cmd_set_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "Set DCDC mode",     cmd_set_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "Set AON Clk src",   cmd_set_aon_clk_src),
    SHELL_CMD(stby_clk_src,  NULL, "Set STBY Clk src",  cmd_set_stby_clk_src),
    SHELL_CMD(stby_clk_freq, NULL, "Set STBY Clk freq", cmd_set_stby_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "Set Memory Blocks", cmd_set_memory_blocks),
    SHELL_CMD(ip_clk_gating, NULL, "Set IP Clk gating", cmd_set_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "Set PHY Pwr gating",cmd_set_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "Set VDD_IOFLEX_3V3",cmd_set_vdd_ioflex_3v3),
    SHELL_CMD(wakeup_events, NULL, "Set Wakeup Events", cmd_set_wakeup_events),
    SHELL_CMD(ewic_cfg,      NULL, "Set EWIC cfg",      cmd_set_ewic_cfg),
    SHELL_CMD(vtor_addr,     NULL, "Set VTOR address",  cmd_set_vtor_address),
    SHELL_CMD(vtor_addr_ns,  NULL, "Set VTOR address NS",  cmd_set_vtor_address_ns),
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(off_profile_cmds_list,
    SHELL_CMD(power_domains, NULL, "List power domains", cmd_list_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "List DCDC voltage",  cmd_list_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "List DCDC mode",     cmd_list_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "List AON Clk src",   cmd_list_aon_clk_src),
    SHELL_CMD(stby_clk_src,  NULL, "List STBY Clk src",  cmd_list_stby_clk_src),
    SHELL_CMD(stby_clk_freq, NULL, "List STBY Clk freq", cmd_list_stby_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "List Memory Blocks", cmd_list_memory_blocks),
    SHELL_CMD(ip_clk_gating, NULL, "List IP Clk gating", cmd_list_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "List PHY Pwr gating",cmd_list_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "List VDD_IOFLEX_3V3",cmd_list_vdd_ioflex_3v3),    
    SHELL_CMD(wakeup_events, NULL, "List Wakeup Events", cmd_list_wakeup_events),
    SHELL_CMD(ewic_cfg,      NULL, "List EWIC cfg",      cmd_list_ewic_cfg),
    SHELL_CMD(vtor_addr,     NULL, "List VTOR address",  cmd_list_vtor_address),
    SHELL_CMD(vtor_addr_ns,  NULL, "List VTOR address NS",  cmd_list_vtor_address_ns),
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(off_profile_cmds,                                        // Sub-commands. "get/set/list"
    SHELL_CMD(get,  &off_profile_cmds_get, "Get Off profile params", cmd_off_profile_get),
    SHELL_CMD(set,  &off_profile_cmds_set, "Set Off profile params", cmd_off_profile_set),
    SHELL_CMD(list, &off_profile_cmds_list, "List Off profile params", cmd_off_profile_list),    
    // SHELL_CMD(modes, NULL, "List AIPM modes", cmd_list_off_modes),
    SHELL_CMD(modes, NULL, "List available OFF modes or show parameters for a mode (usage: offp modes [index|name])", cmd_list_off_modes),
    SHELL_CMD(help,          NULL, "Help for Off profile commands", cmd_offp_help),
    SHELL_CMD(apply,         NULL, "Apply OFF profile (no-arg: staged; with <mode>: apply canonical OFF mode)", cmd_apply_off_profile),
    SHELL_SUBCMD_SET_END
);

// SHELL_CMD_REGISTER(CFG_OFFP, &off_profile_cmds_set, "Off profile configuration", NULL);
SHELL_CMD_REGISTER(offp, &off_profile_cmds, "Off profile configuration", NULL);     // ROOT Command. "cfg_off"

/* --- Run profile per-parameter wrappers --- */
static int cmd_run_get_power_domains(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_bits(shell, "Power Domains",
                     runp.power_domains, power_domain_desc,
                     ARRAY_SIZE(power_domain_desc));
    return 0;
}

static int cmd_run_set_power_domains(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: runp set power_domains <domain...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    run_profile_t cur;
    /* Read current RUN profile so we perform read-modify-write */
    ret = se_service_get_run_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_run_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.power_domains;

    /* Process args: allow +NAME to set bit, -NAME to clear bit, NAME to set bit, 'none' clears all */
    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(power_domain_desc); j++) {
            if (strcmp(arg, power_domain_desc[j].name) == 0) {
                uint32_t m = power_domain_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown domain: %s", argv[i]);
        }
    }

    g_run_profile_wr.power_domains = mask_cur;
    shell_print_bits(shell, "Power Domains",
                     g_run_profile_wr.power_domains, power_domain_desc,
                     ARRAY_SIZE(power_domain_desc));
    return 0;
}

static int cmd_run_list_power_domains(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    return cmd_list_power_domains(shell, 0, NULL);
}

static int cmd_run_get_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print(shell, "DCDC Voltage: %u mV", runp.dcdc_voltage);
    return 0;
}

static int cmd_run_set_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: runp set dcdc_voltage <mV>");
        return -EINVAL;
    }

    g_run_profile_wr.dcdc_voltage = strtoul(argv[1], NULL, 0);
    shell_print(shell, "dcdc_voltage = %u mV", g_run_profile_wr.dcdc_voltage);
    return 0;
}

static int cmd_run_list_dcdc_voltage(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_dcdc_voltage(shell, argc, argv);
}

static int cmd_run_get_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                 "DCDC Mode",
                 runp.dcdc_mode,
                 dcdc_mode_desc,
                 ARRAY_SIZE(dcdc_mode_desc));
    return 0;
}

static int cmd_run_set_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set dcdc_mode <mode>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(dcdc_mode_desc); j++) {
        if (strcmp(argv[1], dcdc_mode_desc[j].name) == 0) {
            g_run_profile_wr.dcdc_mode = dcdc_mode_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown mode: %s", argv[1]);
    } else {
        shell_print(shell, "dcdc_mode = %u", g_run_profile_wr.dcdc_mode);
    }
    return 0;
}

static int cmd_run_list_dcdc_mode(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_dcdc_mode(shell, argc, argv);
}

static int cmd_run_get_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                 "AON clk src",
                 runp.aon_clk_src,
                 lfclock_desc,
                 ARRAY_SIZE(lfclock_desc));
    return 0;
}

static int cmd_run_set_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set aon_clk_src <src>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(lfclock_desc); j++) {
        if (strcmp(argv[1], lfclock_desc[j].name) == 0) {
            g_run_profile_wr.aon_clk_src = lfclock_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown source: %s", argv[1]);
    } else {
        shell_print(shell, "aon_clk_src = %u", g_run_profile_wr.aon_clk_src);
    }
    return 0;
}

static int cmd_run_list_aon_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_aon_clk_src(shell, argc, argv);
}

static int cmd_run_get_run_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                 "Run Clock Src",
                 runp.run_clk_src,
                 hfclock_desc,
                 ARRAY_SIZE(hfclock_desc));
    return 0;
}

static int cmd_run_set_run_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set run_clk_src <src>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(hfclock_desc); j++) {
        if (strcmp(argv[1], hfclock_desc[j].name) == 0) {
            g_run_profile_wr.run_clk_src = hfclock_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown source: %s", argv[1]);
    } else {
        shell_print(shell, "run_clk_src = %u", g_run_profile_wr.run_clk_src);
    }
    return 0;
}

static int cmd_run_list_run_clk_src(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_stby_clk_src(shell, argc, argv);
}

static int cmd_run_get_cpu_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                 "CPU Clk",
                 runp.cpu_clk_freq,
                 clock_frequency_desc,
                 ARRAY_SIZE(clock_frequency_desc));
    return 0;
}

static int cmd_run_set_cpu_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set cpu_clk_freq <freq>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(clock_frequency_desc); j++) {
        if (strcmp(argv[1], clock_frequency_desc[j].name) == 0) {
            g_run_profile_wr.cpu_clk_freq = clock_frequency_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown freq: %s", argv[1]);
    } else {
        shell_print(shell, "cpu_clk_freq = %u", g_run_profile_wr.cpu_clk_freq);
    }
    return 0;
}

static int cmd_run_list_cpu_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(shell, "CPU Clock Frequencies:");
    for (size_t i = 0; i < ARRAY_SIZE(clock_frequency_desc); i++) {
        shell_print(shell, "  %s", clock_frequency_desc[i].name);
    }
    return 0;
}

static int cmd_run_get_scaled_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                    "Scaled Clks",
                    runp.scaled_clk_freq,
                    scaled_clk_freq_desc,
                    ARRAY_SIZE(scaled_clk_freq_desc));
    return 0;
}

static int cmd_run_set_scaled_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set scaled_clk_freq <freq>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(scaled_clk_freq_desc); j++) {
        if (strcmp(argv[1], scaled_clk_freq_desc[j].name) == 0) {
            g_run_profile_wr.scaled_clk_freq = scaled_clk_freq_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown freq: %s", argv[1]);
    } else {
        shell_print(shell, "scaled_clk_freq = %u", g_run_profile_wr.scaled_clk_freq);
    }
    return 0;
}

static int cmd_run_list_scaled_clk_freq(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_stby_clk_freq(shell, argc, argv);
}

static int cmd_run_get_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_bits(shell, "Memory blocks",
                    runp.memory_blocks, memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));
    return 0;
}

static int cmd_run_set_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: runp set memory_blocks <block...>\n" \
                    "Prefixes: +name to set, -name to clear, name to set, none to clear all");
        return -EINVAL;
    }

    int ret;
    run_profile_t cur;
    /* Read current RUN profile so we perform read-modify-write */
    ret = se_service_get_run_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_run_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.memory_blocks;

    /* Process args: allow +NAME to set bit, -NAME to clear bit, NAME to set bit, 'none' clears all */
    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        bool found = false;
        for (size_t j = 0; j < ARRAY_SIZE(memory_block_desc); j++) {
            if (strcmp(arg, memory_block_desc[j].name) == 0) {
                uint32_t m = memory_block_desc[j].mask;
                if (clear) {
                    mask_cur &= ~m;
                } else {
                    mask_cur |= m;
                }
                found = true;
                break;
            }
        }

        if (!found) {
            shell_error(shell, "Unknown mem block: %s", argv[i]);
        }
    }

    g_run_profile_wr.memory_blocks = mask_cur;
    shell_print_bits(shell, "Memory blocks",
                    g_run_profile_wr.memory_blocks, memory_block_desc,
                    ARRAY_SIZE(memory_block_desc));
    return 0;
}

static int cmd_run_list_memory_blocks(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_memory_blocks(shell, argc, argv);
}

static int cmd_run_get_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print(shell, "IP clock gating: 0x%08x", runp.ip_clock_gating);
    return 0;
}

static int cmd_run_set_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: runp set ip_clock_gating <mask>\n" \
                    "Prefixes: +<hex> to set bits, -<hex> to clear bits, <hex> to set bits, none to clear all");
        return -EINVAL;
    }

    int ret;
    run_profile_t cur;
    ret = se_service_get_run_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_run_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.ip_clock_gating;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        uint32_t v = strtoul(arg, NULL, 0);
        if (clear) {
            mask_cur &= ~v;
        } else {
            mask_cur |= v;
        }
    }

    g_run_profile_wr.ip_clock_gating = mask_cur;
    shell_print(shell, "ip_clock_gating = 0x%08X", g_run_profile_wr.ip_clock_gating);
    return 0;
}

static int cmd_run_list_ip_clk_gating(const struct shell *shell, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);
    shell_print(shell, "IP Clock Gating:");
    return 0;
}

static int cmd_run_get_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print(shell, "PHY pwr gating: 0x%08x", runp.phy_pwr_gating);
    return 0;
}

static int cmd_run_set_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(shell, "Usage: runp set phy_pwr_gating <mask>\n" \
                    "Prefixes: +<hex> to set bits, -<hex> to clear bits, <hex> to set bits, none to clear all");
        return -EINVAL;
    }

    int ret;
    run_profile_t cur;
    ret = se_service_get_run_cfg(&cur);
    if (ret != 0) {
        shell_error(shell, "SE: get_run_cfg failed = %d", ret);
        return ret;
    }

    uint32_t mask_cur = cur.phy_pwr_gating;

    for (size_t i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "none") == 0 || strcmp(arg, "+none") == 0 || strcmp(arg, "-none") == 0) {
            mask_cur = 0;
            continue;
        }

        bool clear = false;
        if (arg[0] == '+' || arg[0] == '-') {
            clear = (arg[0] == '-');
            arg = &arg[1];
        }

        uint32_t v = strtoul(arg, NULL, 0);
        if (clear) {
            mask_cur &= ~v;
        } else {
            mask_cur |= v;
        }
    }

    g_run_profile_wr.phy_pwr_gating = mask_cur;
    shell_print(shell, "phy_pwr_gating = 0x%08X", g_run_profile_wr.phy_pwr_gating);
    return 0;
}

static int cmd_run_list_phy_pwr_gating(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_phy_pwr_gating(shell, argc, argv);
}

static int cmd_run_get_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
    run_profile_t runp;
    int ret;
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = se_service_get_run_cfg(&runp);
    __ASSERT(ret == 0, "SE: get_run_cfg failed = %d", ret);

    shell_print_enum(shell,
                 "IOFlex mode",
                 runp.vdd_ioflex_3V3,
                 ioflex_mode_desc,
                 ARRAY_SIZE(ioflex_mode_desc));
    return 0;
}

static int cmd_run_set_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
    bool found = false;
    if (argc < 2) {
        shell_error(shell, "Usage: runp set vdd_ioflex_3V3 <mode>");
        return -EINVAL;
    }

    for (size_t j = 0; j < ARRAY_SIZE(ioflex_mode_desc); j++) {
        if (strcmp(argv[1], ioflex_mode_desc[j].name) == 0) {
            g_run_profile_wr.vdd_ioflex_3V3 = ioflex_mode_desc[j].value;
            found = true;
            break;
        }
    }

    if (!found) {
        shell_error(shell, "Unknown mode: %s", argv[1]);
    } else {
        shell_print(shell, "vdd_ioflex_3V3 = %u", g_run_profile_wr.vdd_ioflex_3V3);
    }
    return 0;
}

static int cmd_run_list_vdd_ioflex_3v3(const struct shell *shell, size_t argc, char **argv)
{
    return cmd_list_vdd_ioflex_3v3(shell, argc, argv);
}

/* --- Run profile command trees --- */
SHELL_STATIC_SUBCMD_SET_CREATE(run_profile_cmds_get,
    SHELL_CMD(power_domains, NULL, "Get power domains", cmd_run_get_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "Get DCDC voltage",  cmd_run_get_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "Get DCDC mode",     cmd_run_get_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "Get AON Clk src",   cmd_run_get_aon_clk_src),
    SHELL_CMD(run_clk_src,   NULL, "Get RUN Clk src",   cmd_run_get_run_clk_src),
    SHELL_CMD(cpu_clk_freq,  NULL, "Get CPU Clk freq",  cmd_run_get_cpu_clk_freq),
    SHELL_CMD(scaled_clk_freq,NULL, "Get scaled clk freq", cmd_run_get_scaled_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "Get Memory Blocks", cmd_run_get_memory_blocks),
    SHELL_CMD(ip_clock_gating, NULL, "Get IP Clk gating", cmd_run_get_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "Get PHY Pwr gating",cmd_run_get_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "Get VDD_IOFLEX_3V3",cmd_run_get_vdd_ioflex_3v3),
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(run_profile_cmds_set,
    SHELL_CMD(power_domains, NULL, "Set power domains", cmd_run_set_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "Set DCDC voltage",  cmd_run_set_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "Set DCDC mode",     cmd_run_set_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "Set AON Clk src",   cmd_run_set_aon_clk_src),
    SHELL_CMD(run_clk_src,   NULL, "Set RUN Clk src",   cmd_run_set_run_clk_src),
    SHELL_CMD(cpu_clk_freq,  NULL, "Set CPU Clk freq",  cmd_run_set_cpu_clk_freq),
    SHELL_CMD(scaled_clk_freq,NULL, "Set scaled clk freq", cmd_run_set_scaled_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "Set Memory Blocks", cmd_run_set_memory_blocks),
    SHELL_CMD(ip_clock_gating, NULL, "Set IP Clk gating", cmd_run_set_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "Set PHY Pwr gating",cmd_run_set_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "Set VDD_IOFLEX_3V3",cmd_run_set_vdd_ioflex_3v3),
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(run_profile_cmds_list,
    SHELL_CMD(power_domains, NULL, "List power domains", cmd_run_list_power_domains),
    SHELL_CMD(dcdc_voltage,  NULL, "List DCDC voltage",  cmd_run_list_dcdc_voltage),
    SHELL_CMD(dcdc_mode,     NULL, "List DCDC mode",     cmd_run_list_dcdc_mode),
    SHELL_CMD(aon_clk_src,   NULL, "List AON Clk src",   cmd_run_list_aon_clk_src),
    SHELL_CMD(run_clk_src,   NULL, "List RUN Clk src",   cmd_run_list_run_clk_src),
    SHELL_CMD(cpu_clk_freq,  NULL, "List CPU Clk freq",  cmd_run_list_cpu_clk_freq),
    SHELL_CMD(scaled_clk_freq,NULL, "List scaled clk freq", cmd_run_list_scaled_clk_freq),
    SHELL_CMD(memory_blocks, NULL, "List Memory Blocks", cmd_run_list_memory_blocks),
    SHELL_CMD(ip_clock_gating, NULL, "List IP Clk gating", cmd_run_list_ip_clk_gating),
    SHELL_CMD(phy_pwr_gating,NULL, "List PHY Pwr gating",cmd_run_list_phy_pwr_gating),
    SHELL_CMD(vdd_ioflex_3v3,NULL, "List VDD_IOFLEX_3V3",cmd_run_list_vdd_ioflex_3v3),
    SHELL_SUBCMD_SET_END
);

SHELL_STATIC_SUBCMD_SET_CREATE(run_profile_cmds,
    SHELL_CMD(get,  &run_profile_cmds_get, "Get Run profile params", NULL),
    SHELL_CMD(set,  &run_profile_cmds_set, "Set Run profile params", NULL),
    SHELL_CMD(list, &run_profile_cmds_list, "List Run profile params", NULL),
    // SHELL_CMD(modes, NULL, "List AIPM modes", cmd_list_run_modes),
    SHELL_CMD(modes, NULL, "List available RUN modes or show parameters for a mode (usage: runp modes [index|name])", cmd_list_run_modes),
    SHELL_CMD(help, NULL, "Help for Run profile commands", cmd_runp_help),
    SHELL_CMD(apply, NULL, "Apply RUN profile (no-arg: staged; with <mode>: apply canonical RUN mode)", cmd_apply_run_profile),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(runp, &run_profile_cmds, "Run profile configuration", NULL);