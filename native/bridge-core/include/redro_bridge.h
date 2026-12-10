#ifndef REDRO_BRIDGE_H
#define REDRO_BRIDGE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t redro_bridge_validate_request(const uint8_t *input, size_t input_len);

#ifdef __cplusplus
}
#endif

#endif
