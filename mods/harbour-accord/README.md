# Harbour Accord - Compatibility Pack

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3844908924)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

> `patches/` holds only the hunks written by DL Forge. They are here to read and are not a working mod on their own. The full pack also carries mods by other authors, so it stays on the Workshop.

After the November 2026 game update, several popular mods replace whole game scripts. They overwrite each other, skip silently or crash. This pack rebuilds them with the game's own **#find / #replacewith** patch format, keeping only the lines each mod really changes on top of the current game code. The result is one item that lets these mods live together.

Made for the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643). It also works on its own.

## Requirements

- [Direct Sail](https://steamcommunity.com/sharedfiles/filedetails/?id=3781789104) (required)
- [New Nation: Portugal](https://steamcommunity.com/sharedfiles/filedetails/?id=3841033559) (optional, the pack supports it when present)

## Already included (do not subscribe to these as well)

- [Pirate Clans](https://steamcommunity.com/sharedfiles/filedetails/?id=3818078368) by Poke
- [Starting Boost](https://steamcommunity.com/sharedfiles/filedetails/?id=3723329252) by docflamingo
- [Legendary Ship Upgrade Master](https://steamcommunity.com/sharedfiles/filedetails/?id=3806267321) by will-link
- [Shipyard Upgrades - No Gems](https://steamcommunity.com/sharedfiles/filedetails/?id=3811510833) by DeiCM02
- Bermuda double-barrelled musket (a small item tweak)

Having both the original and this pack active loads the same changes twice and can end in “fail to create program”.

## Compatibility fixes for other mods

- [Direct Sail](https://steamcommunity.com/sharedfiles/filedetails/?id=3781789104) (liam_0014): random encounters (engage and defend) could load an empty sea and vanish from the map. The pack restores the encounter data on sea entry and writes DL ENC lines to the log.
- [Rebalanced Tactical Mode](https://steamcommunity.com/sharedfiles/filedetails/?id=3740905475) (Cic17): its cannons.c reload change points to the wrong path, the pack applies it.
- **[New Nation: Portugal](https://steamcommunity.com/sharedfiles/filedetails/?id=3841033559) upgrade** (Lyrae Zaniah): Portuguese ships now fly the Cross of the Order of Christ on their sails, the red cross with the open white centre showing the sailcloth through it, as on the caravels of the age of discovery. The Portuguese items and licences also work next to Pirate Clans.
- Pirate Clans: the nations screen now has room for Portugal, and leaving the deck after a mutiny no longer locks the ship.
- A floating crate you sail over while the hold is full now tells you why it was left behind.
- New Nation: Portugal with Legends of the Shipyards (CSP): the Commission screen at a Portuguese shipyard was empty. It now offers the Spanish and Dutch ship lists.
- Moored ships in a bay or port fly your own colours again. A pirate flag forced on you at sea is lowered when you land, unless you hold the pirate flag perk, a quest forces it or you fly a clan flag.
- Your own shot, and shot from your squadron, no longer wrecks your guns or kills your gun crews.
- Interface, dialogue and quest files shared by the mods above, merged into one set of patches.

## Install

- Subscribe, start the game once and run [Whale Mod Loader](https://steamcommunity.com/sharedfiles/filedetails/?id=3688038090) if you use it.
- Load order does not matter. The game applies every Workshop item and the pack works in either patch order.
- Starting Boost and Pirate Clans are set up at character creation, so start a new Freeplay game to get them.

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
- [Sky Above](https://steamcommunity.com/sharedfiles/filedetails/?id=3845313699): look up at the sails and the sky from your ship.
- [Grapple and Board](https://steamcommunity.com/sharedfiles/filedetails/?id=3845825424): real crews board in waves, knock-outs, prisoners and captains who board on their own orders.
- [Up from the Ranks](https://steamcommunity.com/sharedfiles/filedetails/?id=3846409699): promote a sailor from your crew to officer or captain.

All of them are part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643).

## Credits and permission

All the work above belongs to the original authors. This pack only makes their mods fit the current build. Please rate and thank them on their own pages. If you are one of the authors and would rather your part was left out, comment here and it will be removed.

Compatibility work by [DLForge](https://dlforge.dungenlabs.com), a DungenLabs team.
