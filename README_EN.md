# Giroflex VSL

[Versão em português](README.md)

Police lightbar and siren mod for GTA San Andreas Mobile, 32 and 64 bits.

## Required libs

Before installing the mod, you need [AML (AndroidModLoader)](https://github.com/RusJJ/AndroidModLoader) in your game and the mods below.

### MenuSZK (libmenuSZK), recommended version 2.1.3
Required. Provides the menus, widgets and sounds.
Github: https://github.com/Danilo1301/menu-szk/releases

### BASS Mod (libBASSMod.so), recommended version 1.0.0.0
Needed for sound (sirens, horn and radio).
Github: https://github.com/AndroidModLoader/BASSMod/releases

### SA Utils (libSAUtils.so), recommended version 1.6
Optional. Adds the menu position edit mode to the game options.
Available on the AML Discord

Since version 4.0.0 the mod **no longer needs CLEO**.

## How to install

1. Download the mod .zip from [Releases](https://github.com/Danilo1301/giroflex-vsl-mobile/releases)
2. Inside the .zip, copy the `com.rockstargames.gtasa` folder to where your data is (`Android/data/`, for example)

### Updating from an old version

1. Delete `GiroflexVSL.csa` and `GiroflexVSL.fxt` (in the game folder, in `cleo/` or in `/storage/emulated/0/cleo/sa/`)
2. Your configs in `configs/giroflexVSL` are copied automatically to `mods/data/giroflexVSL` the first time the game starts. The copy does not overwrite files that already exist there, so a vehicle or pattern that also comes in the .zip keeps the .zip version. If you had changed any of them, copy yours over it.

## How to use

Get in a vehicle.

- **Mod menu**: open it from the cellphone (swipe from top to bottom) and tap "Giroflex setup"
- **Lights on/off**: hold the "imaginary buttons" 5 and 6 ([example](https://imgur.com/gA8Lfvt)) for 0.5s
- **Audio panel**: hold buttons 5 and 9 ([example](https://imgur.com/LLddMfg)) for 0.5s

## Extras (`(optional)` folder in the .zip)

| File | What it is |
| --- | --- |
| `ARQUIVO PARA AS LUZES PARAR DE SUMIR AS VEZES.zip` | fastman92 limit adjuster config, to stop the lights from disappearing sometimes. Copy its `com.rockstargames.gtasa` into yours (back up your `.ini` first) |
| `example vehicle.zip` | 2 vehicles already adapted. The configs are in `com.rockstargames.gtasa/mods/data`. Do not copy its `.so` libs, they are old |
| `mute original siren.zip` | `GENRL.osw` with the original siren muted. Back up yours first |
| `mute original siren (raw audio).zip` | Only the silent audio files, to put into your own `GENRL.osw` |
| `TEXTURAS NOVAS GIROFLEX (TXD).zip` | Better looking light (corona) textures. Install them in `texdb/txd` with TXD Tool |

## Mod files

Everything is in `mods/data/giroflexVSL`:

- `vehicles/`: config of each vehicle (`<model id>.json`)
- `patterns/`: flash patterns
- `audios/`: sirens, horns and radio (`audios/radio/radio1.wav` or `radio1_NAME.wav`)

## Languages

Texts are in `mods/data/localization/giroflexVSL/` (`english.ini`, `portuguese-br.ini`, `spanish.ini`, `indonesian.ini`). The language is the one selected in MenuSZK.

## Troubleshooting

**No sound**: check that `libBASSMod.so` is in the `mods` folder.

**Message asking to delete the old script**: delete `GiroflexVSL.csa` at the path shown in the message.

**Menu out of place**: with SAUtils, turn on the edit mode in Options > Mods Settings.

**Tilted lights**: happens with `libJPatch.so` with `PS2CoronaRotation` enabled. Set `PS2CoronaRotation=0` in its .ini.

## Adaptation tutorials

Recorded with earlier versions of the mod, so some folders and menus may look different.

- Adapting a police vehicle (light textures): https://youtu.be/UXQQKfLok-o
- Replacing the lightbar (3D model and lights): https://www.youtube.com/watch?v=j9s96eCaT-A
- Adapting the LEDs of a lightbar: https://www.youtube.com/watch?v=dmh9EBN-c0o
- How to create a flash pattern: https://youtu.be/KZkaiiXhtLU

## Links

- [Changelog](docs/CHANGELOG.md) (in Portuguese)
- [Discord](https://discord.gg/mkCDRf4zJA)

## Credits

- Made with [AML](https://github.com/RusJJ/AndroidModLoader)
- Project base: [CLEOMod](https://github.com/AndroidModLoader/GTA_CLEOMod)
- [Siren icon](https://www.vecteezy.com/vector-art/5728560-alarm-light-siren-solid-icon-vector-illustration-logo-template-suitable-for-many-purposes) and [config icon](https://www.flaticon.com/free-icon/config_8053573)
