# VitaLab · LEGO Star Wars TCS no PS Vita

[Baixar o kit da 00.82](https://github.com/DouglasDans/lswtcs-vita/releases/download/vitalab-00.82/VitaLab-00.82-kit.zip) · [Código-fonte](https://github.com/DouglasDans/lswtcs-vita/tree/vitalab) · [Créditos e licenças](NOTICE.md)

O Vita executa a biblioteca ARMv7 da sua cópia do jogo para Android. O carregador adapta os controles, gráficos, áudio e acesso aos arquivos. As mudanças de interface, fases e colisões entram em memória durante a execução. Os arquivos originais ficam intactos.

PS3 e Xbox 360 serviram de referência. **Você não precisa dessas versões, de um emulador nem de uma ISO para jogar.** A versão compatível do Android é a **2.0.2.02, build 20202**.

## O que baixar e o que fornecer

1. Extraia o kit do link acima. Você precisa do Python 3.11 ou superior. A montagem não exige Docker, SDK nem pacotes do pip.
2. Use um VPK base do port [gm666q v0.1](https://github.com/gm666q/lswtcs-vita/releases/tag/v0.1) ou [AJ170 0.04](https://github.com/AJ170/lswtcs-vita/releases/tag/0.04). O script aproveita os shaders e a arte da LiveArea. Você também pode indicar uma pasta do port já extraído com esses mesmos recursos.
3. Forneça estes cinco arquivos da sua cópia legítima do Android.

| Arquivo | Onde encontrar |
| --- | --- |
| `libTTapp.so` | `lib/armeabi-v7a/` no APK ou no pacote separado de arquitetura ARMv7 |
| `Audio.dat`, `Levels.dat`, `Others.dat`, `Textures.dat` | Dados instalados ou pacotes de recursos da mesma versão |

Use **Others.dat** no plural. Os cinco arquivos podem ficar em uma pasta ou em um ZIP, diretamente na raiz ou dentro de `lswtcs/`. Não inclua saves. O verificador lê somente os cinco nomes esperados e confere tamanho e SHA-256. Consulte também as [instruções do port original](https://github.com/gm666q/lswtcs-vita#setup-instructions-for-players).

## Montagem

**Não instale diretamente o arquivo com final `-loader.vpk`.** Ele é a entrada do script. No terminal, dentro da pasta extraída do kit, rode o comando abaixo, ajustando os caminhos. No Windows, troque `python3` por `py -3`.

```sh
python3 tools/prepare.py --base "/caminho/lswtcs.vpk" --android "/caminho/lswtcs.zip"
```

O script funciona localmente e não envia arquivos pela rede. Reserve cerca de 1,4 GB para a saída. Se a pasta de destino já existir, escolha uma nova com `--out`. Em caso de erro, confira a versão do Android e o VPK base antes de tentar de novo.

## Instalação pelo VitaShell

- Tenha um PS Vita com homebrew e VitaShell, [kubridge](https://github.com/bythos14/kubridge/releases) 0.3.1 ou superior e `ur0:data/libshacccg.suprx`. Siga o guia original para o [FdFix](https://github.com/TheOfficialFloW/FdFix/releases). Se já usa rePatch, não instale FdFix junto. Reinicie se modificar plugins de kernel.
- Feche o jogo e guarde uma cópia do VPK anterior e da pasta `ux0:data/lswtcs/SavedGames/`.
- Copie apenas os cinco arquivos de `dist/private-kit/ux0/data/lswtcs/` para `ux0:data/lswtcs/`. Preserve seus saves e preferências.
- Envie **`dist/private-kit/Lego-Star-Wars-TCS-00.82.vpk`** ao Vita e instale pelo VitaShell. O identificador é `LSWCS0000`. Atualize por cima da instalação anterior. A troca avulsa de eboot.bin pode deixar a versão antiga na bolha.
- Abra o jogo e aperte START. Para escolher o idioma, segure SELECT ao abrir, solte quando a lista aparecer e confirme com X. Há inglês, francês, alemão, italiano, espanhol e dinamarquês.

**Controles** — Analógico esquerdo ou direcional para mover, X para pular ou confirmar, círculo para a ação especial ou voltar, quadrado para atacar, triângulo para trocar de personagem, L e R para alternar no Free Play e START para pausar.

A 00.82 é uma versão de teste. As mudanças de áudio e colisão foram verificadas localmente. O desempenho e a campanha completa ainda precisam de testes no aparelho. Para relatar um problema, descreva a fase, o modo, o comando e o resultado. Não compartilhe o kit privado, saves ou dados do jogo.

Para compilar o carregador do zero, consulte [o guia de desenvolvimento](README.md#developers).
