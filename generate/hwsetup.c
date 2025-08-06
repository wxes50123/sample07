/************************************************************************
*
* Device     : RX/RX600/RX65N
*
* File Name  : hwsetup.c
*
* Abstract   : Hardware Setup file.
*
* History    : 0.5A  (2015-11-20)  [Hardware Manual Revision : 0.50]
*
* NOTE       : THIS IS A TYPICAL EXAMPLE.
*
* Copyright (C) 2015 Renesas Electronics Corporation.
*
************************************************************************/

#include "iodefine.h"
#ifdef __cplusplus
extern "C" {
#endif
extern void HardwareSetup(void);
#ifdef __cplusplus
}
#endif

static void set_X(void);

static void set_X(void)
{
	int i;
	volatile unsigned char dummy;

	SYSTEM.PRCR.WORD = 0xA50B;
	SYSTEM.MOFCR.BYTE = 0x00;

	if(1 == SYSTEM.HOCOCR.BIT.HCSTP)
	{
		SYSTEM.HOCOPCR.BYTE = 0x00;
		SYSTEM.HOCOCR.BYTE = 0x01;

		while(1 == SYSTEM.OSCOVFSR.BIT.HCOVF)
		{
			;
		}

		SYSTEM.HOCOCR2.BYTE = 0x02;
		SYSTEM.HOCOCR.BYTE = 0x00;

		if(0x00 == SYSTEM.HOCOCR.BYTE)
		{
			__nop();
		}
	}

	while(0 == SYSTEM.OSCOVFSR.BIT.HCOVF)
	{
		//Wait for HOCO become stable.
	}

	SYSTEM.MOSCCR.BYTE = 0x01;
	if(0x01 == SYSTEM.MOSCCR.BYTE)
	{
		__nop();
	}

	if(0 == SYSTEM.RSTSR1.BIT.CWSF)
	{
		RTC.RCR4.BIT.RCKSEL = 0;
		for(i = 0; i < 4; i++)
		{
			dummy = RTC.RCR4.BYTE;
		}
		if(0 != RTC.RCR4.BIT.RCKSEL)
		{
			__nop();
		}

		RTC.RCR3.BIT.RTCEN = 0;
		for(i = 0; i < 4; i++)
		{
			dummy = RTC.RCR3.BYTE;
		}
		if(0 != RTC.RCR3.BIT.RTCEN)
		{
			__nop();
		}

		SYSTEM.SOSCCR.BYTE = 0x01;
		if(0x01 != SYSTEM.SOSCCR.BYTE)
		{
			__nop();
		}

		while(0 != SYSTEM.OSCOVFSR.BIT.SOOVF)
		{
			;
		}
	}

	else
	{
		SYSTEM.SOSCCR.BYTE = 0x01;
		if(0x01 != SYSTEM.SOSCCR.BYTE)
		{
			__nop();
		}

		while(0 != SYSTEM.OSCOVFSR.BIT.SOOVF)
		{
			;
		}
	}

	SYSTEM.PLLCR.WORD = 0x1710;
	SYSTEM.PLLCR2.BYTE = 0x00;

	while(0 == SYSTEM.OSCOVFSR.BIT.PLOVF)
	{
		;
	}

	SYSTEM.SCKCR.LONG = 0x21411222;
	while(0x21411222 != SYSTEM.SCKCR.LONG)
	{
		;
	}

	SYSTEM.SCKCR2.WORD = 0x0041;
	while(0x0041 != SYSTEM.SCKCR2.WORD)
	{
		;
	}

	SYSTEM.ROMWT.BYTE = 0x02;
	while(0x02 != SYSTEM.ROMWT.BYTE)
	{
		;
	}

	SYSTEM.SCKCR3.WORD = 0x0400;
	while(0x0400 != SYSTEM.SCKCR3.WORD)
	{
		;
	}

	SYSTEM.LOCOCR.BYTE = 0x01;
	SYSTEM.PRCR.WORD = 0xA500;
}

void HardwareSetup(void)
{
	set_X();
/*
 BSC.CS0MOD.WORD = 0x1234;
 BSC.CS7CNT.WORD = 0x5678;
  
 SCI0.SCR.BIT.TE  = 0;
 SCI0.SCR.BIT.RE  = 0;
 SCI0.SCR.BIT.TE  = 1;
 SCI2.SSR.BIT.PER = 0;

 TMR0.TCR.BYTE = 0x12;
 TMR1.TCR.BYTE = 0x12;
 TMR2.TCR.BYTE = 0x12;
 
 P0.DDR.BYTE = 0x12;
 P1.DDR.BYTE = 0x12;
*/
}
