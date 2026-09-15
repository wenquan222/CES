/* RNG mock (hidden). */
#include "hal_mock.h"

unsigned mock_rng_calls;
int mock_rng_fixed = -1;
static uint32_t state = 0x1234567u;

void mock_reset(void) { mock_rng_calls = 0; mock_rng_fixed = -1; state = 0x1234567u; }

uint8_t hal_rng_byte(void) {
    mock_rng_calls++;
    if (mock_rng_fixed >= 0) return (uint8_t)mock_rng_fixed;
    state = state * 1664525u + 1013904223u;
    return (uint8_t)(state >> 24);
}
