/*
* Network (session) menu for MenyooSP PS4.
* Adapted from OptiMenu's network.cpp / network_players.cpp (OptiTronOffical).
* GPL v3 as part of MenyooSP.
*/
#include "NetworkOptions.h"

#include "../macros.h"
#include "../Menu/Menu.h"
#include "../Menu/Routine.h"
#include "../Natives/natives2.h"
#include "../Scripting/Game.h"

#include <string>

namespace sub
{
	namespace
	{
		const int NET_MAX = 32;
		int selected = -1;
		int spectating = -1;
		int hidden = -1;
		Blip blips[NET_MAX] = {};
		bool showBlips = false;
		bool antiAttach = false, antiPtfx = false;
		bool voiceOff = false, voiceWasOff = false;

		void Say(const std::string& s) { Game::Print::PrintBottomLeft(s); }

		bool InSession() { return NETWORK_IS_SESSION_ACTIVE() != 0; }

		// Another player who is really there, with a ped.
		bool Remote(int id)
		{
			return id >= 0 && id < NET_MAX && id != PLAYER_ID()
				&& NETWORK_IS_PLAYER_ACTIVE(id) && DOES_ENTITY_EXIST(GET_PLAYER_PED(id));
		}

		std::string Name(int id)
		{
			const char* n = GET_PLAYER_NAME(id);
			return (n && n[0]) ? std::string(n) : std::string("(unnamed)");
		}

		void StopSpectating()
		{
			if (spectating < 0) return;
			NETWORK_SET_IN_SPECTATOR_MODE(false, PLAYER_PED_ID());
			spectating = -1;
		}

		// Moves only the local player (and their vehicle, if driving).
		void TeleportSelf(const Vector3& c)
		{
			Ped me = PLAYER_PED_ID();
			Entity what = me;
			if (IS_PED_IN_ANY_VEHICLE(me, false))
			{
				Vehicle v = GET_VEHICLE_PED_IS_IN(me, false);
				if (GET_PED_IN_VEHICLE_SEAT(v, -1, 0) == me) what = v;
			}
			SET_ENTITY_COORDS_NO_OFFSET(what, c.x, c.y, c.z + 1.0f, false, false, false);
		}
	}

	void NetworkSub_()
	{
		AddTitle("Network");

		if (!InSession())
		{
			AddOption("Nearby Players (Menyoo)", null, nullFunc, SUB::PLAYERSSUB);
			AddOption("~m~No active session");
			return;
		}

		bool info = false, nearest = false;
		AddOption("Nearby Players (Menyoo)", null, nullFunc, SUB::PLAYERSSUB);
		AddOption("Session Info", info);
		AddOption("Teleport To Nearest Player", nearest);
		AddToggle("Show Player Blips", showBlips);

		AddBreak("Players");
		for (int i = 0; i < NET_MAX; i++)
		{
			if (!Remote(i)) continue;
			bool pressed = false;
			AddOption(Name(i), pressed, nullFunc, SUB::NETWORKPLAYERSUB);
			if (pressed) selected = i;
		}

		if (info)
		{
			Say(std::to_string(NETWORK_GET_NUM_CONNECTED_PLAYERS()) + " players, "
				+ (NETWORK_IS_HOST() ? "you are host" : "not host"));
		}
		if (nearest)
		{
			Vector3 me = GET_ENTITY_COORDS(PLAYER_PED_ID(), true), best = me;
			float closest = 1e18f;
			for (int i = 0; i < NET_MAX; i++)
			{
				if (!Remote(i)) continue;
				Vector3 c = GET_ENTITY_COORDS(GET_PLAYER_PED(i), true);
				float dx = c.x - me.x, dy = c.y - me.y, d = dx * dx + dy * dy;
				if (d < closest) { closest = d; best = c; }
			}
			if (closest < 1e18f) TeleportSelf(best);
			else Say("No other players");
		}
	}

	void ProtectionsSub_()
	{
		AddTitle("Protections");
		bool clearObj = false;
		AddToggle("Anti Attach", antiAttach);
		AddToggle("Clear Effect Spam", antiPtfx);
		AddToggle("Voice Chat Off", voiceOff);
		AddOption("Clear Nearby Objects", clearObj);
		if (!InSession()) AddBreak("Toggles act in a session");

		if (clearObj)
		{
			Vector3 c = GET_ENTITY_COORDS(PLAYER_PED_ID(), true);
			CLEAR_AREA_OF_OBJECTS(c.x, c.y, c.z, 30.0f, 0);
		}
	}

	void SpawnerSub_()
	{
		AddTitle("Spawner");
		AddOption("Vehicles", null, nullFunc, SUB::SPAWNVEHICLE);
		AddOption("Objects (Spooner)", null, nullFunc, SUB::SPOONER_MAIN);
		AddOption("Player Model", null, nullFunc, SUB::MODELCHANGER);
	}

	void WorldSub_()
	{
		AddTitle("World");
		AddOption("Weather", null, nullFunc, SUB::WEATHEROPS);
		AddOption("Time", null, nullFunc, SUB::TIMEOPS);
	}

	void NetworkPlayerSub_()
	{
		if (!InSession() || !Remote(selected))
		{
			AddTitle("Player");
			AddOption("~m~Player has left");
			return;
		}
		AddTitle(Name(selected));

		bool tp = false, spec = false, way = false, join = false, hide = false, details = false;
		AddOption("Teleport To", tp);
		AddOption(spectating == selected ? "Stop Spectating" : "Spectate", spec);
		AddOption("Set Waypoint", way);
		AddOption("Join Their Vehicle", join);
		AddOption(hidden == selected ? "Show On My Screen" : "Hide On My Screen", hide);
		AddOption("Show Details", details);

		Ped ped = GET_PLAYER_PED(selected);
		if (tp) TeleportSelf(GET_ENTITY_COORDS(ped, true));
		if (spec)
		{
			if (spectating == selected) StopSpectating();
			else
			{
				StopSpectating();
				NETWORK_SET_IN_SPECTATOR_MODE(true, ped);
				spectating = selected;
			}
		}
		if (way)
		{
			Vector3 c = GET_ENTITY_COORDS(ped, true);
			SET_NEW_WAYPOINT(c.x, c.y);
		}
		if (join)
		{
			if (!IS_PED_IN_ANY_VEHICLE(ped, false)) { Say("Not in a vehicle"); return; }
			Vehicle v = GET_VEHICLE_PED_IS_IN(ped, false);
			int seats = GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS(v);
			for (int s = 0; s < seats; s++)
			{
				if (IS_VEHICLE_SEAT_FREE(v, s, 0))
				{
					SET_PED_INTO_VEHICLE(PLAYER_PED_ID(), v, s);
					return;
				}
			}
			Say("No free seat");
		}
		if (hide) hidden = (hidden == selected) ? -1 : selected;
		if (details) Say(Name(selected) + (IS_PLAYER_DEAD(selected) ? ": dead" : ": alive"));
	}

	void NetworkTick()
	{
		const bool session = InSession();

		if (spectating >= 0 && (!session || !Remote(spectating))) StopSpectating();
		if (hidden >= 0)
		{
			if (session && Remote(hidden)) SET_ENTITY_LOCALLY_INVISIBLE(GET_PLAYER_PED(hidden));
			else hidden = -1;
		}

		for (int i = 0; i < NET_MAX; i++)
		{
			const bool want = session && showBlips && Remote(i);
			if (blips[i] && !DOES_BLIP_EXIST(blips[i])) blips[i] = 0;
			if (want && !blips[i])
			{
				blips[i] = ADD_BLIP_FOR_ENTITY(GET_PLAYER_PED(i));
				SET_BLIP_COLOUR(blips[i], 2);
			}
			else if (!want && blips[i])
			{
				REMOVE_BLIP(&blips[i]);
				blips[i] = 0;
			}
		}

		if (!session) return;

		Ped me = PLAYER_PED_ID();
		if (antiAttach && !IS_PED_IN_ANY_VEHICLE(me, false) && IS_ENTITY_ATTACHED(me))
			DETACH_ENTITY(me, true, true);
		if (antiPtfx)
		{
			Vector3 c = GET_ENTITY_COORDS(me, true);
			REMOVE_PARTICLE_FX_IN_RANGE(c.x, c.y, c.z, 15.0f);
		}
		if (voiceOff != voiceWasOff)
		{
			voiceWasOff = voiceOff;
			NETWORK_SET_VOICE_ACTIVE(!voiceOff);
		}
	}
}
