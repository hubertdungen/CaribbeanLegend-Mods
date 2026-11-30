# Realistic Weights (WIP)

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478885)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

**Work in progress.** This mod is new and has had little testing so far. Expect rough edges, and please report anything odd in the comments, with your compile.log and error.log if the game misbehaves.

A man with his hammock, chest and water takes room. A 24 pounder weighs about two and a half tons. In the stock game a sailor weighs one cargo unit and that gun weighs twelve. This mod brings men and guns closer to the real thing on the game's own scale, where one cargo unit is one hundredweight, about 50 kg. It includes [Crew Weight Fix](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478183), so the load is always correct.

## What changes

- **Men.** Each man aboard takes 2 cargo units.
- **Guns.** Every gun weighs a little under half of its real historical weight, enough to feel without crippling the great ships. An 8 pounder takes 9 units, a 24 pounder 23, a 42 pounder 34. Culverins are longer and heavier than cannons of the same calibre. Spare guns in the hold weigh the same as mounted ones, and the ship and shipyard screens show the new weight.
- **Bigger holds where needed.** Every ship type was checked: full broadside of her heaviest guns, a full normal crew and a month of food, with at least a quarter of the hold left free. Only the three largest ships of the line failed and get a somewhat larger hold: Manowar (+12 percent), Santisima (+9 percent) and Soleil Royal (+2 percent).
- **What it means at sea.** Warships packed with guns and men carry little trade cargo and sail a bit heavier. Merchantmen are barely touched. Hiring stops when the hold is full of men and goods.
- **Enemy ships.** Generated ships drop cargo, never men, to stay within their hold.

## Old saves

Safe to add to a running game. Loads are recounted the first time each ship is looked at. A squadron ship that is now overloaded cannot leave for the world map until you sell, store or move some cargo. Nothing is written into the save, so removing the mod brings back the stock weights.

## Fix only, or fix plus realism

- **Crew Weight Fix** keeps the stock numbers (one cargo unit per man, stock gun weights) and only makes them always correct. Pick it if you want the game as designed, minus the bug.
- **Realistic Weights** contains the same fix and adds heavier men and guns. Pick it if you want a hold that feels like a real ship's.
- You can subscribe to both. They share the same code and it is applied once, with the realistic numbers. You never need more than Realistic Weights alone.

## Compatibility

Patches characterUtilite.c, goods.h, hirecrew.c, transfer_main.c, ship.c, shipyard.c, portman.c, AIFantom.c and ShipsUtilites.c with small blocks. Works with Crew Weight Fix, Harbour Accord, Up from the Ranks, [Lower Docking (7 Companion Ships)](https://steamcommunity.com/sharedfiles/filedetails/?id=3809680725) and the other DungenLabs mods. Takes effect on the next game start.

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
- [Shore Party](https://steamcommunity.com/sharedfiles/filedetails/?id=3845049453): take up to three men from your crew ashore.
- [RED MODE](https://steamcommunity.com/sharedfiles/filedetails/?id=3845259757): a hardcore switch that makes everyone mortal, quest characters included.
- [Sky Above](https://steamcommunity.com/sharedfiles/filedetails/?id=3845313699): look up at the sails and the sky from your ship.
- [Grapple and Board](https://steamcommunity.com/sharedfiles/filedetails/?id=3845825424): real crews board in waves, knock-outs, prisoners and captains who board on their own orders.
- [Up from the Ranks](https://steamcommunity.com/sharedfiles/filedetails/?id=3846409699): promote a sailor from your crew to officer or captain.
- Crew Weight Fix: every man aboard always takes his place in the hold.
- Realistic Weights: men and guns weigh what they should, with the fix included.

All of them are part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643).

Made by [DLForge](https://dlforge.dungenlabs.com), a DungenLabs team.
