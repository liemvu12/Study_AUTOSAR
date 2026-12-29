/**
 * AS - the open source Automotive Software on https://github.com/parai
 *
 * Copyright (C) 2017 AS <parai@foxmail.com>
 *
 * This source code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 as published by the
 * Free Software Foundation; See <http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt>.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * AUTOSAR Classic ECU Abstraction Layer (IoHwAb) implementation for Telltale indicators.
 * Owns the hardware channel mapping (DIO_CHL_Telltale*) and is the sole caller of MCAL Dio.
 */
/* ============================ [ INCLUDES  ] ====================================================== */
#include "IoHwAb_Telltale.h"
#include "Dio.h"
/* ============================ [ MACROS    ] ====================================================== */
/* ============================ [ TYPES     ] ====================================================== */
/* ============================ [ DECLARES  ] ====================================================== */
/* ============================ [ DATAS     ] ====================================================== */
static const Dio_ChannelType TelltaleChannel[eTelltaleMax] =
{
	DIO_CHL_TelltaleTPMS,
	DIO_CHL_TelltaleLowOil,
	DIO_CHL_TelltalePosLamp,
	DIO_CHL_TelltaleTurnLeft,
	DIO_CHL_TelltaleTurnRight,
	DIO_CHL_TelltaleAutoCruise,
	DIO_CHL_TelltaleHighBeam,
	DIO_CHL_TelltaleSeatbeltDriver,
	DIO_CHL_TelltaleSeatbeltPassenger,
	DIO_CHL_TelltaleAirbag
};
/* ============================ [ LOCALS    ] ====================================================== */
/* ============================ [ FUNCTIONS ] ====================================================== */
Std_ReturnType IoHwAb_SetTelltale(IoHwAb_TelltaleIdType telltaleId, IoHwAb_LevelType level)
{
	Std_ReturnType ercd = E_NOT_OK;

	if((telltaleId < eTelltaleMax) && ((IOHWAB_LOW == level) || (IOHWAB_HIGH == level)))
	{
		Dio_WriteChannel(TelltaleChannel[telltaleId], (Dio_LevelType)level);
		ercd = E_OK;
	}

	return ercd;
}
