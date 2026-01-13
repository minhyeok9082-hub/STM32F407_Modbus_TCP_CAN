/*
 * modbus_tcp.c
 *
 * Minimal Modbus TCP server (FC03, 1 register)
 */

#include "modbus_tcp.h"
#include "lwip/err.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"

#define MODBUS_TCP_PORT 502
#define MODBUS_UNIT_ID  1
#define MODBUS_REG_BASE 0x0405
#define MODBUS_REG_END  0x0529
#define MODBUS_REG_STRIDE 4
#define MODBUS_ID_COUNT (MODBUS_REG_END - MODBUS_REG_BASE + 1)
#define MODBUS_REG_COUNT (MODBUS_ID_COUNT * MODBUS_REG_STRIDE)
#define MODBUS_MAX_QTY 125

static struct tcp_pcb *mb_listen_pcb;
static struct tcp_pcb *mb_client_pcb;
static uint16_t modbus_regs[MODBUS_REG_COUNT];

static err_t modbus_accept(void *arg, struct tcp_pcb *newpcb, err_t err);
static err_t modbus_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err);
static void  modbus_error(void *arg, err_t err);
static err_t modbus_send_exception(struct tcp_pcb *tpcb, const uint8_t *rx, uint8_t ex);
static err_t modbus_send_fc03_multi(struct tcp_pcb *tpcb, const uint8_t *rx, const uint16_t *values, uint16_t qty);

void modbus_set_reg0(uint16_t value)
{
  modbus_regs[0] = value;
}

void modbus_update_from_can(uint16_t std_id, const uint8_t *data, uint8_t dlc)
{
  uint16_t idx;
  uint8_t words;

  if (std_id < MODBUS_REG_BASE || std_id > MODBUS_REG_END || dlc < 2)
  {
    return;
  }

  idx = (uint16_t)((std_id - MODBUS_REG_BASE) * MODBUS_REG_STRIDE);
  words = (uint8_t)(dlc / 2);
  for (uint8_t i = 0; i < words; i++)
  {
    if ((uint16_t)(idx + i) >= MODBUS_REG_COUNT)
    {
      break;
    }
    modbus_regs[idx + i] = (uint16_t)((data[i * 2 + 1] << 8) | data[i * 2]);
  }
}

void modbus_tcp_init(void)
{
  mb_listen_pcb = tcp_new();
  if (mb_listen_pcb == NULL)
  {
    return;
  }

  if (tcp_bind(mb_listen_pcb, IP_ADDR_ANY, MODBUS_TCP_PORT) != ERR_OK)
  {
    tcp_close(mb_listen_pcb);
    mb_listen_pcb = NULL;
    return;
  }

  mb_listen_pcb = tcp_listen(mb_listen_pcb);
  tcp_accept(mb_listen_pcb, modbus_accept);
}

void modbus_tcp_poll(void)
{
  /* Raw API runs from callbacks; keep placeholder for future pacing. */
}

static err_t modbus_accept(void *arg, struct tcp_pcb *newpcb, err_t err)
{
  LWIP_UNUSED_ARG(arg);
  LWIP_UNUSED_ARG(err);

  if (mb_client_pcb != NULL)
  {
    tcp_abort(newpcb);
    return ERR_ABRT;
  }

  mb_client_pcb = newpcb;
  tcp_recv(newpcb, modbus_recv);
  tcp_err(newpcb, modbus_error);
  return ERR_OK;
}

static void modbus_error(void *arg, err_t err)
{
  LWIP_UNUSED_ARG(arg);
  LWIP_UNUSED_ARG(err);
  mb_client_pcb = NULL;
}

static err_t modbus_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
  uint8_t rx[12];
  uint16_t start;
  uint16_t qty;

  LWIP_UNUSED_ARG(arg);

  if (p == NULL)
  {
    tcp_close(tpcb);
    mb_client_pcb = NULL;
    return ERR_OK;
  }

  if (err != ERR_OK)
  {
    pbuf_free(p);
    return err;
  }

  if (p->tot_len < sizeof(rx))
  {
    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p);
    return ERR_OK;
  }

  pbuf_copy_partial(p, rx, sizeof(rx), 0);
  tcp_recved(tpcb, p->tot_len);
  pbuf_free(p);

  if (rx[6] != MODBUS_UNIT_ID)
  {
    return ERR_OK;
  }

  if (rx[7] != 0x03)
  {
    return modbus_send_exception(tpcb, rx, 0x01);
  }

  start = (uint16_t)((rx[8] << 8) | rx[9]);
  qty = (uint16_t)((rx[10] << 8) | rx[11]);

  if (qty == 0 || qty > MODBUS_MAX_QTY || start < MODBUS_REG_BASE ||
      (uint16_t)(start + qty - 1) > (MODBUS_REG_BASE + MODBUS_REG_COUNT - 1))
  {
    return modbus_send_exception(tpcb, rx, 0x02);
  }

  return modbus_send_fc03_multi(tpcb, rx, &modbus_regs[start - MODBUS_REG_BASE], qty);
}

static err_t modbus_send_exception(struct tcp_pcb *tpcb, const uint8_t *rx, uint8_t ex)
{
  uint8_t tx[9];

  tx[0] = rx[0];
  tx[1] = rx[1];
  tx[2] = 0x00;
  tx[3] = 0x00;
  tx[4] = 0x00;
  tx[5] = 0x03;
  tx[6] = rx[6];
  tx[7] = (uint8_t)(rx[7] | 0x80);
  tx[8] = ex;

  return tcp_write(tpcb, tx, sizeof(tx), TCP_WRITE_FLAG_COPY);
}

static err_t modbus_send_fc03_multi(struct tcp_pcb *tpcb, const uint8_t *rx, const uint16_t *values, uint16_t qty)
{
  uint8_t tx[9 + (MODBUS_MAX_QTY * 2)];
  uint16_t byte_count;

  tx[0] = rx[0];
  tx[1] = rx[1];
  tx[2] = 0x00;
  tx[3] = 0x00;
  byte_count = (uint16_t)(qty * 2);
  tx[4] = (uint8_t)((byte_count + 3) >> 8);
  tx[5] = (uint8_t)((byte_count + 3) & 0xFF);
  tx[6] = rx[6];
  tx[7] = 0x03;
  tx[8] = (uint8_t)byte_count;
  for (uint16_t i = 0; i < qty; i++)
  {
    uint16_t v = values[i];
    tx[9 + (i * 2)] = (uint8_t)((v >> 8) & 0xFF);
    tx[10 + (i * 2)] = (uint8_t)(v & 0xFF);
  }

  return tcp_write(tpcb, tx, (uint16_t)(9 + byte_count), TCP_WRITE_FLAG_COPY);
}
