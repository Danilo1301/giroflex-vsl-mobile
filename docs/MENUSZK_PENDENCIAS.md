# O que adicionar no menuSZK_v2

Métodos novos vão no **fim** de cada interface, para não quebrar mods já compilados.

## Prioridade alta

1. **Liberar áudio** (`IAudio::Destroy()`)
   - Hoje o `~Audio()` está vazio e não chama `DestroyStream()`, então o stream nunca é liberado.
   - No GiroflexVSL: `TakeAudio3D` / `ReleaseAudio` (`SirenSystem.cpp`) reaproveitam os áudios. Com o `Destroy()`, os dois saem.
2. **Fallback de idioma** (`Localization::Get`)
   - Procura `"en"`, mas o idioma vem do nome do arquivo (`english.ini`). Chave sem tradução vira `[MISSING:...]`.
   - Correção: `lines.find("english")`.

## Bug de coordenadas

- `ConvertOS_ScreenCordsToMenu` (`menuSZK.h`) está com as funções trocadas: `x` usa `MapHeightFromOS` e `y` usa `MapWidthFromOS`. Deve ser `x = MapWidthFromOS`, `y = MapHeightFromOS`. O GiroflexVSL não usa essa função.

## Melhorias

3. **`IAudio::Pause()` e `IAudio::IsPlaying()`**
   - No GiroflexVSL: flags `hornPlaying` e `playingSiren`, e `Stop()` no lugar de pausa.
4. **Toque no `IWidget`** (`onPressBegin` / `onPressEnd`)
   - No GiroflexVSL: a buzina (segurar) ainda usa o toque lido pelo próprio mod (`SoundPanelButton::Update`).
5. **Texto no `IWidget`** (`SetText`), opcional
   - Já funciona com `GetContainer()->AddChild_I(...)`.
6. **Widget sem imagem**, opcional
   - `bgImage` vazio usa o fundo padrão. Para caixa lisa o mod envia um `box.png` branco.

## Conferir

7. Não encontrei chamada de `soundsys->Init()` no menuSZK_v2. Sem ela, `Set3DFactors` e o áudio float não são configurados, e o alcance das sirenes pode ficar diferente do antigo.
