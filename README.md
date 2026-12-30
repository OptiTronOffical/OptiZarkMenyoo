# OptiZarkMenyoo for PS4 (GTA V `CUSA00411` v1.57, GoldHEN PRX)

<a href="https://ibb.co/278jdYxz"><img src="https://i.ibb.co/Z6Hhx15Q/menu.jpg" alt="menu" border="0"></a>
<a href="https://ibb.co/6RYbwsXd"><img src="https://i.ibb.co/Rp2PbHj5/sub.jpg" alt="sub" border="0"></a>

OptiZarkMenyoo is a modified version of the PS4 port of [MenyooSP](https://github.com/MAFINS/MenyooSP) with a new menu theme and category layout, plus the Network menu from MenyooMP.

> **Status:** 1.0 builds and has been tested on a 13.52 pro console on gta 1.57 cusa00411.
>
> It does not create sessions or connect to GTA Online. Use it in Story Mode or in private sessions where everyone has agreed, not on official online services.

## Changes from MenyooMP
- New header, colours and footer in an Ozark-like style
- Main menu: Player, Network, Protections, Teleport, Weapon, Vehicle, Spawner, World, Miscellaneous, Settings
- New Protections, Spawner and World submenus
- Settings are saved to `optizarkConfig.ini`, so an existing `menyooConfig.ini` is left untouched (its settings are not carried over)

## Install
1. Copy `optizarkmenyoo_ps4.prx` to `/data/GoldHEN/plugins/`.
2. Keep your existing `/data/menyooStuff/` folder.
3. In `/data/GoldHEN/plugins.ini`, replace the MenyooMP or MenyooSP line with:
   ```ini
   [CUSA00411]
   /data/GoldHEN/plugins/optizarkmenyoo_ps4.prx
   ```
4. Open the menu with R1 + D-Pad Left.

## Build
Needs LLVM 18, the OpenOrbis toolchain and the GoldHEN Plugins SDK (built, in the folder next to this one). Set `OO_PS4_TOOLCHAIN`, then run `make`.

## Credits and license
- Menyoo by MAFINS; original PS4 port by [adri22235](https://github.com/adri22235/MenyooSP-PS4)
- Network code adapted from [OptiMenu](https://github.com/OptiTronOffical/OptiMenu) by OptiTronOffical
- Menu style inspired by Ozark/Purge; no code from Purge is included
- Licensed under GPL v3 (see `LICENSE`)
