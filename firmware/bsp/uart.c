/*
 * uart.c — USART1 调试 + USART2/USART6 环形接收
 * 中断里只收字节，解析放主循环。
 */
#include "bsp.h"

#define RX_RING_SIZE 512
#define TX_TIMEOUT_LOOPS 2000000UL

static volatile char s_rx_ring[RX_RING_SIZE];
static volatile uint16_t s_rx_head;
static volatile uint16_t s_rx_tail;
static volatile uint32_t s_rx_overflow;

static char s_line[128];
static int s_line_len;

#define PORT_RING 256
static volatile uint8_t s_imu_ring[PORT_RING];
static volatile uint16_t s_imu_head, s_imu_tail;
static volatile uint8_t s_vis_ring[PORT_RING];
static volatile uint16_t s_vis_head, s_vis_tail;

static uint32_t usart_pclk(uint32_t usart)
{
    return (usart == USART1_BASE || usart == USART6_BASE) ? Apb2Clock : Apb1Clock;
}

static void usart_hw_init(uint32_t usart, uint32_t baud)
{
    uint32_t pclk = usart_pclk(usart);
    uint32_t div = (25UL * pclk) / (4UL * baud);
    uint32_t mant = div / 100UL;
    uint32_t frac = ((div - mant * 100UL) * 16UL + 50UL) / 100UL;

    USART_CR1(usart) = 0UL;
    USART_BRR(usart) = (mant << 4) | (frac & 0xFUL);
    USART_CR1(usart) = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
}

static void nvic_enable(uint32_t irq)
{
    NVIC_IPR(irq / 4) |= (1UL << (8UL * (irq % 4)));
    NVIC_ISER(irq / 32) = 1UL << (irq % 32);
}

void Uart_Init(uint32_t usart, uint32_t baud)
{
    if (usart == USART1_BASE) {
        RCC_APB2ENR |= RCC_APB2ENR_USART1EN;
    }
    usart_hw_init(usart, baud);
    if (usart == DBG_USART) {
        nvic_enable(DBG_USART_IRQ);
    }
}

void Uart_PortInit(uint32_t usart, uint32_t baud, uint32_t irq)
{
    if (usart == USART2_BASE) {
        RCC_APB1ENR |= RCC_APB1ENR_USART2EN;
        s_imu_head = s_imu_tail = 0;
    } else if (usart == USART6_BASE) {
        RCC_APB2ENR |= RCC_APB2ENR_USART6EN;
        s_vis_head = s_vis_tail = 0;
    }
    usart_hw_init(usart, baud);
    nvic_enable(irq);
}

void Uart_Putc(char c)
{
    uint32_t guard = TX_TIMEOUT_LOOPS;

    while (((USART_SR(DBG_USART) & USART_SR_TXE) == 0UL) && (guard-- != 0UL)) {
    }
    USART_DR(DBG_USART) = (uint32_t)(uint8_t)c;
}

void Uart_WriteN(const char *s, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        if (s[i] == '\n') {
            Uart_Putc('\r');
        }
        Uart_Putc(s[i]);
    }
}

void Uart_Write(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            Uart_Putc('\r');
        }
        Uart_Putc(*s++);
    }
}

void Uart_TxBlocking(const char *s, uint32_t len)
{
    Uart_WriteN(s, len);
}

void Uart_PortWrite(uint32_t usart, const uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        uint32_t guard = TX_TIMEOUT_LOOPS;
        while (((USART_SR(usart) & USART_SR_TXE) == 0UL) && (guard-- != 0UL)) {
        }
        USART_DR(usart) = data[i];
    }
}

int Uart_ReadByte(char *c)
{
    if (s_rx_tail == s_rx_head) {
        return 0;
    }
    *c = s_rx_ring[s_rx_tail];
    s_rx_tail = (uint16_t)((s_rx_tail + 1UL) % RX_RING_SIZE);
    return 1;
}

int Uart_RxOverflow(void)
{
    return (int)s_rx_overflow;
}

int Uart_GetLine(char *buf, int max_len)
{
    char c;

    while (Uart_ReadByte(&c)) {
        if (c == '\r' || c == '\n') {
            if (s_line_len == 0) {
                continue;
            }
            s_line[s_line_len] = '\0';
            int n = s_line_len;
            s_line_len = 0;
            for (int i = 0; i < n && i < (max_len - 1); i++) {
                buf[i] = s_line[i];
            }
            buf[(n < (max_len - 1)) ? n : (max_len - 1)] = '\0';
            return 1;
        }
        if (s_line_len < (int)sizeof(s_line) - 1) {
            s_line[s_line_len++] = c;
        }
    }
    return 0;
}

static void ring_push(volatile uint8_t *ring, volatile uint16_t *head,
                      volatile uint16_t *tail, uint8_t b)
{
    uint16_t next = (uint16_t)((*head + 1U) % PORT_RING);
    if (next != *tail) {
        ring[*head] = b;
        *head = next;
    }
}

int Uart_PortReadByte(uint32_t usart, uint8_t *out)
{
    if (usart == USART2_BASE) {
        if (s_imu_tail == s_imu_head) {
            return 0;
        }
        *out = s_imu_ring[s_imu_tail];
        s_imu_tail = (uint16_t)((s_imu_tail + 1U) % PORT_RING);
        return 1;
    }
    if (usart == USART6_BASE) {
        if (s_vis_tail == s_vis_head) {
            return 0;
        }
        *out = s_vis_ring[s_vis_tail];
        s_vis_tail = (uint16_t)((s_vis_tail + 1U) % PORT_RING);
        return 1;
    }
    return 0;
}

void USART1_IRQHandler(void)
{
    uint32_t sr = USART_SR(DBG_USART);

    if (sr & USART_SR_RXNE) {
        char c = (char)(USART_DR(DBG_USART) & 0xFFUL);
        uint16_t next = (uint16_t)((s_rx_head + 1UL) % RX_RING_SIZE);

        if (next != s_rx_tail) {
            s_rx_ring[s_rx_head] = c;
            s_rx_head = next;
        } else {
            s_rx_overflow++;
        }
    } else if (sr & USART_SR_ORE) {
        (void)USART_DR(DBG_USART);
    }
}

void USART2_IRQHandler(void)
{
    uint32_t sr = USART_SR(USART2_BASE);

    if (sr & USART_SR_RXNE) {
        ring_push(s_imu_ring, &s_imu_head, &s_imu_tail,
                  (uint8_t)(USART_DR(USART2_BASE) & 0xFFUL));
    } else if (sr & USART_SR_ORE) {
        (void)USART_DR(USART2_BASE);
    }
}

void USART6_IRQHandler(void)
{
    uint32_t sr = USART_SR(USART6_BASE);

    if (sr & USART_SR_RXNE) {
        ring_push(s_vis_ring, &s_vis_head, &s_vis_tail,
                  (uint8_t)(USART_DR(USART6_BASE) & 0xFFUL));
    } else if (sr & USART_SR_ORE) {
        (void)USART_DR(USART6_BASE);
    }
}
