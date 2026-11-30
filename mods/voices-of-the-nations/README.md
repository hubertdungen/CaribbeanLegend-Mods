# Voices of the Nations (WIP)

![preview](preview.jpg)

**[Subscribe on the Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=3847646725)** · [Collection](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643) · [All mods](../../README.md)

> `mod/` has the scripts and the alias table. The audio (about 420 MB) comes with the Workshop item. Lines, credits and build scripts are in `source/`.

**Work in progress.** This mod is new and has had little testing so far. Expect rough edges, and please report anything odd in the comments, with your compile.log and error.log if the game misbehaves.

In the base game you hear the same greetings whatever flag flies over the town. With this mod the people of French, Spanish and Dutch colonies greet you in their own language. With [New Nation: Portugal](https://steamcommunity.com/sharedfiles/filedetails/?id=3841033559) (Lyrae Zaniah), Portuguese colonies greet you in European Portuguese too.

## Who speaks

Tavern keepers, waitresses, shipwrights, moneylenders, priests, harbour masters, officials, merchants, governors, soldiers, naval officers, smugglers, beggars, madams and their girls, and the townsfolk in the streets. Each role has several voices and several lines, so the same person rarely says the same thing twice.

## How it works

- The greeting follows the nation of the person you talk to, not the language you play in.
- English and pirate towns keep the original voices.
- Portuguese voices play only when the game has a sixth nation (New Nation: Portugal, linked above). Without it nothing changes.
- Only greetings are voiced. The dialogue text stays in your game language.

## Compatibility

Patches one function in dialog.c (DialogPlayGreeting) and adds its own sound aliases and about 1900 short voice files (around 420 MB). Works with the other DungenLabs mods. Takes effect on the next game start.

## Credits

All voices are synthetic, made with open text-to-speech models. No audio from other games.

- **Piper TTS** (Open Home Foundation / Rhasspy). French siwis: SIWIS French Speech Synthesis Database, CC BY 4.0. Spanish sharvard: Sharvard corpus, University of Edinburgh DataShare, CC BY 3.0. Spanish davefx, Dutch ronnie, pim and nathalie: OHF voice datasets, CC0. siwis, sharvard and nathalie are fine-tuned from the Hi-Fi TTS base model (NVIDIA), CC BY 4.0. Portuguese voice3 and voice4: OpenVoiceOS / Phoonnx, CC BY-NC 4.0, non-commercial use only, and this mod is free.
- **Sopro v2 turbo** (Samuel Vitorino), Apache-2.0, voice cloning for Portuguese.
- **Chatterbox Multilingual** (Resemble AI), MIT, voice cloning for Spanish, French and Dutch. Every take checked with OpenAI Whisper (MIT).

Voice cloning references come from LibriVox public domain recordings. Thank you to the volunteer readers:

- Portuguese: Daniel Barbosa and Ariane Ribeiro (Coleção de Poemas em Português), Filipe Fonseca, plus synthetic references from the Piper Tugão voice (CC0) and voice4.
- Spanish: the readers of Las Fábulas de Esopo, vol. 1 (Christina Zhu, Fiamma, Paulino, Denny Sayers, Linda Leu, Karen Savage, Laura M.D., Alhen, El Ochito Venezolano, Mick, Tamara Breque).
- Dutch: the readers of Sprookjes Verzameld door de Gebroeders Grimm, deel twee (Narana, Anna Vos, Marcel Coenders, Ezwa, Paezra, RubyDee, Dick Vestdijk, Antoinette Huting, Bjorn V, Bart de Leeuw, Angel Eara LoveLight and hananja).
- French: Faris (Fables de La Fontaine, livre 1), Gilles G. Le Blanc (Arsène Lupin contre Herlock Sholmès), Jc Guan and Tuo (Le Comte de Monte-Cristo).

## Made to work together

All DungenLabs mods were built and tested together, as part of the collection [Salt & Wind - Free Captain's Caribbean](https://steamcommunity.com/sharedfiles/filedetails/?id=3843534643). That is the setup we support. Each of our mods also works on its own or next to any of the others. Other mod setups may work, but we cannot promise it.

Made by [DLForge](https://dlforge.dungenlabs.com), a DungenLabs team.
