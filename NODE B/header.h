#include<stdio.h>
#define TRIG (1<<8)
#define ECHO (1<<9)
typedef unsigned int u32;
typedef unsigned char u8;
extern void delay_sec(unsigned int sec);
extern void delay_ms(unsigned int ms);
extern void delay_us(unsigned int us);
extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void lcd_init(void);
extern void lcd_string(char*p);
extern void lcd_integer(int num);
extern void lcd_float(float f);
extern void lcd_cgram(void);
extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern char * uart0_rx_string(void);
extern void uart0_tx_string(unsigned char*p);
extern void uart0_integer(int num);
extern void uart0_float(float f);
extern void adc_init(void);
extern int adc_read(unsigned int ch_num);
extern void can1_init(void);
extern void config_vic_for_can1(void);
extern void init_ext_intr_pro(void);
extern void ext0_HL_handler(void) __irq;
extern void ext1_IL_handler(void) __irq;
extern void ext2_CL_handler(void) __irq;
extern u32 measure_distance(void);
extern void timer1_handler(void) __irq;
extern void timer1_init(void);
typedef struct CAN1_MSG{

	u32 id;

	u32 byteA;

	u32 byteB;

	u8 rtr;

	u8 dlc;

	u8 ff;

}CAN1;
extern void can1_tx(CAN1 v);
extern void can1_rx(CAN1 *ptr);
