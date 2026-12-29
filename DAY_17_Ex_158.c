/*

Exercise 158: 
	Compile-Time Bitmask and Field Generation
Difficulty: 
	Advanced
Concepts: 
	Bitmask generation, bit shifting, field preparation, field extraction, macro parameterization and compile-time validation.

1. Objective
	Develop reusable macros to generate bitmasks, configure register fields and extract register values safely, similar to MCU peripheral register manipulation.

*/


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <stdlib.h>

#define ENABLE_POS    0U
#define MODE_POS      1U
#define MODE_WIDTH    2U
#define SPEED_POS     3U
#define SPEED_WIDTH   3U
#define INTERRUPT_POS 6U
#define FAULT_POS     7U
#define MODE_VALUE    2U
#define SPEED_VALUE   5U

/* Constant-expression macros: use constant arguments only. */
#define VALID_FIELD(p, w) \
    ((p) < 32U && (w) > 0U && (w) <= 32U - (p))
#define ASSERT_FIELD(p, w) \
    _Static_assert(VALID_FIELD(p, w), "Invalid register field")
#define BIT(p) \
    ((p) < 32U ? (uint32_t)(UINT32_C(1) << (p)) : 0U)
#define BIT_MASK(w) \
    ((w) > 0U && (w) <= 32U ? \
     (uint32_t)(UINT32_MAX >> (32U - (w))) : 0U)
#define FIELD_MASK(p, w) \
    (VALID_FIELD(p, w) ? (uint32_t)(BIT_MASK(w) << (p)) : 0U)

ASSERT_FIELD(ENABLE_POS, 1U);
ASSERT_FIELD(MODE_POS, MODE_WIDTH);
ASSERT_FIELD(SPEED_POS, SPEED_WIDTH);
ASSERT_FIELD(INTERRUPT_POS, 1U);
ASSERT_FIELD(FAULT_POS, 1U);
_Static_assert(MODE_VALUE <= BIT_MASK(MODE_WIDTH), "Invalid mode");
_Static_assert(SPEED_VALUE <= BIT_MASK(SPEED_WIDTH), "Invalid speed");
_Static_assert(BIT(31U) == UINT32_C(0x80000000), "Bit 31");
_Static_assert(FIELD_MASK(0U, 32U) == UINT32_MAX, "Full width");
#ifdef TEST_INVALID_FIELD
ASSERT_FIELD(31U, 2U);
#endif

#define ENABLE_MASK    BIT(ENABLE_POS)
#define MODE_MASK      FIELD_MASK(MODE_POS, MODE_WIDTH)
#define SPEED_MASK     FIELD_MASK(SPEED_POS, SPEED_WIDTH)
#define INTERRUPT_MASK BIT(INTERRUPT_POS)
#define FAULT_MASK     BIT(FAULT_POS)
#define RESERVED_MASK  UINT32_C(0xFFFFFF00)

/* Runtime helpers: arguments evaluated once by function calls. */
static inline bool FieldFits(uint32_t width, uint32_t value)
{
    return width > 0U && width <= 32U && value <= BIT_MASK(width);
}

static inline uint32_t FieldPrep(uint32_t pos, uint32_t width,
                                 uint32_t value)
{
    if (!VALID_FIELD(pos, width) || !FieldFits(width, value))
        return 0U;
    return (uint32_t)(value << pos);
}

static inline uint32_t FieldGet(uint32_t reg, uint32_t pos,
                                uint32_t width)
{
    if (!VALID_FIELD(pos, width))
        return 0U;
    return (reg >> pos) & BIT_MASK(width);
}

static inline bool FieldUpdate(uint32_t *reg, uint32_t pos,
                               uint32_t width, uint32_t value)
{
    if (reg == NULL || !VALID_FIELD(pos, width) ||
        !FieldFits(width, value))
        return false;

    uint32_t mask = FIELD_MASK(pos, width);
    *reg = (*reg & ~mask) | FieldPrep(pos, width, value);
    return true;
}

#define FIELD_FITS(w, v)       FieldFits((w), (v))
#define FIELD_PREP(p, w, v)    FieldPrep((p), (w), (v))
#define FIELD_GET(r, p, w)     FieldGet((r), (p), (w))
#define FIELD_UPDATE(r,p,w,v)  FieldUpdate(&(r), (p), (w), (v))
#define SET_BITS(r, m)        ((r) |= (uint32_t)(m))
#define CLEAR_BITS(r, m)      ((r) &= ~(uint32_t)(m))
#define TOGGLE_BITS(r, m)     ((r) ^= (uint32_t)(m))
#define READ_BITS(r, m)       ((uint32_t)(r) & (uint32_t)(m))

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void PrintRegister(const char *label, uint32_t value)
{
    printf("%-20s: 0x%08" PRIX32 "\n", label, value);
}

static void Test(void)
{
    CHECK(BIT(0U) == 1U && BIT(31U) == UINT32_C(0x80000000));
    CHECK(BIT_MASK(3U) == 7U && BIT_MASK(32U) == UINT32_MAX);
    CHECK(BIT_MASK(0U) == 0U && BIT_MASK(33U) == 0U);
    CHECK(FIELD_MASK(3U, 3U) == 0x38U);
    CHECK(FIELD_PREP(3U, 3U, 5U) == 0x28U);
    CHECK(FIELD_GET(0x2DU, 3U, 3U) == 5U);
    CHECK(FIELD_FITS(3U, 7U) && !FIELD_FITS(3U, 8U));
    CHECK(!FIELD_FITS(0U, 0U) && !FIELD_FITS(33U, 0U));
    CHECK(FIELD_PREP(32U, 1U, 1U) == 0U);
    CHECK(FIELD_GET(UINT32_MAX, 31U, 2U) == 0U);

    uint32_t r = 0xA5A5001BU;
    const uint32_t saved = r;
    CHECK(!FIELD_UPDATE(r, 3U, 3U, 8U));
    CHECK(!FIELD_UPDATE(r, 32U, 1U, 1U));
    CHECK(!FIELD_UPDATE(r, 31U, 2U, 1U));
    CHECK(!FIELD_UPDATE(r, 0U, 0U, 0U));
    CHECK(!FIELD_UPDATE(r, 0U, 33U, 0U));
    CHECK(r == saved);
    CHECK(!FieldUpdate(NULL, 0U, 1U, 1U));
    CHECK(FIELD_UPDATE(r, 0U, 32U, UINT32_MAX));
    CHECK(r == UINT32_MAX && FIELD_GET(r, 0U, 32U) == UINT32_MAX);
    CHECK(FIELD_UPDATE(r, 31U, 1U, 0U) && r == UINT32_C(0x7FFFFFFF));

    uint32_t regs[2] = {0U, 0U};
    size_t i = 0U;
    uint32_t v = 2U;
    CHECK(FIELD_UPDATE(regs[i++], 1U, 2U, v++));
    CHECK(i == 1U && v == 3U && regs[0] == 4U && regs[1] == 0U);
    SET_BITS(regs[i++], ENABLE_MASK);
    CHECK(i == 2U && regs[1] == 1U);
}

int main(void)
{
    uint32_t control_register = 0U;
    puts("--- Compile-Time Bitmask and Field Generation ---");
    puts("\n--- Generated Masks ---");
    PrintRegister("Enable Mask", ENABLE_MASK);
    PrintRegister("Mode Mask", MODE_MASK);
    PrintRegister("Speed Mask", SPEED_MASK);
    PrintRegister("Interrupt Mask", INTERRUPT_MASK);
    PrintRegister("Fault Mask", FAULT_MASK);

    puts("\n--- Register Configuration ---");
    PrintRegister("Initial Register", control_register);
    SET_BITS(control_register, ENABLE_MASK);
    PrintRegister("Enable Device", control_register);
    CHECK(FIELD_UPDATE(control_register, MODE_POS, MODE_WIDTH, MODE_VALUE));
    PrintRegister("Set Mode = 2", control_register);
    CHECK(FIELD_UPDATE(control_register, SPEED_POS, SPEED_WIDTH, SPEED_VALUE));
    PrintRegister("Set Speed = 5", control_register);
    SET_BITS(control_register, INTERRUPT_MASK);
    PrintRegister("Enable Interrupt", control_register);
    SET_BITS(control_register, FAULT_MASK);
    PrintRegister("Set Fault Bit", control_register);
    CHECK(control_register == 0xEDU);

    puts("\n--- Field Extraction ---");
    printf("Enable    : %u\n", (unsigned)(READ_BITS(control_register, ENABLE_MASK) != 0U));
    printf("Mode      : %" PRIu32 "\n", FIELD_GET(control_register, MODE_POS, MODE_WIDTH));
    printf("Speed     : %" PRIu32 "\n", FIELD_GET(control_register, SPEED_POS, SPEED_WIDTH));
    printf("Interrupt : %u\n", (unsigned)(READ_BITS(control_register, INTERRUPT_MASK) != 0U));
    printf("Fault     : %u\n", (unsigned)(READ_BITS(control_register, FAULT_MASK) != 0U));

    puts("\n--- Register Modification ---");
    CLEAR_BITS(control_register, FAULT_MASK);
    PrintRegister("Clear Fault Bit", control_register);
    TOGGLE_BITS(control_register, INTERRUPT_MASK);
    PrintRegister("Toggle Interrupt", control_register);
    CHECK(FIELD_UPDATE(control_register, SPEED_POS, SPEED_WIDTH, 3U));
    PrintRegister("Update Speed = 3", control_register);
    CHECK(control_register == 0x1DU);

    puts("\n--- Reserved Bit Preservation ---");
    control_register |= UINT32_C(0xA5A50000);
    uint32_t before = control_register;
    PrintRegister("Original Register", before);
    CHECK(FIELD_UPDATE(control_register, MODE_POS, MODE_WIDTH, 1U));
    PrintRegister("Updated Register", control_register);
    CHECK(control_register == UINT32_C(0xA5A5001B));
    CHECK((before & RESERVED_MASK) == (control_register & RESERVED_MASK));
    puts("Reserved Bits       : PRESERVED");

    Test();
    puts("\nAll included checks: PASSED");
    puts("Bitmask Generation Status: COMPLETED");
    return EXIT_SUCCESS;
}
