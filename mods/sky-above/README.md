# Sky Above

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3845313699)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

At sea the camera would not tilt up. From the ship camera you could look down on your deck but never up at your own sails, and the clouds stayed out of sight. Sky Above lifts that limit so you can look up at the sky, the canvas and the rigging.

## What changes

- **Ship camera.** Move the mouse to tilt the view up and it keeps going, from the waterline up past the yards to the mastheads and the clouds. The old limit was about 4 degrees above the horizon.
- **Deck camera.** The first person view on deck can tilt almost straight up and almost straight down, so you can follow a mast all the way to the top.
- **No camera under water.** Looking up does not drop the camera. The game still holds it above the waves and outside the hull, as it always did. Looking down works as before.
- **Aim camera.** The cannon aiming view tilts about twice as high as before, so you can raise your sights over the swell.

## Limitation: on foot

Sky Above works only at sea, in the ship camera and the deck camera. The camera you use on foot, in towns, in the jungle and in boarding fights, cannot look up at the sky. Its vertical limit is built into the game engine itself, not into the scripts, so no Workshop mod can change it. That camera also orbits behind your character, so looking up drives it into the deck or the ground.

## Where it works

Sky Above works at sea, in the ship view, the deck view and the aim view. It does not change the camera on foot. In towns, in the jungle, walking your deck in port or fighting a boarding, the game uses its land camera, and that limit is set inside the game engine where a script mod cannot reach it.

## Why the limit was there

It was a setting, not an engine limit. The ship camera stops sinking at the height of the hull and tilts its aim instead, and the game simply set that tilt to almost nothing. Sky Above only raises the numbers.

## Compatibility

One small #find / #replacewith patch on AICameras.c. Safe to add or remove mid-campaign. Takes effect the next time you start the game and sail out. If you load a save made at sea, the new limits apply from the next time you leave port or the world map.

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
