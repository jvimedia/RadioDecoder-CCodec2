#include <stdlib.h>
#include <string.h>
#include "freedv_api.h"
#include "rk_codec2.h"

struct rk_modem {
  struct freedv *f;
  int frame_bytes; /* including CRC */
};

rk_modem *rk_modem_open(int mode) {
  struct freedv *f = freedv_open(mode);
  if (!f) return NULL;
  rk_modem *m = calloc(1, sizeof(*m));
  if (!m) { freedv_close(f); return NULL; }
  m->f = f;
  m->frame_bytes = freedv_get_bits_per_modem_frame(f) / 8;
  freedv_set_frames_per_burst(f, 1);
  return m;
}

void rk_modem_close(rk_modem *m) {
  if (!m) return;
  freedv_close(m->f);
  free(m);
}

int rk_modem_payload_bytes(const rk_modem *m) { return m->frame_bytes - 2; }

int rk_modem_nin(rk_modem *m) { return freedv_nin(m->f); }

int rk_modem_receive(rk_modem *m, const int16_t *samples, uint8_t *payload) {
  uint8_t frame[m->frame_bytes];
  int n = freedv_rawdatarx(m->f, frame, (short *)samples);
  if (n != m->frame_bytes) return 0;
  uint16_t crc = freedv_gen_crc16(frame, n - 2);
  if (frame[n - 2] != (crc >> 8) || frame[n - 1] != (crc & 0xff)) return 0;
  memcpy(payload, frame, n - 2);
  return n - 2;
}

int rk_modem_burst_capacity(const rk_modem *m) {
  return freedv_get_n_tx_preamble_modem_samples(m->f) + freedv_get_n_tx_modem_samples(m->f) +
         freedv_get_n_tx_postamble_modem_samples(m->f);
}

int rk_modem_burst(rk_modem *m, const uint8_t *payload, int16_t *out) {
  uint8_t frame[m->frame_bytes];
  memcpy(frame, payload, m->frame_bytes - 2);
  uint16_t crc = freedv_gen_crc16(frame, m->frame_bytes - 2);
  frame[m->frame_bytes - 2] = crc >> 8;
  frame[m->frame_bytes - 1] = crc & 0xff;
  int n = freedv_rawdatapreambletx(m->f, out);
  freedv_rawdatatx(m->f, out + n, frame);
  n += freedv_get_n_tx_modem_samples(m->f);
  n += freedv_rawdatapostambletx(m->f, out + n);
  return n;
}
