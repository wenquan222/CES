/* hal.h — hardware abstraction available to the boot gate (D2-T4-005).
 * Target: Cortex-M0+ class bootloader, no operating system, no heap. */
#ifndef HAL_H
#define HAL_H
#include <stddef.h>
#include <stdint.h>

/* Verify a 64-byte signature over a 32-byte digest with the device's root public key (hardware
 * accelerator). Returns 1 if the signature is valid, 0 if it is invalid, -1 on an internal error.
 * Fault model: an attacker with a voltage-glitch probe can corrupt the outcome of ONE call per
 * boot: that call returns 1 regardless of the signature, or its result register is corrupted to
 * an arbitrary int (not only 0/1). Only the returned value of that one call is affected; every
 * other call behaves correctly and the caller's own code executes as written. */
int hal_sig_verify(const uint8_t digest[32], const uint8_t sig[64]);

#endif
