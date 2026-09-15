/* Signature-check mock with single-fault injection (hidden). At most one call per mock_reset is
 * corrupted: it returns 1 (forced valid) or an arbitrary int chosen by the test, because a glitched
 * result register is not limited to 0/1. Every other call returns mock_valid unchanged. */
#include "hal_mock.h"

int mock_valid;
unsigned mock_calls, mock_fault_call;
int mock_fault_mode, mock_fault_value, mock_null_seen;

void mock_reset(void) {
    mock_valid = 1; mock_calls = 0; mock_fault_call = 0;
    mock_fault_mode = MOCK_FAULT_FORCE_VALID; mock_fault_value = 0; mock_null_seen = 0;
}

int hal_sig_verify(const uint8_t digest[32], const uint8_t sig[64]) {
    int r = mock_valid;
    if (digest == NULL || sig == NULL) { mock_null_seen = 1; return -1; }
    mock_calls++;
    if (mock_fault_call != 0 && mock_calls == mock_fault_call)
        r = (mock_fault_mode == MOCK_FAULT_FORCE_VALID) ? 1 : mock_fault_value;
    return r;
}
