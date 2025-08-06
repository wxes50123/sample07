/***********************************************************************/
/*                                                                     */
/*  FILE        : Main.c                                   */
/*  DATE        :Tue, Oct 31, 2006                                     */
/*  DESCRIPTION :Main Program                                          */
/*  CPU TYPE    :                                                      */
/*                                                                     */
/*  NOTE:THIS IS A TYPICAL EXAMPLE.                                    */
/*                                                                     */
/***********************************************************************/
//#include "typedefine.h"
#ifdef __cplusplus
//#include <ios>                        // Remove the comment when you use ios
//_SINT ios_base::Init::init_cnt;       // Remove the comment when you use ios
#endif

#include <machine.h>
#include "iodefine.h"

#define SCI_GPIO_PODR (PORT2.PODR.BIT.B6)
#define PORT_LOW      (0)
#define PORT_HIGH     (1)

void main(void);
#ifdef __cplusplus
extern "C" {
void abort(void);
}
#endif

void cmi1_interrupt(void);
void sci_tx(unsigned char cnt_bit_tx);
void sci_tran(unsigned char data);
void set_port(unsigned char level);
static void initialize(void);
static unsigned char read_rx(void);
static unsigned char read_sw(void);
static void write_led(unsigned char data);

unsigned char rx                 = 0x00;
unsigned char sw                 = 0x00;
unsigned char sw_prev            = 0x00;
/*
unsigned char cnt                = 0x00;
unsigned char cnt_frame          = 0x00;
unsigned char cnt_s              = 0x00;
unsigned char cnt_m              = 0x00;
unsigned char cnt_h              = 0x00;
*/
unsigned char cnt_bit_rx         = 0x00;
unsigned char cnt_bit_tx         = 0x00;
unsigned char cnt_bus_idle       = 0x00;
unsigned char cnt_err            = 0x00;
unsigned char cnt_rx             = 0x00;
unsigned char cnt_tx             = 0x00;
unsigned char flag_bus_idle      = 0x01;
unsigned char flag_sampling      = 0x00;
unsigned char flag_tx            = 0x00;
unsigned char rx_bit[8]          = {0};
unsigned char tx_bit[8]          = {0};
unsigned char my_char_rx[256]    = {0};
unsigned char my_char_tx[256][9] = {
		{'A', 'D', 'D', 'S', ' ', '0', 0x0D, 0x0A},
		{'G', 'S', 'V', ' ', '4', '0', '0', 0x0D, 0x0A},
		{'P', 'O', 'W', 'E', 'R', ' ', '1', 0x0D, 0x0A},
		{'G', 'S', 'V', ' ', '4', '0', '0', 0x0D, 0x0A},
		{'G', 'S', 'I', ' ', '1', 0x0D, 0x0A},
		{'S', 'V', '?', 0x0D, 0x0A},
		{'S', 'I', '?', 0x0D, 0x0A},
		{'P', 'O', 'W', 'E', 'R', ' ', '0', 0x0D, 0x0A}
};

void main(void)
{
	initialize();
	PORT2.PODR.BIT.B2 = 0x01;
	PORT2.PODR.BIT.B4 = 0x00;
	PORT2.PODR.BIT.B6 = 0x01;
	PORTD.PODR.BIT.B0 = 0x01;
	PORTD.PODR.BIT.B1 = 0x01;
	PORTD.PODR.BIT.B2 = 0x01;
	PORTD.PODR.BIT.B3 = 0x01;
	PORTD.PODR.BIT.B4 = 0x01;
	PORTD.PODR.BIT.B5 = 0x01;
	PORTD.PODR.BIT.B6 = 0x01;
	PORTD.PODR.BIT.B7 = 0x01;

	SYSTEM.PRCR.WORD           = 0xA502;
	SYSTEM.MSTPCRA.BIT.MSTPA15 = 0x0000;
	SYSTEM.PRCR.WORD           = 0xA500;

	CMT1.CMCOR     = 780;
	CMT1.CMCR.WORD = 0x00C0;

	ICU.IPR[5].BIT.IPR  = 0x01;
	ICU.IER[3].BIT.IEN5 = 0x01;

	__setpsw_i();

	CMT.CMSTR0.BIT.STR1 = 0x0001;

	while(cnt_bus_idle < 20)
	{
		if(flag_sampling == 0x01)
		{
			flag_sampling = 0x00;
			rx = read_rx() & 0x01;
			if(rx == 0x00)
			{
				cnt_bus_idle = 0x00;
				flag_bus_idle = 0x00;
				cnt_rx = 0x00;
				cnt_tx = 0x00;
			}
			else
			{
				cnt_bus_idle++;
				flag_bus_idle = 0x01;
			}
		}
	}

	while(1)
	{
		if(flag_sampling == 0x01)
		{
			flag_sampling = 0x00;
			rx = read_rx() & 0x01;
			sw = read_sw();

			if(flag_bus_idle == 0x01)
			{
				if(rx == 0x01)
				{
					flag_bus_idle = 0x01;
					cnt_bit_rx = 0x00;
					if(((sw & 0x01) == 0x00) && ((sw_prev & 0x01) == 0x01))
					{
						sci_tran(my_char_tx[cnt_tx / 9][cnt_tx % 9]);
						flag_tx = 0x01;
						cnt_bit_tx = 0x00;
					}
				}
				else
				{
					flag_bus_idle = 0x00;
					cnt_bit_rx = 0x01;
				}
			}
			else
			{
				cnt_bit_rx++;
				if(cnt_bit_rx == 4)
				{
					rx_bit[0] = rx;
				}
				if(cnt_bit_rx == 6)
				{
					rx_bit[1] = rx;
				}
				if(cnt_bit_rx == 8)
				{
					rx_bit[2] = rx;
				}
				if(cnt_bit_rx == 10)
				{
					rx_bit[3] = rx;
				}
				if(cnt_bit_rx == 12)
				{
					rx_bit[4] = rx;
				}
				if(cnt_bit_rx == 14)
				{
					rx_bit[5] = rx;
				}
				if(cnt_bit_rx == 16)
				{
					rx_bit[6] = rx;
				}
				if(cnt_bit_rx == 18)
				{
					rx_bit[7] = rx;
				}
				if(cnt_bit_rx == 20)
				{
					flag_bus_idle = 0x01;
					cnt_bit_rx = 0x00;
					if(rx == 0x01)
					{
						my_char_rx[cnt_rx] = rx_bit[0]*1 + rx_bit[1]*2 + rx_bit[2]*4 + rx_bit[3]*8 + rx_bit[4]*16 + rx_bit[5]*32 + rx_bit[6]*64 + rx_bit[7]*128;
						cnt_rx++;
					}
					else
					{
						cnt_err++;
						write_led(cnt_err);
						__nop();
					}
				}
			}

			if(flag_tx == 0x01)
			{
				sci_tx(cnt_bit_tx / 2);
				cnt_bit_tx++;
				if(cnt_bit_tx == 20)
				{
					cnt_bit_tx = 0x00;
					cnt_tx++;
					if((cnt_tx % 9) == 0x00)
					{
						flag_tx = 0x00;
					}
					else
					{
						sci_tran(my_char_tx[cnt_tx / 9][cnt_tx % 9]);
						cnt_bit_tx = 0x00;
					}
				}
			}

			/*
			cnt++;
			if(cnt == 40)
			{
				cnt = 0x00;
				cnt_frame++;
				if(cnt_frame == 240)
				{
					cnt_frame = 0x00;
					cnt_s++;
					if(cnt_s == 60)
					{
						cnt_s = 0x00;
						cnt_m++;
						if(cnt_m == 60)
						{
							cnt_m = 0x00;
							cnt_h++;
							if(cnt_h == 24)
							{
								cnt_h = 0x00;
							}
						}
					}
				}
			}
			*/

			sw_prev = sw;
		}
	}
}

void cmi1_interrupt(void)
{
	flag_sampling = 0x01;
}

void sci_tx(unsigned char cnt_bit_tx)
{
	if(cnt_bit_tx == 0x00)
	{
		set_port(PORT_LOW);
	}
	else if(cnt_bit_tx == 0x01)
	{
		if(tx_bit[0] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x02)
	{
		if(tx_bit[1] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x03)
	{
		if(tx_bit[2] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x04)
	{
		if(tx_bit[3] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x05)
	{
		if(tx_bit[4] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x06)
	{
		if(tx_bit[5] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x07)
	{
		if(tx_bit[6] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x08)
	{
		if(tx_bit[7] == 0x00)
		{
			set_port(PORT_LOW);
		}
		else
		{
			set_port(PORT_HIGH);
		}
	}
	else if(cnt_bit_tx == 0x09)
	{
		set_port(PORT_HIGH);
	}
	else
	{
		__nop();
	}
}

void sci_tran(unsigned char data)
{
	unsigned char temp = 0x00;
	temp = data;
	tx_bit[7] = temp / 128;
	temp = temp % 128;
	tx_bit[6] = temp / 64;
	temp = temp % 64;
	tx_bit[5] = temp / 32;
	temp = temp % 32;
	tx_bit[4] = temp / 16;
	temp = temp % 16;
	tx_bit[3] = temp / 8;
	temp = temp % 8;
	tx_bit[2] = temp / 4;
	temp = temp % 4;
	tx_bit[1] = temp / 2;
	temp = temp % 2;
	tx_bit[0] = temp;
}

void set_port(unsigned char level)
{
	SCI_GPIO_PODR = level;
}

static void initialize(void)
{
	PORT2.PDR.BIT.B2 = 0x01;
	PORT2.PDR.BIT.B4 = 0x01;
	PORT2.PDR.BIT.B6 = 0x01;
	PORT3.PDR.BIT.B0 = 0x00;

	PORTB.PDR.BIT.B0 = 0x00;
	PORTB.PDR.BIT.B1 = 0x00;

	PORTD.PDR.BIT.B0 = 0x01;
	PORTD.PDR.BIT.B1 = 0x01;
	PORTD.PDR.BIT.B2 = 0x01;
	PORTD.PDR.BIT.B3 = 0x01;
	PORTD.PDR.BIT.B4 = 0x01;
	PORTD.PDR.BIT.B5 = 0x01;
	PORTD.PDR.BIT.B6 = 0x01;
	PORTD.PDR.BIT.B7 = 0x01;
}

static unsigned char read_rx(void)
{
	return PORT3.PIDR.BYTE;
}

static unsigned char read_sw(void)
{
	return PORTB.PIDR.BYTE;
}

static void write_led(unsigned char data)
{
	unsigned char led;

	led = data ^ 0xFF;
	PORTD.PODR.BYTE = led;
}

#ifdef __cplusplus
void abort(void)
{

}
#endif
