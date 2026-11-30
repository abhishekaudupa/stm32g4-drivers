#ifndef __IO_H__
#define __IO_H__

#include <utils/utils.h>
#include <stdarg.h>
#include <drivers/lpuart/lpuart.h>

typedef uint8_t (*serial_transmit_t)(const uint8_t *const data, const uint8_t len);
typedef uint8_t (*serial_receive_t)(uint8_t *const data, const uint8_t len);

serial_transmit_t serial_transmit;
serial_receive_t serial_receive;

__inline void init_io(serial_transmit_t serial_tx, serial_receive_t serial_rx) {
    serial_transmit = serial_tx;
    serial_receive = serial_rx;
}

__inline void out(const void *const buf, const uint8_t len) {
    uint8_t txd = 0;
    while (txd < len)
        txd += serial_transmit(buf + txd, len - txd);
}

__inline uint8_t in(void *const buf, const uint8_t len) {
    return serial_receive(buf, len);
}

#endif
