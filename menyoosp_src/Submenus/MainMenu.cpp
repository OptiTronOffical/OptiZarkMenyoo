/*
* Menyoo PC - Grand Theft Auto V single-player trainer mod
* Copyright (C) 2019  MAFINS
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*/
#include "MainMenu.h"

#include "../macros.h"

#include "../Menu/Menu.h"
#include "../Menu/Routine.h"

#include "../Natives/natives2.h"

namespace sub
{
	void MainMenu()
	{
		AddTitle("OptiZarkMenyoo");

		AddOption("Player", null, nullFunc, SUB::PLAYEROPS);
		AddOption("Network", null, nullFunc, SUB::NETWORKSUB);
		AddOption("Protections", null, nullFunc, SUB::OZ_PROTECTIONS);
		AddOption("Teleport", null, nullFunc, SUB::TELEPORTOPS);
		AddOption("Weapon", null, nullFunc, SUB::WEAPONOPS);
		AddOption("Vehicle", null, nullFunc, SUB::VEHICLEOPS);
		AddOption("Spawner", null, nullFunc, SUB::OZ_SPAWNER);
		AddOption("World", null, nullFunc, SUB::OZ_WORLD);
		AddOption("Miscellaneous", null, nullFunc, SUB::MISCOPS);
		AddOption("Settings", null, nullFunc, SUB::SETTINGS);

		Static_240 = PLAYER_ID();
		Static_241 = PLAYER_PED_ID();
		Static_239 = GET_PLAYER_NAME(Static_240);
		Static_242 = GET_PLAYER_GROUP(Static_240);

	}

}




