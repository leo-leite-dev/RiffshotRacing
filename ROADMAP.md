# RIFFSHOT RACING V2 — Roadmap de desenvolvimento

> Documento de planejamento para o proprietário e a Normandy. Complementa o `AGENTS.md` da raiz do V2, sem autorizar implementação, instalação, commit, push, publicação ou avanço automático. A autorização de cada tarefa e o aceite de cada etapa pertencem ao proprietário.

## 1. Objetivo e estratégia

Construir o RIFFSHOT RACING V2, um jogo de corrida arcade 3D com combate veicular, progressão e identidade visual própria, aproveitando o Motor Rock como base funcional e o RIFFSHOT RACING V1 como referência de identidade visual e fluxo de interface. O objetivo final é uma versão jogável no navegador; o executável Windows é a baseline de desenvolvimento atual.

**Decisão do proprietário (28/11/2026):** manter o gameplay original do Motor Rock, sem importar a física, dirigibilidade, controles, câmeras de corrida, IA, combate, armas, balanceamento ou regras de jogo do V1.

**Estratégia:** adaptar a identidade visual e o fluxo de interface de maneira incremental, conectando as telas aos sistemas nativos do Motor Rock. Preservar também veículos, pistas, garagem, economia, melhorias, campanha, desbloqueios e saves como sistemas funcionais originais. Mudanças de regras não fazem parte deste roadmap. Correções específicas e adaptações técnicas indispensáveis ao porte exigem autorização e validação contra a baseline. A arquitetura web ainda será decidida com evidências.

| Projeto | Caminho | Regra |
| --- | --- | --- |
| RIFFSHOT RACING V2 | `D:\Projetos\Games\RIFFSHOT-RACING-V2` | Único projeto ativo, com escrita no escopo autorizado. |
| Motor Rock | `D:\Projetos\Games\Motor-Rock` | Baseline original preservada; somente leitura. |
| RIFFSHOT RACING V1 | `D:\Projetos\Games\rock-n-racing-ia-develop` | Referência visual e de navegação; somente leitura. |

## 2. Painel de progresso

Atualizado em 28/11/2026. **Etapa 3/8 — análise e planejamento em andamento; implementação aguarda aprovação do plano.** As etapas 1 e 2 foram aceitas para avanço (25% das etapas, não uma estimativa do esforço total).

| Etapa | Objetivo | Status |
| --- | --- | --- |
| 1 | Obter e validar o Motor Rock original | Concluída — validação manual do proprietário |
| 2 | Preparar o projeto independente V2 | Concluída para avanço — aceite do proprietário; ressalvas documentadas |
| 3 | Migrar as telas iniciais do V1 | Em andamento — análise/plano; implementação aguarda aprovação |
| 4 | Migrar a seleção de personagens | Planejada |
| 5 | Adaptar a apresentação da seleção de veículos e garagem | Planejada |
| 6 | Adaptar a apresentação da campanha e do mapa galáctico | Planejada |
| 7 | Consolidar identidade visual e validar preservação do gameplay | Planejada |
| 8 | Portar para navegador | Planejada |

Estados de trabalho: **planejada**, **em andamento**, **bloqueada**, **aguardando aceite**, **concluída**. Em cada entrega, distinguir implementado, validado, não validado e experimental. Nunca inventar evidências nem marcar uma etapa concluída por build aprovado isoladamente.

## 3. Etapa 1/8 — Obter e validar o Motor Rock original

**Status:** concluída em 28/11/2026, conforme confirmação do proprietário.

**Objetivo:** obter uma baseline jogável, compilada do código-fonte, antes de desenvolver funcionalidades próprias.

### Resultados registrados

- [x] Código-fonte Motor Rock/rrr3d obtido em `Motor-Rock`.
- [x] Ambiente MSVC x86, CMake, Ninja e dependências externas preparados.
- [x] Alvo `RRR3d` compilado. A tentativa PhysX 2.8.4 falhou na inicialização; a compilação PhysX 2.8.3 superou o bloqueio.
- [x] Assets da distribuição 1.2 extraídos localmente por ISx e LessMSI, sem executar o instalador; a pasta `Data` e XML originais foram integrados.
- [x] Motor Rock iniciado com os binários compilados. O proprietário confirmou que o jogo é jogável e que os sistemas testados funcionam.

**Aceite registrado:** teste manual do proprietário, incluindo a confirmação geral após a solicitação de testar corrida, IA, armas, colisões, garagem, melhorias, finalização e saves. Não há relatório automatizado individual nem medições de desempenho fornecidos. Não repetir toda a validação sem motivo.

**Riscos residuais:** autenticidade do instalador não confirmada por assinatura/hash oficial; direitos de distribuição dos assets não demonstrados; MapEditor encontrou dependência MFC ausente na tentativa de build geral e não é requisito desta etapa. Essas pendências não invalidam o teste local do jogo, mas precisam ser tratadas quando relevantes.

## 4. Etapa 2/8 — Preparar o projeto independente V2

**Status:** aceita pelo proprietário para avançar à etapa 3 em 28/11/2026. A evidência de build independente e abertura do executável é manual e relatada pelo proprietário.

**Objetivo:** estabelecer uma baseline recuperável e reproduzível dentro do V2, sem modificar o gameplay.

### Progresso e tarefas

- [x] Clone local com `git clone --no-hardlinks`, a partir do Motor Rock.
- [x] Cópia de `extern` e `bin/Release` realizada sem erro relatado.
- [x] Proprietário confirmou a abertura da cópia V2. Isso valida a abertura dos binários copiados, não uma compilação independente nem uma corrida completa executada no V2.
- [x] Confirmar `AGENTS.md` e `ROADMAP.md` na raiz e lê-los nesta sessão.
- [x] Verificar raiz Git, branch, remoto e estado: raiz V2 correta, branch `linux`, `origin` aponta para `D:\Projetos\Games\Motor-Rock`; no início, somente `AGENTS.md` e `ROADMAP.md` apareciam como não rastreados. Nenhum remoto foi alterado.
- [ ] Completar inventário de XML/Data, caminhos de saves e configurações e confirmar eventual compartilhamento de persistência com o Motor Rock. A análise desta tarefa identificou dependência do diretório de trabalho em `bin/Release`, mas não concluiu o inventário de persistência.
- [x] Mapear a arquitetura CMake: `RRR3d` liga `LexStd`, `MathLib` e `Rock3dGame`; `Rock3dGame` depende de `NetLib` e `Rock3dEngine`; o engine integra Direct3D 9 e PhysX. O alvo documentado não exige MapEditor.
- [x] Documentar arquitetura, pré-requisitos, comandos de build e execução no `README.md`, além do estado de licença conhecido (`LICENSE` contém GPL-3.0) e da pendência de direitos dos assets/dependências.
- [x] Confirmar que o preset escreve em `bin/Release`, destino dos binários executáveis.
- [x] Proprietário resolveu manualmente o bloqueio do toolchain e relatou build independente do preset `msvc-x86-physx283-release`, alvo `RRR3d`, com 134 passos concluídos; versões informadas: CMake 4.4.4, Ninja 1.13.2 e MSVC x86.
- [x] Proprietário confirmou que o novo executável abriu corretamente. A Normandy não repetiu build nem execução.
- [ ] Smoke test de menu e corrida com perfil isolado e conferência de log da compilação/execução: não relatados nesta atualização.
- [ ] Confirmar inventário/isolamento de saves e configurações. A cópia de recuperação dos binários anteriores à compilação também não foi documentada; não afirmar que foi criada.

### Referência de build (PowerShell)

Executar somente na sub-tarefa autorizada, após verificar ambiente e proteger a baseline:

```powershell
Set-Location 'D:\Projetos\Games\RIFFSHOT-RACING-V2'
cmake --preset msvc-x86-physx283-release
if ($LASTEXITCODE -ne 0) { throw 'Falha na configuracao CMake' }
cmake --build --preset msvc-x86-physx283-release --target RRR3d --parallel 4
if ($LASTEXITCODE -ne 0) { throw 'Falha na compilacao' }
```

O proprietário confirmou a compilação independente e a abertura do novo executável. A Normandy não repetiu a validação. No V2, o jogo depende de runtime PhysX compatível disponível no `PATH`; iniciar `RRR3d.exe` com diretório de trabalho `bin/Release`. Não instalar componentes nem substituir DLLs sem autorização. Não exigir build de MapEditor.

**Aceite para avanço:** autorizado pelo proprietário ao iniciar a etapa 3 e confirmar a compilação independente (134 passos) e a abertura do novo executável. Isso não afirma que corrida, isolamento de saves, log desta execução ou recuperação dos binários anteriores tenham sido validados; esses itens permanecem registrados como pendências, sem bloquear a análise autorizada da etapa 3.

**Dependências/riscos:** ambiente legado x86; bibliotecas DirectX/PhysX; eventuais caminhos absolutos ou saves compartilhados; direitos dos assets; binários de origem copiados. Qualquer bloqueio deve interromper o avanço, não provocar reescrita automática.

## 5. Etapa 3/8 — Migrar as telas iniciais

**Status:** em andamento — fluxo nativo completo analisado e plano revisado conforme a direção definitiva do proprietário; nenhuma implementação antes da aprovação deste plano.

**Objetivo:** substituir a apresentação do fluxo inicial do Motor Rock pela linguagem visual do RIFFSHOT RACING V1 e ligar cada ação ao contrato nativo correspondente, sem substituir a corrida original.

- [x] Inspecionar a sequência V1 de splash, menu e dificuldade; entradas, transições, responsividade e recursos realmente usados.
- [x] Mapear o fluxo C++ completo alcançável pelos cinco itens do menu nativo: jogador, rede, opções, autores e saída, incluindo submenus, perfis, diálogos e ramificações de rede condicionais.
- [ ] Obter aprovação do proprietário para o plano tela por tela e confirmação de procedência/direitos dos artworks do V1 antes de copiá-los para o V2.
- [ ] Substituir visualmente apenas as telas do fluxo inicial autorizado, preservando contratos, textos localizados, configurações e ações nativas; não importar regras de gameplay do V1.
- [ ] Validar visualmente e funcionalmente todas as ramificações implementadas, retornos, entradas, estados carregando/erro e a chegada ao início da partida nativa. Produzir capturas reais direcionadas.

### Análise confirmada

- No build normal, `World::RunGame()` chama `GameMode::Run(true)`. Esse método cria e anima `Data\GUI\yardLogo.png` (Yard Team) e `Data\GUI\laboratoria24.png`; depois exibe por um frame a imagem transitória `Data\GUI\startLogo.dds`. `GameMode::StartGame()` chama `FreeIntro()`, cria `Menu` e abre `Menu::msMain2`. A proposta remove as duas logos e suprime o artwork legado de startup, mantendo a inicialização/carregamento do jogo. O conteúdo binário de `startLogo.dds` não foi visualmente inspecionado nesta análise; será tratado como arte transitória legada e não exibido no novo fluxo.
- A primeira execução pode abrir `StartOptionsMenu` via `CheckStartupMenu()` (câmera, resolução, idioma, comentarista) ou um aviso sobre vídeo discreto. Esses fluxos devem permanecer funcionais e receber foco corretamente no visual RIFFSHOT.
- O V1 inicia em `SplashScene` e depois `MainMenuScene`. `splash-background.png` e `main-menu-artwork.png` são PNGs 1672×941; `menu-button-sprite-sheet.png` é PNG 2560×1440. O splash confirma por Enter/clique, aguarda 1,5 s e faz fade de ~240 ms; o menu tem `SOLO` ativo e `CO-OP`/`ONLINE` bloqueados. A `DifficultySelectionScene` também usa o artwork principal e a folha de botões, mas oferece somente NORMAL/DIFÍCIL/VOLTAR.
- O menu nativo V2 expõe jogo individual, multijogador, opções, autores e sair. Os callbacks existentes implementam as ramificações descritas na tabela abaixo. A navegação e persistência continuam nativas; os dados, perfis, dificuldade, rede e ações não devem ser simulados nem substituídos por estados do RIFFSHOT V1.
- Opções V2 já abrangem abas Jogo, Gráficos, Rede e Controles. Há também opções iniciais de primeiro uso. O `OptionsMenu` e diálogos comuns são reutilizados em outras partes do jogo; reestilizá-los pode alterar visualmente opções/diálogos abertos durante a pausa, embora os contratos e gameplay permaneçam inalterados.
- As ramificações Steam são compiladas condicionalmente por `STEAM_SERVICE` (e algumas opções também por `_RETAIL`). O plano mantém cada opção somente nos builds em que o serviço e o caminho nativo existem; não cria um substituto para serviços ausentes.
- Não foram encontradas entradas em `CREDITS.md` ou `THIRD_PARTY_NOTICES.md` que identifiquem individualmente a procedência/licença dos três PNGs acima. A proposta visual os aponta para reutilização, mas a cópia/redistribuição permanece condicionada à confirmação de direitos ou licença. As imagens originais do Motor Rock não serão apagadas da árvore local; deixarão de ser exibidas/referenciadas na sequência de inicialização aprovada.
- As telas visuais substituídas usam atualmente o layout `mainFrame.dds`/painéis e os skins de botão `GUI\button*.tga/png` do Motor Rock. A proposta preserva seus frames, estados, dados e callbacks C++, mas não mantém esses layouts/skins nas telas do fluxo inicial; HUD, telas da corrida e demais partes fora do escopo continuam intactas.

### Plano objetivo, tela por tela — aguardando aprovação

| Tela/estado | Opções, origem e destino funcionais | Base visual e trabalho previsto |
| --- | --- | --- |
| Inicialização | `World::RunGame()` → carregar engine/recursos → splash RIFFSHOT. Não exibir Yard Team, Laboratoria 24 nem o artwork legado transitório `startLogo.dds`. | Remover o caminho visual das logos do boot; manter o carregamento e a criação do `GameMode`. Confirmar em execução que nenhum frame antigo aparece. |
| Splash | Enter ou clique → menu principal; ainda não inicia corrida nem altera save. | Reutilizar `src/assets/ui/menus/splash-background.png` e a composição do `SplashScene`; implementar a entrada/transição em widget/estado DirectX 9 nativo. |
| Menu principal | **Um Jogador** → tela Jogo; **Multijogador** → tela Multijogador; **Opções de jogo** → Opções; **Autores** → Créditos; **Sair** → `Menu::Terminate()` (com confirmação de salvamento Steam somente se a condição nativa ocorrer). | Reutilizar `main-menu-artwork.png` e os frames ativos/bloqueados/ícones de `menu-button-sprite-sheet.png`. Criar cinco controles RIFFSHOT dinâmicos; não mostrar CO-OP/ONLINE bloqueados no lugar das funções nativas. O callout visual de créditos conduz a Autores. |
| Jogo | **Campeonato** → Campeonato; **Skirmish** → Dificuldade, habilitado somente após o tutorial exigido pelo Motor Rock; **Voltar** → menu principal. | Tela própria no padrão RIFFSHOT; não há tela V1 equivalente para esta escolha nativa. Preservar o estado de seleção e os gates existentes. |
| Campeonato | **Continuar** → perfil mais recente (desabilitado se não houver); **Novo jogo** → Dificuldade; **Carregar** → Perfis (desabilitado sem perfis); **Voltar** → Jogo. | Tela própria RIFFSHOT, sem reproduzir layout antigo. Valores/gates continuam sendo lidos de perfis nativos. |
| Perfis/carregar | Selecionar perfil → `StartMatch` com perfil/dificuldade salvos; excluir perfil → confirmação existente → apagar somente após confirmação; **Voltar** → Campeonato. | Tela própria RIFFSHOT com lista rolável, estados vazios e confirmação RIFFSHOT; preserva filtros single-player/multiplayer e dados do perfil. |
| Dificuldade | **Fácil**, **Normal**, **Difícil** → `StartMatch` no modo e contexto já selecionados; **Voltar** → estado anterior (Jogo ou Campeonato). | Reaproveitar a linguagem visual da `DifficultySelectionScene` e seus frames/artwork; adaptar para as três dificuldades nativas localizadas. Não importar descrições nem balanceamento V1 (a tela V1 tem apenas Normal/Difícil). |
| Multijogador | **Criar jogo** → Tipo de servidor; **Entrar em jogo** → Tipo de conexão; **Voltar** → menu principal. | Nova tela RIFFSHOT. V1 só tem CO-OP/ONLINE bloqueados, sem telas funcionais correspondentes. |
| Criar jogo / tipo de servidor | **Local** → Jogo; **Steam**/**Lobby Steam** → Jogo, apenas quando os caminhos nativos condicionais estiverem compilados; **Voltar** → Multijogador. Depois segue Campeonato/Novo/Carregar/Dificuldade e chama os caminhos nativos de host/lobby. | Nova tela RIFFSHOT para opções de criação; manter os callbacks de `ServerTypeFrame`, `GameModeFrame` e `TournamentFrame`. Não criar modo co-op ou regras novas. |
| Entrar / tipo de conexão | **LAN** → Lista LAN; **Endereço IP** → Conexão por IP; **Steam**/**Steam LAN**/**Lobby Steam** → navegadores/matchmaking correspondentes quando disponíveis; **Voltar** → Multijogador. | Nova tela RIFFSHOT com linhas/botões para serviços efetivamente compilados; sem controles fictícios para serviço ausente. |
| Lista LAN | Atualização/ping nativos; selecionar host → `ConnectMatch`; **Voltar** → encerra ping/conexão e retorna ao tipo de conexão. | Nova tela RIFFSHOT com lista dinâmica, estado pesquisando, lista vazia e erros; preservar callbacks de rede e atualização. |
| Conexão por IP | Digitar endereço suportado, **Conectar** → `ConnectMatch`; **Voltar** → fecha conexão e retorna. | Nova tela RIFFSHOT com campo nativo, teclado numérico/entrada existente, conexão e estados de erro; não substituir protocolo. |
| Steam (condicional) | Navegador de servidores, matchmaking/lobby, entrar/sair, **Iniciar partida** e **Voltar** → callbacks `SteamService` existentes. | Novas telas RIFFSHOT apenas para subfluxos presentes no build `STEAM_SERVICE`; sem alegar que foram validadas no build atual. |
| Opções de jogo | Abas **Jogo**, **Gráficos**, **Rede**, **Controles**; cada uma mantém seus steppers/volume/mapeamentos; **Aplicar** salva/aplica; **Voltar** cancela alterações conforme contrato. | Nova composição RIFFSHOT baseada nos mesmos fundos/frames do V1. Manter todos os campos nativos e localização: jogo (câmeras/HUD/dificuldade/limites/voltas/etc.), gráficos (resolução/filtros/MSAA/sombras/efeitos/janela), rede/idioma/locutor/volumes e remapeamento de controles. `OptionsMenu` também é aberto pelo menu de pausa; como é um componente compartilhado, a proposta aplica o mesmo visual RIFFSHOT nessa tela de opções durante a pausa, sem mudar controles ou opções. |
| Configuração inicial | Câmera, resolução, idioma, comentarista, **Aplicar** e avisos de dispositivo/vídeo; conclusão → retorna ao splash/menu sem perder foco. | Nova moldura/modal RIFFSHOT; reaproveitar os mesmos dados e callbacks de `StartOptionsMenu` e `CheckStartupMenu`. |
| Autores/créditos | Rolagem/leitura do conteúdo nativo; Voltar/tecla de retorno → menu principal; manter o retorno automático após o ciclo de 107 s do `FinalMenu`. | Criar tela RIFFSHOT: o V1 tem apenas acesso externo “Créditos e licenças”, não o painel nativo do V2. Preservar conteúdo de autoria/licenças e comportamento de áudio; transpor texto/slides informativos necessários para apresentação RIFFSHOT, sem manter a arte/slideshow antigo do `FinalMenu`. |
| Confirmações/avisos de menu | Sim/Não, OK, Aplicar/Cancelar e estados de espera/erro encaminham aos mesmos eventos que hoje (exclusão de perfil, rede, vídeo, Steam). | Criar/estilizar componentes modais RIFFSHOT e preservar mensagens/decisões. Como alguns diálogos são compartilhados, a mudança visual também pode alcançar confirmações em garagem/pausa; nenhuma compra, save ou ação será alterada. |
| Sair | Sem tela adicional no caminho normal: termina a aplicação; se o salvamento Steam estiver em andamento, mantém o prompt nativo Sair/Cancelar. | Ação disponível no menu RIFFSHOT; prompt condicional usa o visual RIFFSHOT, sem introduzir confirmação nova no caminho normal. |

### Assets RIFFSHOT propostos

- Reutilizar, se os direitos forem confirmados: `splash-background.png`, `main-menu-artwork.png` e `menu-button-sprite-sheet.png`.
- Reaproveitar os recortes/documentação visual existentes de frame ativo/bloqueado e ícone; não usar screenshots como interface. Transpor layout, seleção, hover, fades e proporção do V1 para widgets C++/Direct3D 9, sem Vite, Phaser ou canvas no executável.
- Construir no V2 os painéis, listas, campos de endereço, abas e estados específicos que o V1 não tem, usando o fundo, bordas, botões e hierarquia tipográfica RIFFSHOT. Usar os textos localizados do V2 para não perder idiomas; os glifos da folha V1 não cobrem todo o texto/localização nativa.
- **Limite da etapa 3:** termina no encaminhamento real para `StartMatch` ou para o menu nativo correspondente. A seleção de personagens permanece na etapa 4; garagem, campanha/mapa, HUD, corrida, combate, física, IA, câmeras de gameplay e progressão não são migrados nem modificados nesta etapa.
- **Não implementado:** nenhuma tela, asset ou fluxo foi copiado/adaptado no V2. O presente conteúdo é somente análise e plano.

**Critérios de aceite:** sequência acordada reproduzida e visualmente aceita pelo proprietário; navegação funcional, sem telas puladas ou estados falsos; fluxo nativo restante e corrida preservados. Seleção de personagens é a etapa seguinte; se for necessária como transição, manter a implementação existente, sem redesenhá-la por antecipação.

**Riscos/dependências:** diferenças entre Three.js/Vite e DirectX 9/C++; fontes, proporções, assets e estados do V1; contratos de navegação e carregamento da engine. Não introduzir webview ou nova engine sem aprovação.

## 6. Etapa 4/8 — Migrar a seleção de personagens

**Status:** planejada; depende da etapa 3.

**Objetivo:** incorporar a experiência de seleção do V1, ligada ao estado real de jogador/campeonato do V2.

- [ ] Mapear personagens disponíveis, retratos, atributos, identificadores e seleção do V1 e do Motor Rock. Propor correspondência explícita entre a apresentação do V1 e os personagens nativos; preservar atributos e regras do Motor Rock. Lacunas de correspondência precisam de decisão do proprietário, sem alterações automáticas de regras.
- [ ] Implementar layout aprovado, navegação, seleção, confirmação, retorno e estados disponíveis/bloqueados quando existirem no produto aprovado.
- [ ] Integrar a escolha ao domínio nativo; preservar o estado ao avançar e voltar e persistir somente conforme o contrato autorizado.
- [ ] Testar escolhas representativas e confirmar que o personagem efetivamente selecionado chega ao próximo fluxo nativo, sem pular telas ou iniciar corrida indevidamente.

**Critérios de aceite:** fidelidade visual aprovada, personagem real selecionado e refletido no estado do jogo, avanço/retorno coerentes e regressão direcionada do fluxo até a corrida. Não migrar garagem ou balanceamento nesta etapa.

**Riscos/dependências:** IDs e atributos incompatíveis; retratos e licenças; diferenças no save. Não criar personagens, atributos ou desbloqueios fictícios.

## 7. Etapa 5/8 — Adaptar a apresentação da seleção de veículos e garagem

**Status:** planejada; depende da etapa 4.

**Objetivo:** adaptar apenas a apresentação da seleção de veículos e garagem, mantendo os sistemas nativos de veículos, compras, atributos e melhorias.

- [ ] Mapear catálogo, veículo inicial, estados, propriedade, dinheiro, compras, upgrades e preview nativos; usar o V1 apenas como referência de apresentação.
- [ ] Aprovar layout e navegação antes de implementar; manter regras originais de dinheiro, pontuação, compras e upgrades, sem importar a economia do V1.
- [ ] Integrar telas e ações ao catálogo e estado reais; manter seleção, compra/equipamento e retorno consistentes, incluindo tratamento de saldo insuficiente quando aplicável.
- [ ] Testar que o veículo escolhido/equipado é utilizado na corrida e que compras/melhorias persistem corretamente em perfil de teste.

**Critérios de aceite:** seleção funcional sem saltos no fluxo, garagem conectada ao domínio, alterações de dinheiro e inventário corretas, persistência e corrida sem regressões diretamente relacionadas; aceite visual do proprietário.

**Riscos/dependências:** modelos, escala, pivôs, atributos, compatibilidade de upgrades e saves. Não substituir a física ou alterar balanceamento sem decisão específica.

## 8. Etapa 6/8 — Adaptar a apresentação da campanha e do mapa galáctico

**Status:** planejada; depende da etapa 5.

**Objetivo:** adaptar a apresentação da campanha e do mapa galáctico ao campeonato nativo do Motor Rock, sem mudar suas regras de progressão.

- [ ] Mapear planetas, pistas, rivais, divisões, metas, desbloqueios, resultados e recompensas nativos; usar referências do V1 apenas para apresentação visual.
- [ ] Definir correspondência entre elementos visuais e dados nativos; preservar as regras de progressão, pontuação, desbloqueios e recompensas do Motor Rock.
- [ ] Integrar mapa, seleção de eventos, estados bloqueados/disponíveis, resultados e atualização do progresso aos sistemas reais.
- [ ] Testar ciclo seleção de evento → corrida → resultado → atualização de progresso → retorno/reabertura, com perfis descartáveis. Validar condições de bloqueio e persistência.

**Critérios de aceite:** mapa navegável com dados reais, corridas corretas iniciadas a partir da seleção, progresso/recompensas consistentes e salvos conforme contrato nativo; sem desbloqueios artificiais ou corrupção de saves.

**Riscos/dependências:** divergências de campanha, IDs de pistas, XML, versões de save e economia. Migração de formato exige backup, compatibilidade, estratégia de recuperação e autorização.

## 9. Etapa 7/8 — Consolidar identidade visual e validar preservação do gameplay

**Status:** planejada; depende da etapa 6.

**Objetivo:** consolidar a identidade visual do RIFFSHOT V2 sem alterar o gameplay original do Motor Rock. Esta etapa não é uma etapa de adaptação da jogabilidade.

- [ ] Inventariar itens de apresentação restantes (HUD, menus, logotipos, fontes, texturas, modelos visuais, efeitos e áudio) e priorizar com o proprietário. Não alterar elementos sem autorização.
- [ ] Adaptar apenas os itens visuais/sonoros aprovados, mantendo estados e contratos nativos. Não alterar controles, câmeras de corrida, física, colisores, dimensões funcionais, atributos, armas, IA, regras ou balanceamento.
- [ ] Substituir ou adequar assets com licenças verificadas quando autorizado. Preparar inventário de procedência, créditos e restrições; não publicar material incerto. Em modelos e texturas, preservar compatibilidade com colisores, pivôs, escala e animações nativas.
- [ ] Validar a fidelidade da identidade visual em capturas reais; comparar com a baseline Windows o comportamento dos veículos, combate, adversários, pistas, resultados e progressão nos cenários afetados.
- [ ] Medir desempenho proporcionalmente ao risco das alterações; registrar regressões, limitações e pendências. Corrigir bugs somente no escopo autorizado, sem redesenhar gameplay.

**Critérios de aceite:** identidade visual aprovada pelo proprietário; gameplay original do Motor Rock preservado nos cenários relevantes; ciclo principal jogável, sem regressões de corrida, combate, garagem ou campanha; desempenho e evidências documentados. Não implementar co-op, online ou funcionalidades adicionais por rotina.

**Riscos/dependências:** licenciamento de músicas e recursos, desempenho, compatibilidade legada e alterações visuais que afetem colisores, atributos ou visibilidade do jogo. Mudanças técnicas de alto risco exigem aprovação específica e estratégia de recuperação.

## 10. Etapa 8/8 — Portar para navegador

**Status:** planejada; depende da etapa 7. Riscos e dependências podem ser documentados antes; implementação de porte ou troca de backend não está autorizada antecipadamente.

**Objetivo:** obter uma versão jogável no navegador com o ciclo principal aprovado do V2 e comportamento de gameplay original do Motor Rock, preservando a baseline Windows até validação e aceite. Uma eventual substituição de backend por incompatibilidade técnica deve ser aprovada e reproduzir o comportamento nativo, não introduzir a física ou regras do V1.

### 8A — Investigação e decisão arquitetural

- [ ] Inventariar Win32, DirectX 9/HLSL, PhysX 2.8.3, bibliotecas, áudio/vídeo, input, arquivos, persistência, threads, rede, formatos de assets e licenças.
- [ ] Comparar alternativas fundamentadas (por exemplo, porte C++/WebAssembly via Emscripten, adaptação de renderização WebGL/WebGPU ou solução híbrida). Determinar o que pode ser reaproveitado e o que exigirá substituição. Não assumir conversão direta de DirectX ou disponibilidade web de PhysX legado.
- [ ] Apresentar estratégia recomendada, riscos, requisitos de navegador, estimativa qualitativa do esforço e critérios de reversão. Obter aprovação antes de implementar.

### 8B — Prova de viabilidade isolada

- [ ] Criar protótipo separado, sem substituir a versão oficial; demonstrar carregamento de recursos autorizados, renderização, input, áudio e uma corrida representativa com física e IA reais.
- [ ] Medir comportamento, frame time, carregamento, compatibilidade e fidelidade em relação à versão Windows. Não confundir vídeo, streaming remoto ou mock com um porte nativo para navegador.
- [ ] Solicitar decisão de continuidade com evidências. Se inviável, registrar bloqueio e alternativas sem prometer sucesso nem apagar a baseline.

### 8C — Integração e aceite web

- [ ] Integrar incrementalmente menus, seleção, garagem, corrida, combate, progressão, configuração e persistência autorizadas; testar reload, foco, redimensionamento e restrições do navegador.
- [ ] Validar em Chrome/Edge e outros navegadores/dispositivos somente conforme escopo aprovado; definir metas de desempenho a partir das medições e requisitos acordados, não de números inventados.
- [ ] Revisar distribuição, licenças e avisos do código derivado, bibliotecas e todos os assets efetivamente empacotados. Excluir/substituir materiais sem direitos demonstrados antes de distribuição.
- [ ] Produzir build local reproduzível e instruções de execução. Publicação, hospedagem, multiplayer e deploy exigem autorização separada.

**Critérios de aceite:** versão web local jogável, não apenas compilada; ciclo principal aprovado funcional, estado persistido e recuperável, desempenho/compatibilidade medidos conforme critérios acordados, regressões relevantes verificadas e baseline Windows preservada. Distribuição pública depende adicionalmente de direitos e aprovação explícita. Não considerar o porte concluído se houver apenas protótipo ou bloqueio de viabilidade.

**Riscos/dependências:** APIs específicas do Windows, compatibilidade de shaders e formatos, substituição da física, licenciamento de runtime e conteúdo, performance, segurança e persistência web. O custo e a viabilidade técnica ainda não estão confirmados.

## 11. Regras transversais e critérios de passagem

- O `AGENTS.md` define boas práticas, escopo, segurança, preservação, aprovações e testes proporcionais. Em conflito, registrar a divergência e obter decisão; não alterar os documentos para justificar trabalho fora do escopo.
- Uma etapa pode conter sub-tarefas autorizadas separadamente. Não iniciar a próxima etapa automaticamente, mesmo que todos os itens anteriores estejam marcados.
- Antes de alterações relevantes, confirmar workspace, estado Git e plano de recuperação. Não tocar nos projetos de referência nem modificar remotos, credenciais ou configuração global.
- Manter a baseline jogável e saves protegidos. Não introduzir mocks como funcionamento real, testes fictícios, refatorações desnecessárias ou instalação de ferramentas por rotina.
- Aplicar níveis de teste do `AGENTS.md`: documentação não exige build; UI exige evidência visual quando útil; código C++ requer validação incremental apropriada; física, campanha e saves exigem regressões focadas; porte/release demanda cobertura proporcional ao risco.
- Código e assets têm licenças distintas. Confirmar licença do checkout; a distribuição gratuita do Motor Rock não prova liberdade de redistribuição. Validar recursos específicos antes de uso em artefatos públicos. Não publicar automaticamente `Data`, downloads, dependências, saves ou binários.
- Sem commit, push, merge, release, deploy ou publicação por simples autorização de desenvolvimento. Cada operação externa exige autorização específica.
- Decisões pendentes (arquitetura web, detalhes visuais, licenças, metas de desempenho e eventuais substituições de backend) não são decisões aprovadas pelo simples fato de constarem neste documento.

## 12. Continuidade e registro de evidências

A Normandy deve atualizar somente os itens afetados e registrar, após tarefa autorizada, a data, etapa, status, alterações, evidência real, limitações, preservação e próximo passo. Usar links ou caminhos locais quando existirem, sem inventar IDs ou logs. Não repetir verificações já aprovadas sem mudança relevante. Ao reabrir uma sessão, consultar `AGENTS.md`, este roadmap e o estado real do workspace; retomar do último ponto aceito.

| Data | Etapa | Registro | Evidência / origem |
| --- | --- | --- | --- |
| 28/11/2026 | 1 | Base original compilada e validada como jogável | Saídas PowerShell e confirmação manual do proprietário |
| 28/11/2026 | 2 | Clone, dependências e binários copiados; abertura do V2 confirmada | Saídas PowerShell e confirmação manual do proprietário |
| 28/11/2026 | 2 | Diretrizes e roadmap preparados inicialmente no chat; depois instalados na raiz e lidos pela Normandy | `AGENTS.md` e `ROADMAP.md` presentes no workspace e lidos nesta tarefa |
| 28/11/2026 | 2 | Gameplay original do Motor Rock mantido; etapa 7 redefinida como consolidação visual e validação de preservação | Decisão explícita do proprietário no chat |
| 28/11/2026 | 2 | README atualizado com arquitetura, pré-requisitos e comandos; a primeira tentativa de build ficou bloqueada pela ausência do toolchain, impedimento resolvido manualmente depois pelo proprietário | Análise anterior de `README.md`/CMake; resolução manual e build bem-sucedido registrados na linha seguinte |
| 28/11/2026 | 2 | Proprietário informou que o preset MSVC x86/PhysX 2.8.3 compilou 134 passos e que o novo executável abriu; etapa 2 aceita para avanço | Relato explícito do proprietário nesta conversa; Normandy não repetiu build nem execução |
| 28/11/2026 | 3 | Análise inicial de splash/menu substituída por plano ampliado tela por tela: opções nativas, single-player, multiplayer, perfis, dificuldade, autores, configuração inicial e modais; implementação aguarda aprovação | Direção explícita do proprietário; revisão estática dos scenes/assets V1 e `GameMode.cpp`, `Menu.cpp`, `MainMenu2.cpp`, `OptionsMenu.cpp`, `FinalMenu.cpp`, `RaceMenu2.cpp` e `World.cpp` no V2 |

### Modelo de registro por tarefa futura

- Data / etapa / sub-tarefa autorizada:
- Status e critérios de aceite atendidos ou pendentes:
- Implementado (arquivos/decisões):
- Validado (comando, revisão, resultado e evidência):
- Não validado / bloqueios / riscos:
- Preservação (baseline, saves, Git e projetos originais):
- Commit / push / publicação: sim ou não, com autorização correspondente:
- Próxima ação e aceite necessário:

**Próxima ação:** aguardar aprovação do plano tela por tela e confirmação de procedência/licença dos artworks do V1 antes de qualquer cópia/integração. Após aprovação, substituir a aparência do fluxo inicial descrito neste plano pelos widgets/estados nativos do V2, preservando todos os callbacks e regras originais. Não iniciar a etapa 4.
