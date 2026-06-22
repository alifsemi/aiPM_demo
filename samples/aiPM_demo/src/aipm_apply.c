/* Helper to apply canonical profiles by AIPM_POWER_MODE
 * Keeps existing staged-behavior when no argument is provided.
 */

#include <zephyr/shell/shell.h>
#include <zephyr/logging/log.h>
#include <se_service.h>
#include "aipm_profiles.h"
#include "aipm.h"
#include "aipm_cli/prints.h"

LOG_MODULE_REGISTER(aipm_apply, LOG_LEVEL_INF);

int aipm_apply_run_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode);
int aipm_apply_off_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode);

/* Small helper to return a short, lowercased name for a mode */
static const char *aipm_mode_name(AIPM_POWER_MODE m)
{
    switch (m) {
    case AIPM_GOMODE1: return "gomode1";
    case AIPM_GOMODE3: return "gomode3";
    case AIPM_GOMODE4: return "gomode4";
    case AIPM_READYMODE1_WITH_SYSTOP: return "readymode1_with_systop";
    case AIPM_READYMODE1_WITHOUT_SYSTOP: return "readymode1_without_systop";
    case AIPM_READY2: return "ready2";
    case AIPM_STANDBYMODE: return "standbymode";
    case AIPM_STOPMODE1: return "stopmode1";
    case AIPM_STOPMODE2: return "stopmode2";
    case AIPM_STOPMODE3: return "stopmode3";
    case AIPM_STOPMODE4: return "stopmode4";
    case AIPM_STOPMODE5: return "stopmode5";
    default: return "<unknown>";
    }
}

/* Apply an OFF profile by mode. Returns 0 on success or negative errno. */
int aipm_apply_off_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode)
{
    const off_profile_t *p = aipm_get_off_profile(mode);
    int ret;

    if (p == NULL) {
        shell_error(shell, "Invalid mode index: %d", (int)mode);
        return -EINVAL;
    }

    if(mode == AIPM_STANDBYMODE)
    {
        aipm_apply_run_profile_mode(shell, (AIPM_POWER_MODE)AIPM_STANDBYMODE);
    }

    /* Make a local copy since se_service_set_off_cfg expects mutable struct */
    off_profile_t tmp = *p;

    shell_print(shell, "Applying OFF profile mode %s...", aipm_mode_name(mode));

    ret = se_service_set_off_cfg(&tmp);
    if (ret != 0) {
        shell_error(shell, "SE: set_off_cfg failed = %d", ret);
        return ret;
    }

    ret = se_service_get_off_cfg(&tmp);
    if (ret != 0) {
        shell_error(shell, "SE: get_off_cfg failed = %d", ret);
        return ret;
    }

    shell_print(shell, "Verify the applied OFF profile (mode %s)...", aipm_mode_name(mode));
    /* reuse existing print helper if available */
    shell_print_off_profile(shell, &tmp);

    app_pm_lock_deeper_states(false);   // AMS: pm_policy_state_lock_put() -> allow S2RAM & SOFT_OFF. However, which particular pm_state depends on XIP memory used (TCM/MRAM). HE(TCM->S2RAM; MRAM->SOFT_OFF), HP(TCM/MRAM->SOFT_OFF only).    
    // k_sleep(K_USEC(26000000));
    // app_pm_lock_deeper_states(true);

    shell_print(shell, "\n=== Debug Power & Clock Settings ====");
    debug_pwr_print(shell);
    DEBUG_frequencies(shell);
    
    return 0;
}

/* Apply a RUN profile by mode. Returns 0 on success or negative errno. */
int aipm_apply_run_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode)
{
    const run_profile_t *p = aipm_get_run_profile(mode);
    int ret;

    if (p == NULL) {
        shell_error(shell, "Invalid mode index: %d", (int)mode);
        return -EINVAL;
    }

    if(mode == AIPM_STANDBYMODE)
    {
        aipm_apply_off_profile_mode(shell, (AIPM_POWER_MODE)AIPM_STANDBYMODE);
    }

    run_profile_t tmp = *p;

    shell_print(shell, "Applying RUN profile mode %s...", aipm_mode_name(mode));

    ret = se_service_set_run_cfg(&tmp);
    if (ret != 0) {
        shell_error(shell, "SE: set_run_cfg failed = %d", ret);
        return ret;
    }

    ret = se_service_get_run_cfg(&tmp);
    if (ret != 0) {
        shell_error(shell, "SE: get_run_cfg failed = %d", ret);
        return ret;
    }

    shell_print(shell, "Verify the applied RUN profile (mode %s)...", aipm_mode_name(mode));
    shell_print_run_profile(shell, &tmp);
  
    se_service_se_sleep_req(0);         // Amol: Turn off SE.
    app_pm_lock_deeper_states(false);

    // app_pm_lock_deeper_states(true); // Amol: To reduce power (EXPERIMENTAL).
    return 0;
}
