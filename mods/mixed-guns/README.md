# Mixed Guns (WIP)

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3846479380)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

**Work in progress.** This mod is new and has had little testing so far. Expect rough edges, and please report anything odd in the comments, with your compile.log and error.log if the game misbehaves.

Real ships rarely carried a single calibre. A frigate with 8-pounders along her sides often mounted long 6-pounders or 12-pounders as chase guns at the bow and stern. Now your ships can too. The broadsides keep their main battery and the bow and stern guns get a calibre of their own.

## How to use it

- **Open Manage cannons.** In the ship screen, click the cannons line to open Manage cannons. Have the cannons you want for the chase guns in the hold.
- **Pick a calibre.** Select it in the Cannons in hold list, then press > on bow or stern. The old bow and stern guns go back to the hold and the new ones are mounted. Press > again to add more of the same.
- **Change your mind.** Select another cannon in the list and press > on bow or stern again. To go back to one calibre, select the cannons of your main battery and press > on bow or stern.
- **Clear text.** The window shows which guns are mounted at bow and stern, with a short reminder of how to change them.
- **Ok and Cancel.** Ok keeps the change. Cancel puts everything back as it was when you opened the window, chase guns included. Set all fills the bow and stern with the chase calibre from the hold. Remove all sends every gun to the hold.
- **Companions too.** It works for every ship of your squadron, and the transfer screen's set and remove cannons button keeps the chase calibre.

## What changes

- **Each ball is its own gun's.** A shot from a chase gun flies, looks and sounds like that calibre and does that calibre's damage, against ships and forts.
- **Ballistics.** Muzzle speed and range follow the chase gun. The elevation is worked out again so the ball still lands where you aimed. A target beyond the chase gun's reach gets the highest elevation and the ball falls short.
- **Reload per bort.** A chase gun reloads at its own pace and the broadsides at theirs.
- **Weight and value.** Chase guns weigh what their calibre weighs in your cargo, and the value of the ship's guns counts each calibre at its own price.
- **Old saves stay the same.** A ship with no chase calibre set plays exactly like the base game. Nothing changes until you pick one.

## Limits

- Bow and stern share one chase calibre. Left and right broadsides always carry the main battery.
- The AI aims and keeps its distance with the main battery, so its chase guns may fall a little short or long.
- Gun wear and the info screens use the main calibre.

## Compatibility

Patches AIBalls.c, AICannon.c, AIShip.c, AIFort.c, ShipsUtilites.c, characterUtilite.c, Crew.c, ship.c and transfer_main.c with small blocks. Works with Broadside Crews, Harbour Accord, [Lower Docking (7 Companion Ships)](https://steamcommunity.com/sharedfiles/filedetails/?id=3809680725) and [Crew Weight Fix](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478183) ([Realistic Weights](https://steamcommunity.com/sharedfiles/filedetails/?id=3846478885)), and with the other DungenLabs mods. Takes effect on the next game start.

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
- Mixed Guns: chase guns with their own calibre at bow and stern.

All of them are part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643).

Made by [DLForge](https://dlforge.dungenlabs.com), a DungenLabs team.
