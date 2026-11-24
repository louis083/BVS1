#include <stdint.h>
#include "process.h"
#define UART0_BASE 0x10000000UL
#define UART_THR    0
#define UART_LSR    5
#define UART_LSR_THRE 0x20

static volatile uint8_t *const uart0 = (volatile uint8_t *)UART0_BASE;

static void uart_putc(char c)
{
    while ((uart0[UART_LSR] & UART_LSR_THRE) == 0) {
    }

    uart0[UART_THR] = (uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        if (*s == '\n') {
            uart_putc('\r');
        }

        uart_putc(*s++);
    }
}

static void permute(char value[])
{
    char tmp;
    /* swap value[0] and value[1] */
    tmp = value[0];
    value[0] = value[1];
    value[1] = tmp;

    uart_puts("\nprocess: pause value:  ");
    uart_puts(value);
    uart_puts("\n");
    process_yield();

    /* swap value[2] and value[3] */
    tmp = value[2];
    value[2] = value[3];
    value[3] = tmp;
    }

static void worker(void){
	char value[] = "Louis";
	uart_puts("\ninitial value: ");
	uart_puts(value);
/* call permute(value) */
	permute(value);
/* print the final value */
	uart_puts(value);
/* exit */
	process_exit(0);
}
void main(void)
{
    struct process p;
	process_create(&p, worker);
	process_run(&p);
	if(p.state == READY){
		uart_puts("\nos: process yielded: ");
	}
	process_run(&p);
	if(p.state == FINISHED){
		uart_puts("\n\nprocess finished");
	}
}
