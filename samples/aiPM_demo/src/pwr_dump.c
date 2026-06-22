/* Example base address */
#define BSYS_PWR_ST_BASE_ADDR       0x1A010000U
#define BSYS_PWR_ST_OFFSET          0x0404U     // PD6 POWER STATUS Register
#define BSYS_PWR_ST_REG             (*(volatile uint32_t *)(BSYS_PWR_ST_BASE_ADDR + BSYS_PWR_ST_OFFSET))

#define CM55_HP_SE_VTOR_BASE_ADDR   0x1A605000U
#define CM55_HP_SE_VTOR_OFFSET      0x14U
#define CM55_HP_SE_VTOR_REG         (*(volatile uint32_t *)(CM55_HP_SE_VTOR_BASE_ADDR + CM55_HP_SE_VTOR_OFFSET))

#define PWR_CTRL_BASE_ADDR          0x1A60A000U
#define PWR_CTRL_OFFSET             0x4U        // VBATSEC_PWR_CTRL Register
#define PWR_CTRL_REG                (*(volatile uint32_t *)(PWR_CTRL_BASE_ADDR + PWR_CTRL_OFFSET))

#define CM55_HE_SE_VTOR_BASE_ADDR   0x1A60A000U
#define CM55_HE_SE_VTOR_OFFSET      0x24U
#define CM55_HE_SE_VTOR_REG         (*(volatile uint32_t *)(CM55_HE_SE_VTOR_BASE_ADDR + CM55_HE_SE_VTOR_OFFSET))

#define PPU_BASE_ADDR               0x1A600000U
#define PPU_PWSR_OFFSET             0x8U
#define PPU_PWSR_REG                (*(volatile uint32_t *)(PPU_BASE_ADDR + PPU_PWSR_OFFSET))

static void pwr_ctrl_dump(const struct shell *shell)
{
    uint32_t reg = PWR_CTRL_REG;

    shell_print(shell, "VBAT Power Control Register @ 0x%08X = 0x%08X",
                (PWR_CTRL_BASE_ADDR + PWR_CTRL_OFFSET), reg);

    shell_print(shell, "--------------------------------------------------");

    shell_print(shell,
        "mdm_aon                     [0 ] : %u  (%s)",
        (reg >> 0) & 0x1,
        ((reg >> 0) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "mram_efuse_vdd18           [4 ] : %u  (%s)",
        (reg >> 4) & 0x1,
        ((reg >> 4) & 0x1) ? "Disable" : "Enable");

    shell_print(shell,
        "secenc_efuse_vdd18         [5 ] : %u  (%s)",
        (reg >> 5) & 0x1,
        ((reg >> 5) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "mbist_efuse_vdd18          [6 ] : %u  (%s)",
        (reg >> 6) & 0x1,
        ((reg >> 6) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "sram0_pwr_mask             [8 ] : %u  (%s)",
        (reg >> 8) & 0x1,
        ((reg >> 8) & 0x1) ? "Power masked off" : "Power NOT masked");

    shell_print(shell,
        "sram0_iso                  [9 ] : %u  (%s)",
        (reg >> 9) & 0x1,
        ((reg >> 9) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "sram1_pwr_mask             [12] : %u  (%s)",
        (reg >> 12) & 0x1,
        ((reg >> 12) & 0x1) ? "Power masked off" : "Power NOT masked");

    shell_print(shell,
        "sram1_iso                  [13] : %u  (%s)",
        (reg >> 13) & 0x1,
        ((reg >> 13) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "mram_vdda_1p8_pwr_byp_en   [16] : %u  (%s)",
        (reg >> 16) & 0x1,
        ((reg >> 16) & 0x1) ? "Enable" : "Disable");

    shell_print(shell,
        "mram_vdda_1p8_pwr_byp_val  [17] : %u",
        (reg >> 17) & 0x1);
}

static const char *systop_pwr_state_str(uint32_t val)
{
    switch (val) {
    case 0x0:
        return "OFF or WARM_RST";
    case 0x1:
        return "MEM_RET";
    case 0x2:
        return "FUNC_RET";
    case 0x4:
        return "ON";
    default:
        return "Reserved";
    }
}

static void bsys_pwr_st_dump(const struct shell *shell)
{
    uint32_t reg = BSYS_PWR_ST_REG;

    uint32_t systop_pwr_st = (reg >> 3) & 0x7;
    uint32_t dbgtop_pwr_st = (reg >> 2) & 0x1;

    shell_print(shell,
        "BSYS_PWR_ST Register @ 0x%08X = 0x%08X",
        (BSYS_PWR_ST_BASE_ADDR + BSYS_PWR_ST_OFFSET),
        reg);

    shell_print(shell,
        "--------------------------------------------------");

    shell_print(shell,
        "SYSTOP_PWR_ST   [5:3] : 0x%X (%s)",
        systop_pwr_st,
        systop_pwr_state_str(systop_pwr_st));

    shell_print(shell,
        "DBGTOP_PWR_ST   [2]   : %u (%s)",
        dbgtop_pwr_st,
        dbgtop_pwr_st ? "ON" : "OFF or WARM_RST");
}

static void cm55_hp_se_vtor_dump(const struct shell *shell)
{
    uint32_t reg = CM55_HP_SE_VTOR_REG;

    /* Extract VTOR field [31:7] */
    uint32_t vctr_field = (reg >> 7) & 0x01FFFFFFU;

    /* Reconstruct aligned vector table address */
    uint32_t vector_addr = (vctr_field << 7);

    shell_print(shell,
        "CM55_HP_SE_VTOR Register @ 0x%08X = 0x%08X",
        (CM55_HP_SE_VTOR_BASE_ADDR + CM55_HP_SE_VTOR_OFFSET),
        reg);

    shell_print(shell,
        "--------------------------------------------------");

    shell_print(shell,
        "vctr [31:7] : 0x%07X",
        vctr_field);

    shell_print(shell,
        "Vector Table Address : 0x%08X",
        vector_addr);

    shell_print(shell,
        "Note: Lower 7 bits [6:0] are discarded/aligned to 0");
}

static void cm55_he_se_vtor_dump(const struct shell *shell)
{
    uint32_t reg = CM55_HE_SE_VTOR_REG;

    /* Extract VTOR field [31:7] */
    uint32_t vctr_field = (reg >> 7) & 0x01FFFFFFU;

    /* Reconstruct aligned vector table address */
    uint32_t vector_addr = (vctr_field << 7);

    shell_print(shell,
        "CM55_HE_SE_VTOR Register @ 0x%08X = 0x%08X",
        (CM55_HE_SE_VTOR_BASE_ADDR + CM55_HE_SE_VTOR_OFFSET),
        reg);

    shell_print(shell,
        "--------------------------------------------------");

    shell_print(shell,
        "vctr [31:7] : 0x%07X",
        vctr_field);

    shell_print(shell,
        "Vector Table Address : 0x%08X",
        vector_addr);

    shell_print(shell,
        "Note: Lower 7 bits [6:0] are discarded/aligned to 0");
}

static void ppu_pwsr_dump(const struct shell *shell)
{
    uint32_t reg = PPU_PWSR_REG;

    /* Extract fields */
    uint32_t pwr_status = (reg >> 0) & 0xFU;
    uint32_t op_status  = (reg >> 16) & 0xFU;

    shell_print(shell,
        "PPU_PWSR Register @ 0x%08X = 0x%08X",
        (PPU_BASE_ADDR + PPU_PWSR_OFFSET),
        reg);

    shell_print(shell,
        "--------------------------------------------------");

    shell_print(shell,
        "PWR_STATUS [3:0]   : 0x%X",
        pwr_status);

    shell_print(shell,
        "OP_STATUS  [19:16] : 0x%X",
        op_status);

    shell_print(shell,
        "Reserved0  [7:4]   : 0x%X",
        (reg >> 4) & 0xFU);

    shell_print(shell,
        "Reserved5  [8]     : 0x%X",
        (reg >> 8) & 0x1U);

    shell_print(shell,
        "Reserved1  [11:9]  : 0x%X",
        (reg >> 9) & 0x7U);

    shell_print(shell,
        "Reserved6  [12]    : 0x%X",
        (reg >> 12) & 0x1U);

    shell_print(shell,
        "Reserved2  [15:13] : 0x%X",
        (reg >> 13) & 0x7U);

    shell_print(shell,
        "Reserved3  [23:20] : 0x%X",
        (reg >> 20) & 0xFU);

    shell_print(shell,
        "Reserved9  [24]    : 0x%X",
        (reg >> 24) & 0x1U);

    shell_print(shell,
        "Reserved4  [31:25] : 0x%X",
        (reg >> 25) & 0x7FU);
}