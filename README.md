# Giroflex VSL

Mod de giroflex e sirenes para GTA SA Mobile, em 32 e 64 bits.

> EN: [English version](README_EN.md)

## Libs necessárias

Antes de instalar o mod, você precisa ter o [AML (AndroidModLoader)](https://github.com/RusJJ/AndroidModLoader) no seu jogo e os mods abaixo.

### MenuSZK (libmenuSZK), versão recomendada 2.2.0
Obrigatório. Faz os menus, widgets e sons.
Github: https://github.com/Danilo1301/menu-szk/releases

### BASS Mod (libBASSMod.so), versão recomendada 1.0.0.0
Necessário para ter som (sirenes, buzina e rádio).
Github: https://github.com/AndroidModLoader/BASSMod/releases

A partir da versão 4.0.0 o mod **não precisa mais do CLEO**.

## Como instalar

1. Certifique-se de ter instalado o apk GTA SA AML 1.4.0 (2.00 ou 2.10) (disponível no Discord do AML), além de uma data da internet ou apenas OBB
2. Baixe o .zip do mod em [Releases](https://github.com/Danilo1301/giroflex-vsl-mobile/releases) (pode vir com o nome `GiroflexVSL-4.0.0.zip`, por exemplo)
3. Dentro do .zip, copie a pasta `com.rockstargames.gtasa` para onde fica sua data (em `Android/data/`, por exemplo)
4. Instale os arquivos opcionais da pasta `(optional)` dentro do zip

### Atualizando de uma versão antiga

1. Apague o `GiroflexVSL.csa` e o `GiroflexVSL.fxt` (ficam na pasta do jogo, em `cleo/` ou em `/storage/emulated/0/cleo/sa/`)
2. Suas configs da pasta `configs/giroflexVSL` são copiadas sozinhas para `mods/data/giroflexVSL` na primeira vez que o jogo abre. A cópia não sobrescreve arquivos que já existem lá, então um veículo ou padrão que também vem no .zip fica com a versão do .zip. Se você tinha alterado algum, copie o seu por cima.

## Como usar

Entre em um veículo.

- **Menu do mod**: abra pelo celular (arraste de baixo para cima) e toque em "Adaptar giroflex"
- **Ligar/desligar as luzes**: segure os "botões imaginários" 5 e 6 ([exemplo](https://raw.githubusercontent.com/Danilo1301/static-archives/refs/heads/main/GTA/screen_imaginary_buttons.png)) por 0,5s
- **Painel de áudio**: segure os botões 5 e 9 ([exemplo](https://raw.githubusercontent.com/Danilo1301/static-archives/refs/heads/main/GTA/screen_imaginary_buttons.png)) por 0,5s, ou abra pelo celular, com o nome "Giroflex panel"

## Extras (pasta `(optional)` do .zip)

| Arquivo | O que é |
| --- | --- |
| `example vehicle.zip` | 2 veículos já adaptados. As configs estão em `com.rockstargames.gtasa/mods/data`. Não copie as libs `.so` dele, que são antigas |
| `mute original siren.zip` | `GENRL.osw` com a sirene original muda. Faça backup do seu antes |
| `mute original siren (raw audio).zip` | Só os áudios mudos, para você colocar no seu `GENRL.osw` |
| `TEXTURAS NOVAS GIROFLEX (TXD).zip` | Texturas que deixam as luzes (coronas) mais bonitas. Instale no `texdb/txd` usando o TXD Tool |

## Arquivos do mod

Tudo fica em `mods/data/giroflexVSL`:

- `vehicles/`: config de cada veículo (`<id do modelo>.json`)
- `patterns/`: padrões de piscar
- `audios/`: sirenes, buzinas e rádio (`audios/radio/radio1.wav` ou `radio1_NOME.wav`)

## Idiomas

Os textos ficam em `mods/data/localization/giroflexVSL/` (`english.ini`, `portuguese-br.ini`, `spanish.ini`, `indonesian.ini`). O idioma é o escolhido no MenuSZK.

## Problemas

**Sem som**: confira se a `libBASSMod.so` está na pasta `mods`.

**Mensagem pedindo para apagar o script antigo**: apague o `GiroflexVSL.csa` no caminho que a mensagem mostra.

**Luzes tortas ou giradas para o lado**: acontece com o `libJPatch.so` com `PS2CoronaRotation` ativado. Coloque `PS2CoronaRotation=0` no .ini dele.

## Tutoriais de adaptação

Gravados em versões anteriores do mod, então algumas pastas e menus podem estar diferentes.

- Adaptando uma viatura (textura das luzes): https://youtu.be/UXQQKfLok-o
- Trocando o giroflex (modelo 3d e luzes): https://www.youtube.com/watch?v=j9s96eCaT-A
- Adaptando as leds de um giroflex: https://www.youtube.com/watch?v=dmh9EBN-c0o
- Como criar um padrão de piscar: https://youtu.be/KZkaiiXhtLU

## Links

- [Changelog](docs/CHANGELOG.md)
- [Discord](https://discord.gg/n3PGWaGueu)

## Créditos

- Feito com [AML](https://github.com/RusJJ/AndroidModLoader)
- Base do projeto: [CLEOMod](https://github.com/AndroidModLoader/GTA_CLEOMod)
- Adaptação para 64 bits feita por CORINGAHACKERTVOFICIAL
- Atualizações extras feitas por SAPMMODS e CapTwilight007
