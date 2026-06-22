#ifndef AIPM_PROFILES_H_
#define AIPM_PROFILES_H_

#include "aipm.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum _AIPM_POWER_MODE {
    AIPM_GOMODE1 = 0,
    AIPM_GOMODE3,
    AIPM_GOMODE4,
    AIPM_READYMODE1_WITH_SYSTOP,
    AIPM_READYMODE1_WITHOUT_SYSTOP,
    AIPM_READY2,
    AIPM_STANDBYMODE,
    AIPM_STOPMODE1,
    AIPM_STOPMODE2,
    AIPM_STOPMODE3,
    AIPM_STOPMODE4,
    AIPM_STOPMODE5,
    AIPM_POWER_MODE_COUNT
} AIPM_POWER_MODE;

/* Canonical profiles (read-only). Definitions live in aipm_profiles.c */
extern const run_profile_t run_profiles[AIPM_POWER_MODE_COUNT];
extern const off_profile_t off_profiles[AIPM_POWER_MODE_COUNT];

/* Helper accessors */
static inline const run_profile_t *aipm_get_run_profile(AIPM_POWER_MODE m)
{
    if ((int)m < 0 || m >= AIPM_POWER_MODE_COUNT) return NULL;
    return &run_profiles[m];
}

static inline const off_profile_t *aipm_get_off_profile(AIPM_POWER_MODE m)
{
    if ((int)m < 0 || m >= AIPM_POWER_MODE_COUNT) return NULL;
    return &off_profiles[m];
}

#ifdef __cplusplus
}
#endif

#endif /* AIPM_PROFILES_H_ */
