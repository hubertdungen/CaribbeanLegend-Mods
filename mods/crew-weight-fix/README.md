# Crew Weight Fix

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478183)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

**Work in progress.** This mod is new and has had little testing so far. Expect rough edges, and please report anything odd in the comments, with your compile.log and error.log if the game misbehaves.

The game already counts every man aboard as one cargo unit, but the number goes stale. Hire, take men from a prize or lose half the crew in a fight and the hold still shows the old figure until something else recalculates it. You could pass men back and forth on the transfer screen and end up with more crew than the hold allows, or see a captured ship look fuller than it is. This fix keeps the count right at every moment.

## What it does

- **Always current.** The cargo load counts the men aboard right now, not the crew of the last recalculation.
- **Hiring.** The tavern lets you hire only as many men as the free hold can take. Firing men frees their space at once.
- **Transfers and captures.** Moving crew between ships on the transfer and capture screens stops when the receiving hold is full. Prisoners who agree to join you need room too.
- **Ship speed.** The load that slows a ship includes the crew she has now.
- **Enemy ships.** A generated ship never carries more cargo than fits beside her men. If something would overload her, cargo is dropped and the crew stays.

## Old saves

Safe to add to a running game. Each ship recounts its hold the first time it is looked at. A squadron ship that turns out to be overloaded cannot leave for the world map until you unload some cargo, as in the stock game.

## Fix only, or fix plus realism

- **Crew Weight Fix** keeps the stock numbers (one cargo unit per man, stock gun weights) and only makes them always correct. Pick it if you want the game as designed, minus the bug.
- **[Realistic Weights](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478885)** contains the same fix and adds heavier men and guns. Pick it if you want a hold that feels like a real ship's.
- You can subscribe to both. They share the same code and it is applied once, with the realistic numbers. You never need more than Realistic Weights alone.

## Compatibility

Patches characterUtilite.c, hirecrew.c, transfer_main.c, AIFantom.c and ShipsUtilites.c with small blocks. Works with Harbour Accord, Up from the Ranks, [Lower Docking (7 Companion Ships)](https://steamcommunity.com/sharedfiles/filedetails/?id=3809680725) and the other DungenLabs mods. Takes effect on the next game start.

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
