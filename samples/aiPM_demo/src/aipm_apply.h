#ifndef AIPM_APPLY_H_
#define AIPM_APPLY_H_

#include "aipm_profiles.h"
#include <zephyr/shell/shell.h>

#ifdef __cplusplus
extern "C" {
#endif

int aipm_apply_off_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode);
int aipm_apply_run_profile_mode(const struct shell *shell, AIPM_POWER_MODE mode);

#ifdef __cplusplus
}
#endif

#endif /* AIPM_APPLY_H_ */
