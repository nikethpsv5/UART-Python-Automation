#include <stdint.h>
#include <string.h>

/* ================= RCC REGISTERS ================= */

#define RCC_AHBENR     (*(volatile uint32_t *)0x40021014)
#define RCC_APB2ENR    (*(volatile uint32_t *)0x40021018)

/* ================= GPIOA REGISTERS ================= */

#define GPIOA_MODER    (*(volatile uint32_t *)0x48000000)
#define GPIOA_AFRH     (*(volatile uint32_t *)0x48000024)

/* ================= GPIOE REGISTERS ================= */

#define GPIOE_MODER    (*(volatile uint32_t *)0x48001000)
#define GPIOE_ODR      (*(volatile uint32_t *)0x48001014)

/* ================= USART1 REGISTERS ================= */

#define USART1_CR1     (*(volatile uint32_t *)0x40013800)
#define USART1_CR2     (*(volatile uint32_t *)0x40013804)
#define USART1_CR3     (*(volatile uint32_t *)0x40013808)
#define USART1_BRR     (*(volatile uint32_t *)0x4001380C)
#define USART1_ISR     (*(volatile uint32_t *)0x4001381C)
#define USART1_RDR     (*(volatile uint32_t *)0x40013824)
#define USART1_TDR     (*(volatile uint32_t *)0x40013828)

/* ================= UART CONFIGURATION ================= */

#define UART_CLOCK_HZ  8000000U
#define UART_BAUDRATE  9600U

#define LED_PIN        9U

/* ================= UART FUNCTIONS ================= */

void UART1_Init(void)
{
    /* Enable GPIOA clock */
    RCC_AHBENR |= (1U << 17);

    /* Enable USART1 clock */
    RCC_APB2ENR |= (1U << 14);

    /* PA9 and PA10 Alternate Function mode */
    GPIOA_MODER &= ~((3U << 18) | (3U << 20));
    GPIOA_MODER |=  ((2U << 18) | (2U << 20));

    /* PA9 = AF7, PA10 = AF7 */
    GPIOA_AFRH &= ~((0xFU << 4) | (0xFU << 8));
    GPIOA_AFRH |=  ((7U << 4) | (7U << 8));

    /* Disable USART before configuration */
    USART1_CR1 = 0;
    USART1_CR2 = 0;
    USART1_CR3 = 0;

    /* Baud rate = 9600 */
    USART1_BRR = (UART_CLOCK_HZ + (UART_BAUDRATE / 2U))
                 / UART_BAUDRATE;

    /* Enable USART, transmitter and receiver */
    USART1_CR1 |= (1U << 0);  /* UE */
    USART1_CR1 |= (1U << 3);  /* TE */
    USART1_CR1 |= (1U << 2);  /* RE */
}

void UART_SendChar(char data)
{
    /* Wait until TXE = 1 */
    while (!(USART1_ISR & (1U << 7)))
    {
    }

    USART1_TDR = (uint8_t)data;
}

void UART_SendString(const char *str)
{
    while (*str)
    {
        UART_SendChar(*str++);
    }

    /* Wait until transmission complete */
    while (!(USART1_ISR & (1U << 6)))
    {
    }
}

char UART_ReceiveChar(void)
{
    /* Wait until RXNE = 1 */
    while (!(USART1_ISR & (1U << 5)))
    {
    }

    return (char)USART1_RDR;
}

/* ================= LED CONFIGURATION ================= */

void LED_Init(void)
{
    /* Enable GPIOE clock */
    RCC_AHBENR |= (1U << 21);

    /* PE9 as output */
    GPIOE_MODER &= ~(3U << (LED_PIN * 2U));
    GPIOE_MODER |=  (1U << (LED_PIN * 2U));

    /* LED OFF initially */
    GPIOE_ODR &= ~(1U << LED_PIN);
}

void LED_ON(void)
{
    GPIOE_ODR |= (1U << LED_PIN);
}

void LED_OFF(void)
{
    GPIOE_ODR &= ~(1U << LED_PIN);
}

/* ================= COMMAND PROCESSING ================= */

void Process_Command(char *command)
{
    if (strcmp(command, "PING") == 0)
    {
        UART_SendString("PONG\r\n");
    }
    else if (strcmp(command, "STATUS") == 0)
    {
        UART_SendString("DEVICE_OK\r\n");
    }
    else if (strcmp(command, "VERSION") == 0)
    {
        UART_SendString("FW_VERSION=1.0\r\n");
    }
    else if (strcmp(command, "LED_ON") == 0)
    {
        LED_ON();
        UART_SendString("LED_ON_OK\r\n");
    }
    else if (strcmp(command, "LED_OFF") == 0)
    {
        LED_OFF();
        UART_SendString("LED_OFF_OK\r\n");
    }
    else if (strncmp(command, "ECHO:", 5) == 0)
    {
        UART_SendString(command);
        UART_SendString("Hello\r\n");
    }
    else if (strcmp(command, "HELP") == 0)
    {
        UART_SendString(
            "COMMAND_LIST: PING, STATUS, VERSION, "
            "LED_ON, LED_OFF, ECHO:<text>, HELP\r\n"
        );
    }
    else
    {
        UART_SendString("ERROR:UNKNOWN_COMMAND\r\n");
    }
}

/* ================= MAIN PROGRAM ================= */

int main(void)
{
    char command[64];
    uint32_t index = 0;
    char received;

    UART1_Init();
    LED_Init();

    UART_SendString("STM32 UART COMMAND SYSTEM READY\r\n");

    while (1)
    {
        received = UART_ReceiveChar();

        /* Process command on Enter (CR or LF) */
        if ((received == '\r') || (received == '\n'))
        {
            if (index > 0)
            {
                command[index] = '\0';

                Process_Command(command);

                index = 0;
            }
        }
        else
        {
            /* Store received characters */
            if (index < sizeof(command) - 1U)
            {
                command[index++] = received;
            }
            else
            {
                UART_SendString("ERROR:COMMAND_TOO_LONG\r\n");
                index = 0;
            }
        }
    }
}
