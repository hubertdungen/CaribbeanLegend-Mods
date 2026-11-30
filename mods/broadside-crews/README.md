# Broadside Crews

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3844909623)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

A ship rarely carried enough men to fight both broadsides at once. When an enemy came up on one side, the gun crews crossed the deck and worked the guns facing him. The base game ignores this. Reload speed depends on your whole crew against the crew the whole ship needs, so a short-handed ship reloads slowly no matter how many guns it is really serving.

## What changes

Reload speed now looks at the guns actually being served:

- **Men per gun follow the calibre.** About 4 for a 6-pounder, 6 for a 12, 8 for an 18 and 12 for a 32-pounder, a little under the historical figures.
- **Only the guns being loaded count.** The game tracks which sides are loading, from the moment they fire until they report reloaded, and counts only their intact guns.
- **Sailors are not gunners, but they help.** The ship's minimum crew stays on sails and helm and lends a hand at about a third of a trained gunner's pace.
- **Crew quality still matters.** The gunners' experience multiplies the result, as in the base game.

The result is blended half and half with the base game, so nothing is ever blocked:

- **One side firing:** a little quicker than the base game.
- **Two sides at once:** a touch slower.
- **Three or more** (both broadsides plus chasers): clearly slower.

A short-handed crew feels it most, exactly as real crews did. Applies to every ship, AI included. The base game penalty for sailing below the minimum crew is unchanged.

## Compatibility

Uses the game's own #find / #replacewith patches on AICannon.c and AIShip.c, so it sits on top of the current game code and other mods. Tested on the November 2026 build with Direct Sail and Rebalanced Tactical Mode. Safe to add or remove mid-campaign.

## Made to work together

All DungenLabs mods were built and tested together, as part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643). That is the setup we support. Each of our mods also works on its own or next to any of the others, as long as its own requirements are active. Other mod setups may work, but we cannot promise it.

## The Harbour Accord family

Every part works on its own. Pick what you like.

- [Harbour Accord - Compatibility Pack](https://steamcommunity.com/sharedfiles/filedetails/?id=3844908924): makes the big freeplay mods work together on the current build.
- [Broadside Crews](https://steamcommunity.com/sharedfiles/filedetails/?id=3844909623): gun crews work the broadside that is fighting.
- [Ammunition by Role](https://steamcommunity.com/sharedfiles/filedetails/?id=3844910011): pirates cripple and board, merchants run, navies sink.
- [Storms Keep Moving](https://steamcommunity.com/sharedfiles/filedetails/?id=3844910380): storms move on while you wait in port.
- [Town Watch](https://steamcommunity.com/sharedfiles/filedetails/?id=3845047421): the garrison answers crimes in town, and a bribe can buy you two quiet hours.
- [Flag Merchant](https://steamcommunity.com/sharedfiles/filedetails/?id=3845047814): smugglers sell foreign colours.
- [Steel and Shot](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048103): blades and guns hurt everyone the same, no more spongy enemies.
- [Street Brawls](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048519): the odd street fight breaks out in town.
- [Trader's Credit](https://steamcommunity.com/sharedfiles/filedetails/?id=3845048760): a trader short of coin keeps the rest as credit for other goods, fairer prices.
- [Shore Party](https://steamcommunity.com/sharedfiles/filedetails/?id=3845049453): take up to three gunners from your crew ashore.
- [RED MODE](https://steamcommunity.com/sharedfiles/filedetails/?id=3845259757): a hardcore switch that makes everyone mortal, quest characters included.
- [Sky Above](https://steamcommunity.com/sharedfiles/filedetails/?id=3845313699): look up at the sky, the sails and the rigging from your ship.
- [Grapple and Board](https://steamcommunity.com/sharedfiles/filedetails/?id=3845825424): real crews in waves, knock-outs, prisoners and joint boardings with your squadron.
- [Up from the Ranks](https://steamcommunity.com/sharedfiles/filedetails/?id=3846409699): promote a sailor from your crew to officer or captain.

All of them are part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643).

Made by [DLForge](https://dlforge.dungenlabs.com), a DungenLabs team.
