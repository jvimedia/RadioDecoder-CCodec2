#ifndef RK_CODEC2_H
#define RK_CODEC2_H
#include <stddef.h>
#include <stdint.h>

/* Thin wrapper around codec2's raw-data OFDM modems. Audio is 8 kHz, 16 bit, mono. */
typedef struct rk_modem rk_modem;

rk_modem *rk_modem_open(int freedv_mode);
void rk_modem_close(rk_modem *m);
/* User bytes per frame (the two CRC bytes are not counted). */
int rk_modem_payload_bytes(const rk_modem *m);
/* Number of samples rk_modem_receive expects next. */
int rk_modem_nin(rk_modem *m);
/* Feeds exactly rk_modem_nin() samples. Returns the payload size when a frame with a
   good CRC was decoded into `payload`, else 0. */
int rk_modem_receive(rk_modem *m, const int16_t *samples, uint8_t *payload);
/* Samples needed for one burst (preamble + one frame + postamble). */
int rk_modem_burst_capacity(const rk_modem *m);
/* Modulates one frame as a burst; `payload` holds rk_modem_payload_bytes() bytes. */
int rk_modem_burst(rk_modem *m, const uint8_t *payload, int16_t *out);
#endif
