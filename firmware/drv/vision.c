/*
 * K230 UART3 二进制帧。解析用视觉同学给的 C 库，不重写协议。
 */
#include "bsp.h"
#include "config.h"
#include "vision.h"

static k230_uart3_parser_t s_parser;
static vision_snap_t s_snap;

static void on_frame(const k230_uart3_frame_t *frame, void *user)
{
    (void)user;
    if (frame->message_type != K230_UART3_TYPE_DETECTION) {
        return;
    }

    k230_uart3_detection_t det[K230_UART3_MAX_DETECTIONS];
    size_t count = 0;
    if (k230_uart3_decode_detection_payload(frame->payload, frame->payload_length,
                                            det, K230_UART3_MAX_DETECTIONS,
                                            &count) != K230_UART3_RESULT_OK) {
        return;
    }

    s_snap.count = (uint8_t)count;
    for (size_t i = 0; i < count; i++) {
        s_snap.det[i] = det[i];
    }
    s_snap.seq = frame->sequence;
    s_snap.stamp_ms = Tick_Ms();
    s_snap.valid = 1;
}

void vision_init(uint32_t baud)
{
    k230_uart3_parser_init(&s_parser);
    s_snap.valid = 0;
    s_snap.count = 0;
    s_snap.stamp_ms = 0;
    Uart_PortInit(VIS_USART, baud, VIS_USART_IRQ);
}

void vision_poll(void)
{
    uint8_t b;
    while (Uart_PortReadByte(VIS_USART, &b)) {
        k230_uart3_parser_feed(&s_parser, &b, 1, on_frame, 0);
    }
}

int vision_ok(void)
{
    if (!s_snap.valid) {
        return 0;
    }
    return (Tick_Ms() - s_snap.stamp_ms) < VISION_TIMEOUT_MS;
}

void vision_get(vision_snap_t *out)
{
    *out = s_snap;
}

uint32_t vision_last_ms(void)
{
    return s_snap.stamp_ms;
}
