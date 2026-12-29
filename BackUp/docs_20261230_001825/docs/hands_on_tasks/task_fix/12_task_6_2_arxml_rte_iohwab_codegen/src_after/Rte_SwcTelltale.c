/**
 * AS - the open source Automotive Software on https://github.com/parai
 *
 * Copyright (C) 2017-2026 AS <parai@foxmail.com>
 *
 * AUTOSAR Classic Telltale Manager SWC implementation.
 * Uses 100% auto-generated RTE APIs (Rte_Cfg.h / Rte.c) and IoHwAb (IoHwAb_Cfg.h / IoHwAb_Cfg.c).
 * Contains ZERO #include "Dio.h", ZERO DIO_CHL_* symbols, and ZERO hand-written IoHwAb glue.
 */
/* ============================ [ INCLUDES  ] ====================================================== */
#include "Os.h"
#include "Rte_Cfg.h"
/* ============================ [ MACROS    ] ====================================================== */
#define TELLTALE_MGR_PERIOD 5
#define mMS2Ticks(t) (((t)+TELLTALE_MGR_PERIOD-1)/TELLTALE_MGR_PERIOD)
/* ============================ [ TYPES     ] ====================================================== */
enum
{
	eTelltaleStatusOff = 0,
	eTelltaleStatusOn,
	eTelltaleStatus1Hz,
	eTelltaleStatus2Hz,
	eTelltaleStatus3Hz,
	eTelltaleStatusMax
};
/* ============================ [ DECLARES  ] ====================================================== */
/* ============================ [ DATAS     ] ====================================================== */
static TimerType        TellatleTimer[eTelltaleStatusMax];
static IoHwAb_LevelType TellatleLevel[eTelltaleStatusMax];

static const TimerType    TellatleHzCfg[eTelltaleStatusMax][2] =
{ /* { duty, period } */
	{mMS2Ticks(1000), mMS2Ticks(1000)-1}, /* eTelltaleStatusOff */
	{mMS2Ticks(0),    mMS2Ticks(0)   -1}, /* eTelltaleStatusOn */
	{mMS2Ticks(500),  mMS2Ticks(1000)-1}, /* eTelltaleStatus1Hz */
	{mMS2Ticks(250),  mMS2Ticks(500) -1}, /* eTelltaleStatus2Hz */
	{mMS2Ticks(167),  mMS2Ticks(333) -1}, /* eTelltaleStatus3Hz */
};
/* ============================ [ LOCALS    ] ====================================================== */
static Std_ReturnType (* const TelltaleReadPort[eTelltaleMax])(OnOff_T *data) =
{
	Rte_Read_TelltaleManager_TelltaleTPMSStatus,
	Rte_Read_TelltaleManager_TelltaleLowOilStatus,
	Rte_Read_TelltaleManager_TelltalePosLampStatus,
	Rte_Read_TelltaleManager_TelltaleTurnLeftStatus,
	Rte_Read_TelltaleManager_TelltaleTurnRightStatus,
	Rte_Read_TelltaleManager_TelltaleAutoCruiseStatus,
	Rte_Read_TelltaleManager_TelltaleHighBeamStatus,
	Rte_Read_TelltaleManager_TelltaleSeatbeltDriverStatus,
	Rte_Read_TelltaleManager_TelltaleSeatbeltPassengerStatus,
	Rte_Read_TelltaleManager_TelltaleAirbagStatus
};
/* ============================ [ FUNCTIONS ] ====================================================== */
void Swc_TelltaleManager(void)
{	/* period is 5ms */
	int i;
	OnOff_T status;

	for(i=0;i<eTelltaleStatusMax;i++)
	{
		TellatleTimer[i]++;
		if(TellatleTimer[i] < TellatleHzCfg[i][0])
		{ /* in the low duty */
			TellatleLevel[i] = IOHWAB_LOW; /* off the Telltale */
		}
		else
		{
			TellatleLevel[i] = IOHWAB_HIGH; /* on the Telltale */
			if(TellatleTimer[i] > TellatleHzCfg[i][1])
			{ /* reach the period */
				TellatleTimer[i] = 0;
				TellatleLevel[i] = IOHWAB_LOW; /* off the Telltale */
			}
		}
	}
	/* Read S/R ports via generated RTE & invoke IoHwAb via generated Client-Server Rte_Call_* */
	for(i=0; i<eTelltaleMax; i++)
	{
		status = OnOff_Off;
		if((E_OK == TelltaleReadPort[i](&status)) && (status < eTelltaleStatusMax))
		{
			(void)Rte_Call_TelltaleManager_IoHwAbTelltale_SetTelltale(
				(IoHwAb_TelltaleIdType)i,
				TellatleLevel[status]
			);
		}
	}
}
