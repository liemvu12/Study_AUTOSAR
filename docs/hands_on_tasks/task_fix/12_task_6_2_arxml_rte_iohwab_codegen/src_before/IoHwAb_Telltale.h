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
 * AUTOSAR Classic ECU Abstraction Layer (IoHwAb) interface for Telltale indicators.
 * Decouples Application SWC / RTE from MCAL Dio headers and DIO_CHL_* symbolic IDs.
 */
#ifndef IOHWAB_TELLTALE_H_
#define IOHWAB_TELLTALE_H_
/* ============================ [ INCLUDES  ] ====================================================== */
#include "IoHwAb_Types.h"
/* ============================ [ MACROS    ] ====================================================== */
/* ============================ [ TYPES     ] ====================================================== */
typedef enum
{
	eTelltaleTPMS = 0,
	eTelltaleLowOil,
	eTelltalePosLamp,
	eTelltaleTurnLeft,
	eTelltaleTurnRight,
	eTelltaleAutoCruise,
	eTelltaleHighBeam,
	eTelltaleSeatbeltDriver,
	eTelltaleSeatbeltPassenger,
	eTelltaleAirbag,
	eTelltaleMax
} IoHwAb_TelltaleIdType;
/* ============================ [ DECLARES  ] ====================================================== */
/* ============================ [ DATAS     ] ====================================================== */
/* ============================ [ LOCALS    ] ====================================================== */
/* ============================ [ FUNCTIONS ] ====================================================== */
Std_ReturnType IoHwAb_SetTelltale(IoHwAb_TelltaleIdType telltaleId, IoHwAb_LevelType level);

#endif /* IOHWAB_TELLTALE_H_ */
