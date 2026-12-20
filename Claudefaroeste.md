# THE LAST DUEL — Game Development Instructions

Um jogo de RPG de ação e aventura em **terceira pessoa**, **3D**, de **mundo aberto**, ambientado no Velho Oeste, desenvolvido para **Windows**.

**The Last Duel** é um jogo narrativo de Faroeste que acompanha um pistoleiro solitário em uma jornada de amor, traição e vingança.

O jogador explora cidades, desertos, fazendas, minas e estradas de ferro. Enfrenta bandidos, capangas e pistoleiros contratados, coleta armas e equipamentos, evolui seu personagem, conversa com NPCs e realiza missões que revelam gradualmente a história da região.

A narrativa principal gira em torno de um relacionamento manipulado pelo homem mais poderoso da região. A filha desse homem é enviada para seduzir e conquistar a confiança do protagonista, mas acaba se apaixonando verdadeiramente por ele. Quando o pai descobre o relacionamento, envia a filha para outro país e faz o protagonista acreditar que ela foi assassinada.

Movido pela dor, o protagonista inicia uma jornada de vingança contra o homem responsável por sua tragédia. Entretanto, após o confronto final, descobre que a mulher que acreditava estar morta continua viva e está retornando.

A experiência deve combinar exploração de mundo aberto, combate com armas de fogo, duelos, missões, progressão de personagem e narrativa cinematográfica.

---

# 1. Tecnologia e Estrutura

## 1.1. Ferramentas e Plataformas

- **Plataforma:** Windows (título exclusivo de Windows).
- **Linguagem principal:** C++.
  - **Compilador:** Visual Studio 2022 (MSVC), via solução `.sln`.
- **Bibliotecas externas (ThirdParty):**
  - **Gráficos:** raylib.
  - **Física:** Jolt Physics.
  - **Matemática:** GLM.
  - **Interface de debug:** Dear ImGui.
- **Linguagem das ferramentas (tools):** Python.

O projeto deve preservar a arquitetura de motor e aplicação já estabelecida. Não substituir as bibliotecas existentes sem necessidade.

## 1.2. Build Modes

| Modo | Uso | Símbolos de debug | Ferramentas de desenvolvimento | Performance |
|---|---|---|---|---|
| Debug | Desenvolvimento | Sim | Sim | Mais lenta |
| Development | Desenvolvimento e testes | Sim | Sim | Melhor que Debug |
| Release | Build final | Não | Não | Foco em velocidade |

- **Debug:** desenvolvimento, testes e depuração.
- **Development:** desenvolvimento, validação e ferramentas de edição.
- **Release:** versão final distribuída ao jogador, sem ferramentas internas de desenvolvimento.

As ferramentas de level design, edição de atributos e inspeção devem existir somente nos modos Debug e Development.

## 1.3. Estrutura do Projeto

Manter a seguinte organização:

```text
Game/
  Source/
    GameObjects/
    Systems/
    UI/
    Assets/
    Rendering/
    Physics/
  ThirdParty/
  Assets/
    Characters/
    Weapons/
    Environments/
    Props/
    Animals/
    Animations/
    Textures/
    Audio/
    Levels/
  Game.vcxproj

Tools/
  AssetCooker.py

Build/
  Debug/
  Development/
  Release/
  Intermediate/
    Debug/
    Development/
    Release/

Docs/

Game.sln
.gitignore
```

Organizar os assets por categoria e manter separação entre arquivos de origem e arquivos processados.

## 1.4. Convenções de Código

**Nomenclatura:**

- PascalCase para classes, structs, funções e métodos.
- camelCase para variáveis.
- Namespaces curtos, em letras minúsculas.
- Macros em ALL_UPPER_CASE.
- Arquivos em PascalCase.
- Utilizar include guards (`#ifndef` / `#define`) nos headers.

**Estilo de programação:**

- Código simples e direto.
- Evitar abstrações desnecessárias.
- Reutilizar sistemas existentes.
- Evitar duplicação de código.
- Preferir STL e bibliotecas padrão quando adequadas.
- Não criar getters e setters sem necessidade.
- Comentar apenas o que não for evidente.
- Não utilizar smart pointers.
- Verificar implementações existentes antes de criar novas funcionalidades.

---

# 2. Estrutura do Código

Todo o código deve permanecer em `Game/Source/`.

## 2.1. Núcleo da Aplicação

- **Main.cpp:** ponto de entrada do programa.
- **App.h/cpp:** classe principal, responsável pela janela, inputs, cenas e gameloop.
- **Scene.h/cpp:** classe base das cenas, responsável pela câmera, GameObjects, interface e física.
- **MainMenuScene.h/cpp:** menu principal.
- **GameSettings.h:** configurações gráficas, áudio, resolução e controles.

## 2.2. GameObjects

**GameObject.h/cpp:** classe base dos objetos presentes no mundo 3D.

Deve disponibilizar:

- Initialize
- Update
- Draw
- GetWorldBounds

Especializações em `Game/Source/GameObjects/`:

- **PlayerObject:** personagem principal, o pistoleiro.
- **EnemyObject:** inimigos humanos configuráveis por categoria.
- **NPCObject:** moradores, comerciantes, xerife e personagens narrativos.
- **PropObject:** objetos de cenário.
- **NatureObject:** árvores, vegetação e elementos naturais.
- **TerrainObject:** terreno e relevo.
- **ItemObject:** armas, munições, dinheiro e itens coletáveis.
- **HorseObject:** cavalos e montarias, caso incluídos no escopo de gameplay.

Não criar uma classe diferente para cada tipo de inimigo. Utilizar configurações por dados.

## 2.3. Interface e Menus

- **UserInterface.h/cpp:** fonte central de estilo da interface.
- **SettingsMenu.h/cpp:** configurações reutilizáveis.
- **MenuAction.h:** enumeração das ações dos menus.
- **ImGuiRaylib.h/cpp:** integração do Dear ImGui com raylib.

A interface deve possuir identidade visual western.

Utilizar:

- Painéis escuros.
- Bordas discretas.
- Detalhes em couro e madeira.
- Tons de marrom, bege e dourado.
- Tipografia inspirada em cartazes do Velho Oeste.
- Ícones e indicadores minimalistas.

Evitar aparência de interface medieval ou futurista.

## 2.4. Sistemas de Jogo

- **Item.h:** enumeração de itens e estrutura de inventário.
- **InventorySystem.h/cpp:** inventário, equipamentos e coleta.
- **CombatSystem.h/cpp:** combate, disparos e dano.
- **WeaponSystem.h/cpp:** gerenciamento de armas e munições.
- **DuelSystem.h/cpp:** sistema de duelos individuais.
- **QuestSystem.h/cpp:** missões principais e secundárias.
- **DialogueSystem.h/cpp:** diálogos e interações.
- **Minimap.h/cpp:** minimapa e marcadores.
- **LevelEditor.h/cpp:** editor de cenário.
- **AudioSystem.h/cpp:** efeitos sonoros e música.
- **CharacterProgression.h/cpp:** experiência e evolução.
- **HorseSystem.h/cpp:** montaria e controle de cavalos, se implementados.

## 2.5. Renderização e Física

- **RenderCulling.h/cpp:** frustum culling e otimizações.
- **PhysicsLayers.h/cpp:** camadas de colisão do Jolt.
- Utilizar AABB para bounds e testes espaciais.
- Implementar colisões para personagens, construções, árvores, objetos e elementos relevantes.
- Evitar física desnecessária em pequenos elementos decorativos.

## 2.6. Assets em Runtime

- **CharacterAsset.h/cpp:** personagens e animações.
- **StaticModelAsset.h/cpp:** modelos estáticos.
- **TextureAsset.h/cpp:** texturas processadas.
- **WeaponAsset.h/cpp:** armas e equipamentos.
- **EnvironmentAsset.h/cpp:** elementos de cenário.

## 2.7. Utilitários

- **SystemInfo.h/cpp:** detecção de informações do hardware.
- **SaveSystem.h/cpp:** salvamento e carregamento de progresso.
- **WorldManager.h/cpp:** gerenciamento das regiões do mundo.
- **SpawnSystem.h/cpp:** gerenciamento de spawns de NPCs e inimigos.

---

# 3. Tools (Ferramentas)

As ferramentas auxiliares devem ser desenvolvidas em Python.

A principal ferramenta será o Asset Cooker.

## 3.1. Asset Cooker

O Asset Cooker deve percorrer `Game/Assets/` e converter os arquivos de origem em formatos binários otimizados para utilização pelo jogo.

Responsabilidades:

- Importar modelos FBX.
- Processar personagens e seus esqueletos.
- Processar animações.
- Processar armas e equipamentos.
- Processar props e elementos de cenário.
- Converter texturas.
- Preparar arquivos de áudio.
- Copiar fontes e imagens de interface.
- Realizar cooking incremental.

Utilizar:

- assimpcy.
- Pillow.
- numpy.

Criar ambiente virtual Python (`.venv`) e `requirements.txt`.

**Importante:** os arquivos FBX não devem ser carregados diretamente pelo jogo em runtime. Devem passar pelo Asset Cooker.

## 3.2. Formato de Textura

Manter o formato de textura otimizado já definido no projeto.

Utilizar QOI para compressão, preservando o padrão binário existente.

A resolução deve ser definida de acordo com a importância e a distância de visualização dos assets.

## 3.3. Ferramentas In-Engine

Os modos Debug e Development devem disponibilizar ferramentas de edição utilizando Dear ImGui.

O Level Editor deverá permitir:

- Edição de terreno.
- Posicionamento de construções.
- Posicionamento de props.
- Posicionamento de NPCs.
- Posicionamento de inimigos.
- Posicionamento de itens.
- Configuração de iluminação.
- Configuração de clima e ambiente.
- Ajuste de spawns.
- Visualização de informações dos objetos.

As alterações devem ser persistentes entre execuções e compilações.

---

# 4. Assets 3D do Jogo

**MUITO IMPORTANTE:** todos os assets devem respeitar a identidade visual do Velho Oeste.

Não utilizar armas futuristas, criaturas fantásticas, armaduras medievais ou elementos de ficção científica.

O universo deve apresentar coerência histórica e visual.

## 4.1. Personagens

### Protagonista — Pistoleiro

Personagem principal do jogo.

Características visuais:

- Chapéu de cowboy.
- Casaco ou poncho.
- Camisa de época.
- Calças resistentes.
- Botas de couro.
- Cinto de armas.
- Coldre para revólver.
- Aparência de viajante experiente.

Animações necessárias:

- Idle.
- Walk.
- Run.
- Jump.
- Fall.
- Land.
- Aim.
- Shoot.
- Reload.
- Weapon Draw.
- Weapon Holster.
- Hit Reaction.
- Death.
- Interact.
- Horse Mount.
- Horse Dismount, caso a montaria seja implementada.

### Jovem — Personagem Narrativa

Filha do antagonista.

Características:

- Aparência refinada.
- Vestidos de época.
- Cabelos bem definidos.
- Expressões faciais detalhadas.
- Figurino que represente sua posição social.

Animações:

- Idle.
- Walk.
- Run.
- Talk.
- Sit.
- Emotional Expressions.
- Interact.

### Pai — Antagonista Principal

Homem poderoso que controla a região.

Características:

- Roupa formal de fazendeiro rico.
- Colete.
- Casaco.
- Chapéu de qualidade superior.
- Botas.
- Acessórios discretos.
- Aparência autoritária.

### Capangas

Criar diferentes variações visuais:

- Pistoleiro contratado.
- Guarda da fazenda.
- Bandido de estrada.
- Capanga de alto escalão.
- Atirador de longa distância.
- Chefe de grupo.

Cada categoria deve apresentar diferenças visuais e de comportamento.

### NPCs

Criar modelos para:

- Xerife.
- Dono do saloon.
- Comerciante.
- Médico.
- Fazendeiro.
- Trabalhadores.
- Moradores.
- Viajantes.
- Informantes.

## 4.2. Armas e Equipamentos

Armas compatíveis com o período western:

- Revólver.
- Rifle de repetição.
- Rifle de precisão de época.
- Espingarda.
- Facas utilitárias.
- Laço.

Equipamentos:

- Coldres.
- Cintos.
- Bolsas.
- Munição.
- Chapéus.
- Roupas.
- Botas.
- Selas.
- Equipamentos de montaria.

Cada arma deve possuir atributos configuráveis:

- Dano.
- Precisão.
- Alcance.
- Cadência.
- Capacidade de munição.
- Tempo de recarga.
- Dispersão.
- Recuo.

## 4.3. Cenários e Ambientes

### Cidade Velha

Principal cidade da campanha.

Assets:

- Casas de madeira.
- Hotel.
- Saloon.
- Delegacia.
- Igreja.
- Lojas.
- Estábulos.
- Caixas e barris.
- Postes.
- Placas comerciais.
- Calçadas de madeira.

### Saloon

- Balcão.
- Mesas.
- Cadeiras.
- Garrafas.
- Copos.
- Piano.
- Portas duplas.
- Iluminação interna.
- Elementos decorativos.

### Fazenda do Antagonista

- Casa principal.
- Celeiros.
- Cercas.
- Estábulos.
- Moinho.
- Plantações.
- Galpões.
- Depósitos.
- Carroças.
- Áreas de vigilância.

### Deserto

- Cânions.
- Rochas.
- Vegetação seca.
- Montanhas.
- Trilhas.
- Acampamentos.
- Cavernas.
- Ruínas.

### Estação de Trem

- Plataforma.
- Trilhos.
- Locomotiva a vapor.
- Vagões.
- Armazém.
- Caixas de carga.
- Bilheteria.
- Sinalização ferroviária.

### Mina Abandonada

- Entrada da mina.
- Túneis.
- Trilhos de mineração.
- Carrinhos.
- Ferramentas.
- Suportes de madeira.
- Depósitos.

### Assentamentos e Fazendas Menores

- Casas rurais.
- Poços.
- Cercas.
- Plantações.
- Pequenos estábulos.
- Carroças.
- Áreas de trabalho.

## 4.4. Animais

Animais ambientais:

- Cavalos.
- Bois.
- Vacas.
- Galinhas.
- Cães.
- Coelhos.
- Aves.

Os cavalos podem ser utilizados como montarias e devem possuir animações específicas.

---

# 5. Milestones

Os milestones devem ser executados progressivamente.

Não avançar para sistemas complexos sem validar a etapa anterior.

## Milestone 01 — Estrutura do Projeto

Criar uma base funcional do projeto.

- Configurar Visual Studio 2022.
- Configurar raylib.
- Configurar Jolt.
- Configurar GLM.
- Configurar Dear ImGui.
- Configurar estrutura de diretórios.
- Criar o ponto de entrada.
- Configurar o Asset Cooker.
- Configurar os modos Debug, Development e Release.

**Objetivo:** projeto compilando e executando corretamente.

## Milestone 02 — Jogo Base

Criar a primeira versão jogável.

- Personagem provisório.
- Movimentação W/A/S/D.
- Câmera em terceira pessoa.
- Mouse look.
- Controle de sensibilidade.
- Pulo.
- Gravidade.
- Colisão com terreno.
- Sistema de sombras.
- Câmera com colisão.

Criar um mapa de teste simples.

**Objetivo:** personagem movimentando-se corretamente em um ambiente 3D.

## Milestone 03 — Menu Inicial e de Pausa

Criar o menu principal com identidade visual western.

**Menu principal:**

- The Last Duel.
- Jogar.
- Configurações.
- Sair.

**Menu de pausa — ESC:**

1. Continuar.
2. Configurações.
3. Voltar ao menu principal.
4. Sair do jogo.

**Configurações:**

- Fullscreen.
- Resolução.
- Qualidade das sombras.
- Sensibilidade do mouse.
- Volume geral.
- Volume da música.
- Volume dos efeitos sonoros.

A interface deve utilizar tons escuros, detalhes em madeira e tipografia western.

## Milestone 04 — Personagem Principal e Animações

Implementar o modelo 3D do protagonista.

- Importar modelo FBX.
- Processar Skeleton.
- Processar animações.
- Configurar Idle.
- Configurar Walk.
- Configurar Run.
- Configurar Jump.
- Configurar Fall.
- Configurar Land.
- Implementar transições.
- Configurar câmera.
- Implementar orientação do personagem.

O personagem deve ser controlável em terceira pessoa.

## Milestone 05 — Vida, XP, Combate, Armas e Inventário

Implementar os sistemas centrais de gameplay.

### Vida e atributos

- Barra de vida.
- Dano recebido.
- Recuperação de vida.
- Morte.
- Respawn, quando aplicável.

### Experiência

- Barra de XP.
- Ganho de experiência.
- Evolução de nível.
- Atributos configuráveis.

### Combate

- Mira.
- Disparo.
- Recarga.
- Troca de armas.
- Recuo.
- Precisão.
- Dano por distância.
- Animações de combate.

### Inventário

Abrir e fechar com TAB.

Permitir:

- Coletar armas.
- Coletar munições.
- Coletar dinheiro.
- Equipar armas.
- Desequipar armas.
- Utilizar consumíveis.
- Organizar itens.
- Dropar itens.

### Armas

O protagonista começa com um revólver básico.

Outras armas podem ser encontradas ou adquiridas durante a campanha.

Cada arma deve possuir configuração independente.

## Milestone 06 — Inimigos e IA

Implementar inimigos humanos como GameObjects configuráveis.

Não criar uma classe diferente para cada inimigo.

### Categorias

- Bandido comum.
- Pistoleiro.
- Atirador.
- Capanga.
- Guarda da fazenda.
- Chefe de grupo.

### Comportamento

**Patrulha:**

- Inimigo permanece em uma posição.
- Caminha dentro de um raio configurável.
- Retorna à posição de origem.
- Repete o comportamento.

**Detecção:**

- Identifica o jogador por distância e campo de visão.
- Reage à presença do jogador.
- Pode investigar sons e disparos, quando implementado.

**Combate:**

- Procura cobertura.
- Mira no jogador.
- Dispara.
- Recarrega.
- Muda de posição.
- Reage ao dano.
- Pode recuar quando estiver com pouca vida.

**Morte:**

- Executar animação.
- Desativar comportamento.
- Permitir drops.
- Conceder experiência e recompensas quando aplicável.

### Dificuldade

Cada inimigo possui:

- Vida.
- Dano.
- Precisão.
- Distância de detecção.
- Velocidade.
- Cadência de disparo.
- Agressividade.
- Nível.

### Interface dos inimigos

Exibir:

- Nome.
- Nível.
- Barra de vida.

A interface deve aparecer somente quando o jogador estiver próximo ou quando o inimigo receber dano.

## Milestone 07 — Cenários e Mundo Aberto

Construir o mundo de The Last Duel.

O mundo deve ser composto por regiões interligadas.

### Região 1 — Cidade Velha

Área inicial da campanha.

Deve conter:

- Rua principal.
- Saloon.
- Hotel.
- Delegacia.
- Igreja.
- Estábulos.
- Lojas.
- Moradias.

### Região 2 — Fazenda do Antagonista

Área de maior importância narrativa.

Deve conter:

- Mansão.
- Celeiros.
- Cercas.
- Estábulos.
- Guardas.
- Depósitos.
- Áreas restritas.

### Região 3 — Deserto

- Cânions.
- Trilhas.
- Acampamentos.
- Esconderijos.
- Vegetação.
- Áreas de emboscada.

### Região 4 — Estação de Trem

- Trilhos.
- Locomotiva.
- Vagões.
- Armazéns.
- Plataformas.

### Região 5 — Mina Abandonada

- Túneis.
- Trilhos.
- Equipamentos.
- Áreas subterrâneas.
- Esconderijos.

### Região 6 — Assentamento Rural

- Casas.
- Fazendas.
- Poços.
- NPCs.
- Pequenos estabelecimentos.

**Requisitos técnicos:**

- Colisões apropriadas.
- Vegetação otimizada.
- Instancing de props.
- Terreno com relevo.
- Iluminação dinâmica.
- Ciclo de dia e noite, se previsto.
- Otimização de renderização.

O mundo deve transmitir a sensação de um território amplo, mas com áreas narrativas bem definidas.

## Milestone 08 — Level Editor

Disponível nos modos Debug e Development.

Atalho: F1.

O editor deve permitir modificar o mundo durante a execução.

### Ferramentas

1. Terrain.
2. Props.
3. Buildings.
4. Enemies.
5. NPCs.
6. Items.
7. Animals.
8. Environment.

### Terraformagem

- Brush de elevação.
- Brush de redução.
- Controle de tamanho.
- Intensidade.
- Geração procedural.
- Erosão.

### Props

- Lista de objetos.
- Thumbnails.
- Preview de posicionamento.
- Rotação.
- Escala.
- Remoção.

### Inimigos

- Selecionar tipo.
- Definir nível.
- Definir atributos.
- Posicionar spawn.
- Remover instâncias.

### NPCs

- Selecionar personagem.
- Definir nome.
- Definir localização.
- Configurar função.
- Configurar diálogo.
- Configurar missão associada.

### Persistência

Todas as alterações devem ser salvas nos arquivos de cenário.

Não perder alterações após recompilar o projeto.

## Milestone 09 — Minimapa e Bússola

Implementar sistema de navegação.

### Minimapa

Atalho: M.

Exibir:

- Posição do jogador.
- Cidades.
- Estradas.
- NPCs importantes.
- Objetivos.
- Marcadores.
- Regiões descobertas.

### Marcadores

- NPCs.
- Missões.
- Pontos de interesse.
- Inimigos, quando aplicável.

### Bússola

Localizada na parte superior da HUD.

Exibir:

- Norte.
- Sul.
- Leste.
- Oeste.
- Direção dos objetivos.
- Distância dos objetivos.

### Marcador de destino

Permitir clicar no mapa para criar um marcador.

O marcador deve aparecer na bússola durante o gameplay.

## Milestone 10 — Otimizações Parte 1

Implementar otimizações de renderização.

### Frustum Culling

Não renderizar objetos fora da câmera.

Utilizar AABB e estruturas espaciais adequadas.

### Shadow Culling

Otimizar o processamento das sombras.

Manter três cascades:

- Cascade 0: proximidade.
- Cascade 1: distância média.
- Cascade 2: visão ampla.

Evitar renderização duplicada desnecessária.

### Props distantes

Objetos pequenos e sem física devem ter distância de renderização configurável.

### NPCs e inimigos

Reduzir atualizações de IA para personagens distantes quando não estiverem envolvidos em eventos relevantes.

## Milestone 11 — Otimizações Parte 2

Implementar otimização visual para cenários grandes.

### LOD

Criar diferentes níveis de detalhe para modelos.

### Billboards

Utilizar billboards para objetos distantes quando necessário.

### Instancing

Utilizar instancing para:

- Árvores.
- Vegetação.
- Pedras.
- Cercas.
- Caixas.
- Barris.
- Props repetidos.

### Texturas

Otimizar:

- Resolução.
- Compressão.
- Carregamento.
- Uso de memória.

### Streaming

Avaliar carregamento por regiões para evitar manter todo o mundo ativo simultaneamente.

## Milestone 12 — Quests, NPCs e Narrativa

Implementar o sistema de missões e diálogos.

Este milestone é essencial para a experiência narrativa de The Last Duel.

### NPCs

Criar NPCs com:

- Nome.
- Aparência.
- Localização.
- Diálogos.
- Função.
- Missões associadas.

### Sistema de diálogos

Permitir:

- Iniciar conversa.
- Exibir falas.
- Apresentar respostas.
- Avançar diálogos.
- Encerrar conversa.

As cenas narrativas importantes devem utilizar diálogos e eventos controlados.

### Sistema de quests

As missões devem possuir:

- Identificador.
- Nome.
- Descrição.
- Objetivos.
- Condições de conclusão.
- Recompensas.
- Estado.

Estados possíveis:

- Disponível.
- Aceita.
- Em andamento.
- Concluída.
- Entregue.

### Tipos de missões

- Eliminar bandidos.
- Investigar uma localização.
- Encontrar documentos.
- Buscar objetos.
- Proteger moradores.
- Escoltar personagens.
- Interceptar carregamentos.
- Investigar atividades suspeitas.
- Enfrentar pistoleiros.
- Descobrir informações sobre o antagonista.

### Missões secundárias

As missões secundárias devem ampliar a história da região e mostrar os efeitos do domínio do antagonista sobre a população.

Não devem substituir ou contradizer a narrativa principal.

### Campanha principal

A história deve ser dividida em cinco atos.

**ATO I — UMA NOVA VIDA**

O protagonista chega à Cidade Velha procurando tranquilidade.

Conhece a jovem e começa a desenvolver um relacionamento com ela.

O jogador explora a cidade, conhece moradores e descobre a influência do pai da jovem.

**ATO II — A VERDADE POR TRÁS DO ROMANCE**

O protagonista descobre que a jovem foi enviada pelo pai para se aproximar dele.

Entretanto, os sentimentos dela são verdadeiros.

O pai descobre o relacionamento, separa os dois e envia a filha para outro país.

Para impedir que o protagonista a procure, fabrica a notícia de que ela foi assassinada.

**ATO III — O CAMINHO DA VINGANÇA**

Acreditando que perdeu a mulher que ama, o protagonista inicia uma jornada contra o antagonista.

Enfrenta capangas, bandidos e pistoleiros.

Destrói gradualmente a estrutura de poder do vilão.

Explora diferentes regiões e descobre informações sobre as atividades ilegais do antagonista.

**ATO IV — O HOMEM POR TRÁS DO PODER**

O protagonista chega ao centro do império do antagonista.

Descobre documentos e provas que revelam a manipulação realizada pelo pai.

O caminho conduz ao confronto definitivo.

**ATO V — THE LAST DUEL**

O protagonista enfrenta o pai da jovem em um duelo final.

Após derrotá-lo, descobre que a jovem nunca morreu.

Ela havia sido enviada para outro país e está retornando.

O protagonista percebe que sua jornada de vingança foi construída sobre uma mentira.

O jogo termina com o reencontro dos dois.

### Regra narrativa fundamental

**Não revelar antecipadamente a sobrevivência da jovem.**

As pistas devem ser sutis e distribuídas ao longo da campanha.

A revelação deve acontecer depois do confronto final.

Não modificar esse acontecimento sem autorização.

## Milestone 13 — Sons e Música

Implementar sistema de áudio.

### Sons de gameplay

- Passos.
- Corrida.
- Disparos.
- Recarga.
- Impactos.
- Dano recebido.
- Morte.
- Interações.
- Cavalos.
- Portas.
- Objetos.
- Ambiente.

### Sons ambientais

- Vento.
- Pássaros.
- Cavalos.
- Animais.
- Saloon.
- Conversas.
- Locomotivas.
- Madeira rangendo.
- Atividade da cidade.

### Música

Criar trilhas para:

- Menu principal.
- Exploração.
- Cidade.
- Saloon.
- Romance.
- Combate.
- Perseguições.
- Confrontos.
- Duelo final.
- Reencontro.

### Direção sonora

A música deve respeitar o estilo western.

Utilizar instrumentação associada ao Faroeste, com composições cinematográficas.

O duelo final deve trabalhar o silêncio e a tensão antes do confronto.

## Milestone 14 — Polimento de UI e UX

Revisar toda a interface.

### HUD

- Vida.
- Munição.
- Arma equipada.
- Dinheiro.
- Experiência.
- Bússola.
- Objetivo atual.

### Inventário

- Slots.
- Ícones.
- Informações dos itens.
- Equipamentos.
- Munições.

### Quests

- Nome da missão.
- Descrição.
- Objetivos.
- Progresso.
- Recompensas.

### Interface visual

Utilizar identidade western.

- Tema escuro.
- Detalhes em couro.
- Bordas discretas.
- Cores terrosas.
- Tipografia temática.
- Ícones consistentes.

**Não remover funcionalidades existentes.** Melhorar organização, apresentação e usabilidade.

---

# 6. Milestone Final — Polimentos

Conjunto de tarefas de correção e refinamento.

## 6.1. Personagens e Animações

- Corrigir clipping de roupas.
- Corrigir posições dos coldres.
- Corrigir alinhamento das armas.
- Corrigir transições de animações.
- Corrigir recarga.
- Corrigir mira.
- Corrigir movimentação.
- Corrigir animações de morte.

## 6.2. Combate

- Ajustar precisão das armas.
- Ajustar dano.
- Ajustar alcance.
- Ajustar recarga.
- Corrigir detecção de colisões.
- Corrigir disparos.
- Corrigir reações ao dano.
- Ajustar comportamento dos inimigos.

## 6.3. Duelos

- Ajustar câmera.
- Ajustar distância entre personagens.
- Ajustar apresentação cinematográfica.
- Ajustar tempo de reação.
- Corrigir sincronização de animações.
- Melhorar efeitos sonoros.

## 6.4. Cenários

- Corrigir colisões.
- Corrigir posicionamento de construções.
- Corrigir vegetação.
- Corrigir iluminação.
- Corrigir sombras.
- Corrigir elementos flutuantes.
- Melhorar densidade e distribuição dos objetos.

## 6.5. Performance

- Otimizar instancing.
- Otimizar culling.
- Otimizar sombras.
- Otimizar IA.
- Otimizar física.
- Otimizar animações.
- Otimizar texturas.
- Otimizar carregamento de regiões.

## 6.6. Sistemas

- Validar inventário.
- Validar armas.
- Validar munição.
- Validar quests.
- Validar diálogos.
- Validar recompensas.
- Validar progressão.
- Validar salvamento.
- Validar carregamento.

## 6.7. Build Final

- Compilar Release.
- Testar executável.
- Validar assets.
- Validar áudio.
- Validar mapas.
- Validar configurações.
- Corrigir erros críticos.
- Testar desempenho.
- Preparar versão final para Windows.

---

# 7. Direção de Arte

A identidade visual de The Last Duel deve ser consistente em todos os elementos.

## 7.1. Estilo

Faroeste cinematográfico, com ambientes detalhados e personagens realistas.

Referências visuais:

- Construções do Velho Oeste.
- Cidades de fronteira.
- Fazendas isoladas.
- Desertos.
- Cânions.
- Estações ferroviárias.
- Salões e estabelecimentos de época.

## 7.2. Paleta de cores

- Marrom.
- Bege.
- Ocre.
- Dourado.
- Vermelho escuro.
- Preto.
- Tons alaranjados de pôr do sol.

## 7.3. Iluminação

Priorizar:

- Luz solar natural.
- Sombras realistas.
- Iluminação quente.
- Atmosfera empoeirada.
- Névoa ambiental quando necessária.
- Ciclo de dia e noite, caso implementado.

## 7.4. Personagens

Todos os modelos devem possuir:

- Silhueta identificável.
- Materiais PBR.
- Texturas adequadas.
- Rig funcional.
- Animações coerentes.
- Compatibilidade com os sistemas de gameplay.

---

# 8. Sistema de Salvamento

O jogo deve possuir salvamento persistente.

Salvar:

- Posição do jogador.
- Vida.
- Experiência.
- Nível.
- Dinheiro.
- Inventário.
- Armas.
- Munições.
- Missões.
- Progresso narrativo.
- NPCs relevantes.
- Estado das regiões.
- Configurações.

O progresso narrativo deve ser salvo de maneira segura para evitar que eventos importantes sejam executados incorretamente após carregar uma partida.

Criar sistema de slots de salvamento, se necessário.

---

# 9. Regras de Desenvolvimento

## 9.1. Reutilização

Antes de implementar qualquer funcionalidade:

- Verificar se já existe.
- Reutilizar sistemas existentes.
- Evitar duplicação.
- Manter arquitetura organizada.

## 9.2. Desenvolvimento Progressivo

Não implementar vários sistemas complexos simultaneamente.

Trabalhar em pequenas tarefas.

Cada milestone deve possuir critérios de conclusão.

## 9.3. Validação

Após implementar uma funcionalidade:

- Compilar.
- Executar.
- Testar.
- Verificar logs.
- Validar comportamento.
- Corrigir problemas.

Não considerar uma tarefa concluída apenas porque o código foi escrito.

## 9.4. Narrativa

A história de The Last Duel deve ser preservada.

Não alterar:

- A relação entre protagonista e jovem.
- O plano inicial do pai.
- A separação do casal.
- A falsa notícia de assassinato.
- A jornada de vingança.
- O duelo final.
- A revelação de que a jovem está viva.
- O reencontro.

Novas missões e personagens podem ampliar o universo, mas devem respeitar os acontecimentos principais.

## 9.5. Assets

Ao criar ou importar assets:

- Respeitar o período histórico.
- Evitar elementos futuristas.
- Evitar armas incompatíveis com a ambientação.
- Manter consistência de escala.
- Utilizar materiais adequados.
- Organizar arquivos por categoria.
- Utilizar o Asset Cooker.

---

# 10. Objetivo Final do Projeto

Desenvolver **The Last Duel**, um RPG de ação e aventura em terceira pessoa, com mundo aberto, combate western, exploração, progressão, missões e narrativa cinematográfica.

O jogador deve sentir que está vivendo uma jornada no Velho Oeste.

A experiência deve apresentar:

- Mundo explorável.
- Cidades vivas.
- Personagens memoráveis.
- Combate com armas de fogo.
- Duelos cinematográficos.
- Missões principais e secundárias.
- Evolução do protagonista.
- Interações com NPCs.
- Ambientação western.
- História emocional.
- Reviravolta narrativa.

**Frase de identidade do jogo:**

"Ele cruzou o Velho Oeste para vingar a mulher que amava. Mas a maior mentira de sua vida ainda estava por ser revelada."

---

# 11. Instrução Final para o Agente de Desenvolvimento

Você está trabalhando no projeto **The Last Duel**.

O projeto utiliza C++, Visual Studio 2022, raylib, Jolt Physics, GLM e Dear ImGui.

Sua responsabilidade é desenvolver o jogo respeitando a arquitetura existente e as especificações deste documento.

Prioridades:

1. Preservar a estrutura técnica existente.
2. Desenvolver sistemas reutilizáveis.
3. Implementar os milestones progressivamente.
4. Manter consistência visual western.
5. Preservar a narrativa principal.
6. Otimizar o desempenho.
7. Validar todas as implementações.
8. Evitar funcionalidades desnecessárias.
9. Não substituir sistemas existentes sem justificativa.
10. Não declarar sucesso sem testar.

**Não criar um motor gráfico diferente. Não introduzir tecnologias incompatíveis com a arquitetura. Não modificar a história principal sem autorização.**

O resultado final deve ser um jogo de Faroeste completo, funcional, otimizado e visualmente consistente, com uma experiência narrativa centrada em amor, mentira e vingança.

**THE LAST DUEL — THE WEST NEVER FORGETS.**