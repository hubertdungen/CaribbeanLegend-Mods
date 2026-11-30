# Caribbean Legend Mods by DL Forge

Twenty mods for [Caribbean Legend: Age of Pirates](https://store.steampowered.com/app/3549020/), built and tested together on the November 2026 game update. Every mod is free on the Steam Workshop.

**Play them all: [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643)**, the Workshop collection where they live next to the other mods we recommend.

## The mods

<!-- mods -->
| Mod | What it does | Workshop |
|---|---|---|
| [Harbour Accord - Compatibility Pack](mods/harbour-accord) | Makes the big freeplay mods work together on the current build. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3844908924) |
| [Broadside Crews](mods/broadside-crews) | Gun crews work the broadside that is fighting. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3844909623) |
| [Ammunition by Role](mods/ammunition-by-role) | Pirates cripple and board, merchants run, navies sink. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3844910011) |
| [Storms Keep Moving](mods/storms-keep-moving) | Storms move on while you wait in port. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3844910380) |
| [Town Watch](mods/town-watch) | The garrison answers crimes in town, and a bribe can buy you two quiet hours. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845047421) |
| [Flag Merchant](mods/flag-merchant) | Smugglers sell foreign colours. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845047814) |
| [Steel and Shot](mods/steel-and-shot) | Blades and guns hurt everyone the same, no more spongy enemies. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048103) |
| [Street Brawls](mods/street-brawls) | The odd street fight breaks out in town. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048519) |
| [Trader's Credit](mods/traders-credit) | A trader short of coin keeps the rest as credit for other goods. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048760) |
| [Shore Party](mods/shore-party) | Take up to three gunners from your crew ashore. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845049453) |
| [RED MODE](mods/red-mode) | A hardcore switch that makes everyone mortal, quest characters included. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845259757) |
| [Sky Above](mods/sky-above) | Look up at the sails and the sky from your ship. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845313699) |
| [Grapple and Board](mods/grapple-and-board) | Real crews board in waves, with knock-outs and prisoners. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3845825424) |
| [Up from the Ranks](mods/up-from-the-ranks) | Promote a sailor from your crew to officer or captain. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846409699) |
| [Crew Weight Fix](mods/crew-weight-fix) | The hold always counts every man aboard. | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478183) |
| [Realistic Weights](mods/realistic-weights) | Heavier men and guns, Crew Weight Fix included. Pick one of the two. **WIP** | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478885) |
| [Mixed Guns](mods/mixed-guns) | Bow and stern chasers with their own calibre. **WIP** | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846479380) |
| [Captains' Orders](mods/captains-orders) | Send captains to trade and fight on the world map. **WIP** | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846479974) |
| [Officers in Battle](mods/officers-in-battle) | Your officers steer and fire while you command. **WIP** | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3846947908) |
| [Voices of the Nations](mods/voices-of-the-nations) | Towns greet you in their own language. **WIP** | [Subscribe](https://steamcommunity.com/sharedfiles/filedetails/?id=3847646725) |
<!-- /mods -->

WIP marks the newest, lightly tested mods.

## Install

The easy way is to subscribe on the Workshop, one mod at a time or through the [collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643). Steam keeps them up to date.

By hand, from this repository:

1. Copy a mod's `mod` folder into the game folder and give it a name, for example `overlay_dl_town_watch`.
2. Add that name as a new line in `overlays.txt`, in the game folder.
3. Start the game.

Use one way per mod. Loading the same mod from the Workshop and from `overlays.txt` applies its patches twice and the game fails with “fail to create program”.

[Harbour Accord](mods/harbour-accord) and the audio of [Voices of the Nations](mods/voices-of-the-nations) come only from the Workshop.

## What is in each folder

| Path | Content |
|---|---|
| `mods/<mod>/README.md` | Description, requirements and compatibility |
| `mods/<mod>/mod/` | The files published on the Workshop |
| `mods/<mod>/source/` | Build scripts (Captains' Orders, Officers in Battle) and the voice lines and scripts (Voices of the Nations) |
| `mods/harbour-accord/patches/` | The hunks of Harbour Accord written by DL Forge |
| `tools/sync.py` | Refreshes `mods/` from the Workshop items |

The mods use the game's own `#find` / `#replacewith` patch format. A patch changes a few lines of a game script and leaves the rest alone, which is why several mods can touch the same file.

## Bugs and ideas

Open an issue here or leave a comment on the mod's Workshop page.

## Licence and credits

The DL Forge code is under the [MIT licence](LICENSE). Read [NOTICE](NOTICE) for what the licence leaves out: the game, the other authors' mods and the voice models.

Caribbean Legend belongs to its developers and publisher. This is a fan project with no affiliation to them.

<p align="center"><a href="https://dlforge.dungenlabs.com"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/dlforge-logo-negative.svg"><img src="docs/dlforge-logo.svg" alt="DL Forge" width="120"></picture></a></p>
