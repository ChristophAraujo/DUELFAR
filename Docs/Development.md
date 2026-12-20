# The Last Duel — Desenvolvimento

## Requisitos

- Windows 10/11 x64
- Visual Studio 2022 com a carga "Desenvolvimento para desktop com C++" (toolset v143, Windows SDK 10)
- Python 3.10+ (somente para as ferramentas)

Todas as bibliotecas externas estão em `Game/ThirdParty/` e são compiladas a partir do código-fonte pela própria solução. Não é preciso CMake nem instalar nada além do Visual Studio.

| Biblioteca | Versão | Projeto |
|---|---|---|
| raylib | 5.5 | `Game/ThirdParty/raylib.vcxproj` (OpenGL 3.3, GLFW embutido) |
| Jolt Physics | 5.2.0 | `Game/ThirdParty/Jolt.vcxproj` |
| GLM | 1.0.1 | header-only |
| Dear ImGui | 1.91.5 | `Game/ThirdParty/ImGui.vcxproj` |

As cópias foram reduzidas a código-fonte e licenças (sem exemplos, testes ou documentação).

## Compilar e executar

Abrir `Game.sln`, escolher a configuração e pressionar F5. O projeto `Game` já é o projeto de inicialização e a pasta de trabalho do depurador é a pasta do executável.

Linha de comando:

```bat
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" Game.sln /p:Configuration=Development /p:Platform=x64 /m
```

Saída:

```text
Build/Debug/TheLastDuel.exe
Build/Development/TheLastDuel.exe
Build/Release/TheLastDuel.exe
Build/Intermediate/<Config>/<Projeto>/   objetos
Build/Intermediate/<Config>/Lib/         raylib.lib, Jolt.lib, ImGui.lib
Build/Cooked/                            assets processados pelo Asset Cooker
```

## Modos de build

Definidos em `Game/BuildConfiguration.props` e `Game/BuildSettings.props`, importados por todos os projetos (o jogo e as bibliotecas usam o mesmo runtime e os mesmos defines `JPH_*`).

| Modo | Otimização | Símbolos | Ferramentas (ImGui) | Console | Macros |
|---|---|---|---|---|---|
| Debug | não | sim | sim | sim | `TLD_DEBUG`, `TLD_DEV_TOOLS`, asserts do Jolt |
| Development | /O2 | sim | sim | sim | `TLD_DEVELOPMENT`, `TLD_DEV_TOOLS` |
| Release | /O2 + LTCG | não | não | não | `TLD_RELEASE` |

Todo código de ferramenta interna (editor, inspeção, painéis ImGui) deve ficar dentro de `#ifdef TLD_DEV_TOOLS`. `Source/BuildConfig.h` gera erro de compilação se `TLD_DEV_TOOLS` aparecer em Release.

## Atalhos atuais

| Tecla | Ação |
|---|---|
| F3 | Mostra/oculta o overlay de debug (Debug/Development) |
| F11 ou Alt+Enter | Tela cheia |
| Space | Solta uma caixa (cena de validação) |
| ESC | Sai (será o menu de pausa no Milestone 03) |

## Logs e smoke test

O jogo grava `TheLastDuel.log` ao lado do executável. Em Release só avisos e erros são registrados.

```bat
Build\Development\TheLastDuel.exe --smoke-test 5
```

Roda 5 segundos, salva `SmokeTest.png` ao lado do executável e encerra com código 0. Serve para validar rapidamente que uma build abre janela, renderiza e simula física.

## Adicionar arquivos de código

O `Game.vcxproj` lista os arquivos explicitamente. Depois de criar ou remover arquivos em `Game/Source/`, regenerar o projeto e os filtros:

```bat
python Tools\GenerateGameProject.py
```

## Asset Cooker

```bat
Tools\Setup.bat          cria Tools\.venv e instala requirements.txt (uma vez)
Tools\Cook.bat           cooking incremental de Game/Assets -> Build/Cooked
Tools\Cook.bat --force   recozinha tudo
Tools\Cook.bat --clean   apaga Build/Cooked
```

O jogo procura `Data/` ao lado do executável (versão empacotada, definida na build final) e, se não existir, lê `Build/Cooked/` diretamente — assim qualquer configuração roda a partir de `Build/<Config>/` sem cópia. Formatos em [AssetFormats.md](AssetFormats.md).

O cooking incremental usa `Build/Cooked/.cookmanifest.json`: um arquivo só é reprocessado se o conteúdo mudou (tamanho/data e depois SHA-1) ou se a versão do handler mudou. Saídas de arquivos de origem removidos são apagadas.
