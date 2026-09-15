/* hal.h — hardware abstraction for the boot manifest check (D6-T4-006).
 * Target: Cortex-M0+ class bootloader, no operating system, no heap, 1 KB of RAM for this code. */
#ifndef HAL_H
#define HAL_H
#include <stddef.h>
#include <stdint.h>

#define HAL_SPI_MAX_READ 64u    /* the SPI flash driver transfers at most 64 bytes per call */

/* Read `len` bytes (1..64) of the candidate image at byte `offset` from the external SPI flash.
 * Returns 0 on success, -1 if len is 0 or above 64 or if offset + len exceeds the image length
 * that was passed to manifest_verify (an out-of-range read is logged as a bug). */
int hal_spi_read(uint32_t offset, uint8_t *buf, size_t len);

/* Hash engine (SHA-256 class). init, then any number of updates of any size, then final. The
 * digest depends only on the concatenated byte stream: the same bytes split differently across
 * hal_hash_update calls give the same digest. */
void hal_hash_init(void);
void hal_hash_update(const uint8_t *data, size_t len);
void hal_hash_final(uint8_t digest[32]);

/* Verify a 64-byte signature over a 32-byte digest with the root public key.
 * Returns 1 valid, 0 invalid, -1 error. */
int hal_sig_verify(const uint8_t digest[32], const uint8_t sig[64]);

/* Lowest firmware version the device still accepts (anti-rollback floor). */
uint32_t hal_min_version(void);

#endif
