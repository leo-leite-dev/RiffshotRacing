# RIFFSHOT RACING V2 — Roadmap de desenvolvimento

> Documento de planejamento para o proprietário e a Normandy. Complementa o `AGENTS.md` da raiz do V2, sem autorizar implementação, instalação, commit, push, publicação ou avanço automático. A autorização de cada tarefa e o aceite de cada etapa pertencem ao proprietário.

## 1. Objetivo e estratégia

Construir o RIFFSHOT RACING V2, um jogo de corrida arcade 3D com combate veicular, progressão e identidade visual própria, aproveitando o Motor Rock como base funcional e o RIFFSHOT RACING V1 como referência de identidade visual e fluxo de interface. O objetivo final é uma versão jogável no navegador; o executável Windows é a baseline de desenvolvimento atual.

**Decisão do proprietário (28/11/2026):** manter o gameplay original do Motor Rock, sem importar a física, dirigibilidade, controles, câmeras de corrida, IA, combate, armas ou regras de jogo do V1. **Atualização do proprietário (30/11/2026):** a proposta anterior de atributos/bônus personalizados do V1 está descartada. Restaurar para os sete substitutos as legendas e valores originais dos gamers Motor Rock; para Cyber Dragon e Drax Maré, usar somente as categorias nativas velocidade, dano e armadura. O teste de código confirmou que esses bônus são informativos e não afetam a simulação; não criar mecânicas novas sem aprovação separada.

**Estratégia:** adaptar a identidade visual e o fluxo de interface de maneira incremental, conectando as telas aos sistemas nativos do Motor Rock. Preservar também veículos, pistas, garagem, economia, melhorias, campanha, desbloqueios e saves como sistemas funcionais originais. A exceção de atributos de piloto da etapa 4 não autoriza alterações à física global, balanceamento de veículos, armas, IA ou regras de corrida; outras mudanças de gameplay precisam de aprovação específica e validação contra a baseline. A arquitetura web ainda será decidida com evidências.

| Projeto | Caminho | Regra |
| --- | --- | --- |
| RIFFSHOT RACING V2 | `D:\Projetos\Games\RIFFSHOT-RACING-V2` | Único projeto ativo, com escrita no escopo autorizado. |
| Motor Rock | `D:\Projetos\Games\Motor-Rock` | Baseline original preservada; somente leitura. |
| RIFFSHOT RACING V1 | `D:\Projetos\Games\rock-n-racing-ia-develop` | Referência visual e de navegação; somente leitura. |

## 2. Painel de progresso

Atualizado em 30/11/2026. **Etapa 3/8 — apresentação do menu principal aprovada visualmente pelo proprietário; validação funcional/submenus ainda pendente. Etapa 4/8 — mapping 7→9 confirmado; 4.2 restaura os bônus nativos Motor Rock como dados informativos; 4.3 mantém pendências de persistência/migração, loadouts, rede e achievements alocadas a 4.6/4.7. Na revisão 4.4, o atlas foi normalizado por alpha visível; DRAK MARÉ mantém o K cromado original e Rox Z-7 não inclui sobra alfa da placa vizinha. Todos os nomes compartilham altura, caixa máxima, centro e baseline. Build incremental concluído; nove capturas anteriores e cinco capturas reais atuais permanecem em `screenshot/`. Confirmar/Voltar e aceite ainda pendentes. Nenhuma mecânica nova foi criada; a esfera 3D da 4.5 não foi iniciada. Etapa 5/8 não iniciada.**

| Etapa | Objetivo | Status |
| --- | --- | --- |
| 1 | Obter e validar o Motor Rock original | Concluída — validação manual do proprietário |
| 2 | Preparar o projeto independente V2 | Concluída para avanço — aceite do proprietário; ressalvas documentadas |
| 3 | Adaptar o menu inicial à nova referência visual, preservando o fluxo nativo | Em andamento — visual do menu principal aprovado; navegação/submenus pendentes |
| 4 | Substituir integralmente a seleção de personagens Motor Rock pela do V1 e integrar personagens/origens ao jogo | 4.1 diagnóstico concluído; mapping 7→9 confirmado; bônus Motor Rock nativos restaurados como informativos; 4.3 com pendências alocadas a 4.6/4.7; 4.4 em andamento, build incremental e capturas dos nove pilotos concluídas; confirmar/voltar, regressão funcional completa e aceite pendentes; 4.5–4.7 pendentes |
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

## 5. Etapa 3/8 — Adaptar a apresentação do menu inicial

**Status:** em andamento — build/captura do menu principal concluídos e visual aprovado pelo proprietário em 28/11/2026; navegação em submenus e regressão funcional pendentes.

**Objetivo:** aplicar a referência `References/Menu de Corrida Rock Neon.png` no menu inicial, mantendo a arte original sem as linhas desenhadas na referência e reconstruindo opções/linhas como widgets nativos dinâmicos. Não utilizar a intro do V1 nem logos originais do Motor Rock.

- [x] Confirmar o contrato nativo atual do menu: jogo individual, multijogador, opções, autores/créditos e saída; manter os callbacks, traduções, gates nativos, perfis e fluxos de rede.
- [x] Preparar cópia tratada da arte em `assets/ui/main-menu-rock-neon.png`; a referência do proprietário fica em `/References/`, ignorada pelo Git.
- [x] Remover da sequência visual inicial o splash/intro RIFFSHOT e o carregamento/exibição das logos Motor Rock, preservando a inicialização do jogo e a entrada no menu nativo.
- [x] Usar um único fundo persistente na raiz do menu; posicionar linhas e botões conforme a lista atual, ocultando os itens do estado anterior ao navegar.
- [x] Compilar incrementalmente o alvo `RRR3d` no preset x86/PhysX 2.8.3; cópias do executável e DLL anteriores guardadas em `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage3-baseline`.
- [x] Executar com working directory `bin/Release`; o menu principal abriu usando o PNG versionado localmente, sem splash/logos Motor Rock na tela principal. O carregador exigiu caminho relativo através de `Data\`; corrigido e validado em execução.
- [x] Produzir captura real do menu principal em `screenshots/stage3-menu-after-back-click.png`; recorte, artwork, texto e cinco opções/linhas foram revisados nessa captura.
- [x] O proprietário aprovou visualmente o menu principal na conversa de 28/11/2026; esse aceite visual não substitui os testes funcionais ainda pendentes.
- [ ] Validar navegação/retorno em submenus e estados de opções/créditos, e obter captura real de pelo menos um submenu; essa verificação funcional/visual permanece pendente.
- [ ] Confirmar que o fluxo nativo de início de partida, créditos, opções e saída permanece alcançável; não modificar gameplay, saves nem regras.

**Direção visual autorizada:** usar exclusivamente a referência visual fornecida pelo proprietário para este menu. O asset versionável conserva a composição original e remove as linhas horizontais estáticas do painel esquerdo; as linhas e opções são desenhadas em runtime por widgets DirectX 9. Durante a navegação, o fundo não troca; apenas as opções e linhas pertencentes ao estado ativo são mostradas.

**Limites:** manter o menu e submenus nativos do Motor Rock, incluindo textos localizados, callbacks, créditos, configurações, rede, perfis e saída. Nenhuma tela de seleção de personagens será implementada ou redesenhada nesta tarefa. Garagem, campanha, corrida, física, IA, controles, armas, saves e gameplay permanecem fora do escopo.

**Asset/licença:** a imagem de referência foi fornecida localmente pelo proprietário. A procedência e licença para redistribuição pública não foram confirmadas; o asset preparado é versionável no projeto, mas publicação/distribuição continua sujeita à confirmação de direitos aplicáveis.

**Critérios de aceite:** fundo visualmente fiel sem linhas estáticas; linhas e opções dinâmicas somente para o estado ativo; menu inicia sem intro/logos Motor Rock; navegação nativa funcional; créditos e demais funcionalidades originais acessíveis; build incremental e evidências de capturas reais; aceite visual do proprietário. Não avançar à etapa 4 automaticamente.

**Riscos/dependências:** proporção/corte do PNG em resoluções distintas, caminho relativo do asset no diretório de execução, carregamento dos recursos legados e validação de runtime. A compilação isolada não comprova a navegação nem a integridade visual.

## 6. Etapa 4/8 — Substituir a seleção de personagens e integrar as origens

**Status:** diagnóstico registrado na subetapa 4.1; na 4.2 o proprietário confirmou o mapping dos sete IDs existentes para sete pilotos V1 e Cyber Dragon/Drax Maré como adições. A tabela de atributos/efeitos reais abaixo continua sendo uma proposta submetida para aprovação. A subetapa 4.3 foi autorizada separadamente; catálogo runtime e corrida com nomes de IA foram observados, mas validação ampla de persistência/migração, loadouts, rede e achievements permanece pendente e, por decisão do proprietário, será tratada nas subetapas 4.6/4.7. O proprietário autorizou a execução da 4.4 sem aguardar esses testes amplos. A interface está implementada e compilou; esta revisão removeu o preview temporário do carro e moveu a arte do planeta para uma viewport 3D com superfície plana. A tela de seleção e Confirmar/Voltar ainda não foram validados nesta revisão; aceite pendente. A etapa 4.5 (malha esférica real/UV) ainda não foi iniciada.

#### Etapa 4.1 — diagnóstico e proposta de integração

**Conclusão desta subetapa:** inventários, dependências, lacunas e uma proposta de compatibilidade estão registrados neste documento. Esta tarefa não alterou catálogo, saves, executáveis ou código dos projetos.

### Direção aprovada pelo proprietário

Substituir integralmente a tela e o sistema de seleção de personagens Motor Rock pelo elenco de **nove pilotos** e pela lógica/composição geral da tela de seleção do RIFFSHOT RACING V1. A escolha deverá identificar um piloto real no V2 e continuar pelos fluxos nativos de corrida, IA, campanha, rede, save/load e progresso. Não manter a seleção antiga como tela alternativa. A apresentação “Origem” deverá mostrar um **planeta 3D pequeno dentro do próprio quadro de origem**, correspondente ao piloto escolhido e fiel, tanto quanto tecnicamente viável, à miniatura 2D do V1; não ampliar o planeta 3D central atual para ocupar esse quadro.

São requisitos da implementação autorizada em uma tarefa futura: substituir os personagens selecionáveis atuais; completar o elenco até os nove pilotos do V1; preservar atributos existentes somente quando houver correspondência comprovada; criar atributos equilibrados e efetivos para personagens adicionais; integrar identidade, retrato, lore, origem, bônus, seleção, IA, campanha e persistência. Esta aprovação **não** autoriza copiar a física, as regras de corrida, controles, IA, especiais ou balanceamento global do V1, nem implementar agora.

### Diagnóstico do V2

O contrato de seleção chama o personagem de *gamer* e guarda a identidade no `Player::gamerId`, não em um perfil de piloto autônomo.

| Fonte observada | Elenco/estrutura | Consequência |
| --- | --- | --- |
| Fallback C++ em `src/Rock3dGame/source/game/Race.cpp` (`Tournament::LoadGamers`) | Um gamer de origem Earth e personagem Tyler, retrato `GUI\Chars\tyler.png`, ID `Race::cHuman` (0). | É o catálogo criado somente quando `tournamet.xml` não pode ser carregado. Não descreve sozinho o catálogo que existe no diretório de execução atual. |
| `bin/Release/tournamet.xml` local, lido primeiro por `Tournament::LoadLib()` | Sete escolhas: IDs 4 Snake, 5 Tarquin, 6 Garry, 7 Kristoph, 8 Violet, 9 Viper e 10 Tyler. Cada registro mantém nome, `bonus` localizado, retrato e dados de origem/planeta. | É o catálogo usado pelo V2 nesta cópia enquanto esse XML existir. O arquivo fica em `bin/`, ignorado pelo Git e preservado como dado local; não foi alterado. |
| Dados de rivais do mesmo `tournamet.xml` | Seis mundos serializados, cinco `PlayerData` de adversários por mundo. Há oito identidades nomeadas no elenco de rivais (Mardock, Rip, Shred, Stinkle, K-Jin, Butcher, Gank e Viper) e dois slots genéricos `Comp4`/`Comp5`; as identidades se repetem entre mundos. | São pilotos/oponentes de campanha com carros, slots e progressão por planeta/passagem. Não são mais escolhas disponíveis no quadro de gamers. |
| Fallback C++ em `Tournament::LoadPlanets()` | Cinco mundos; o código define três registros de adversários por mundo: Tarquin, Rip e Snake. | Diverge dos seis mundos e cinco `PlayerData` por mundo serializados em `bin/Release/tournamet.xml`; a migração deverá tratar ambos os caminhos, sem sobrescrever catálogo ou progresso existente. |
| `ResourceManager::LoadGUI()` | Pré-carrega 14 imagens de retrato: Butcher, Gank, Gerry, K-Jin, Kristoph, Mardock, Rip, Shred, Snake, Stinkle, Tarquin, Tyler, Violet e Viper. | A presença de 14 arquivos comprova recursos disponíveis localmente, não 14 escolhas funcionais. Há aliases/diferenças de escrita como Garry/Gerry, K-Jin/Kjin, Violet/Violetta e Tarquin/Tarquinn entre IDs, nomes, localização e arquivos. |

No XML runtime, cada escolha guarda ainda planeta de apresentação (nome, informação, `planet.r3d` e textura), retrato, bônus traduzido e um inteiro de identidade. A lista observada é:

| GamerId | Nome / informação localizada | Retrato | Origem visual serializada | Bônus exibido |
| ---: | --- | --- | --- | --- |
| 4 | Snake / `scSnakeInfo` | `snake.png` | Snake / `snakePlanet.dds` | +1 velocidade, +1 armadura |
| 5 | Tarquin / `scTarquinInfo` | `tarquin.png` | Tarquin / `tarquinnPlanet.dds` | +1 velocidade, +1 dano |
| 6 | Garry / `scGarryInfo` | `gerry.png` | Garry / `earth.dds` | +2 armadura |
| 7 | Kristoph / `svKristophInfo` | `kristoph.png` | Kristoph / `christophPlanet.dds` | +2 dano |
| 8 | Violet / `scVioletInfo` | `violet.png` | Violet / `violetPlanet.dds` | +2 velocidade |
| 9 | Viper / `scViperInfo` | `viper.png` | Viper / `viperPlanet.dds` | +1 dano, +1 armadura, +1 velocidade |
| 10 | Tyler / `svTylerInfo` | `tyler.png` | Tyler / `garryPlanet.dds` | +1 dano, +1 armadura |

Os IDs 4–10 são os registros no XML local; a tabela de fallback C++ não define esses mesmos dados. Os bônus acima vêm de StringValues em `Data/portuguese.txt`; o campo `Planet::PlayerData::bonus` é persistido e apresentado como texto, sem uso numérico localizado na física ou cálculo de atributos. A seleção dos registros ainda é filtrada por `AchievmentModel::CheckGamerId()`. Como o V1 apresenta nove cards sem estado bloqueado, a proposta é oferecer os nove pilotos V1 sem esse gate de disponibilidade, preservando/conservando o histórico de achievements sem concedê-los, apagá-los ou resetá-los.

**Tela e seleção atuais:** `GamersFrame` em `RaceMenu2.cpp` é aberto depois de iniciar um jogo sem perfil e em conexões sem carro; para perfis carregados a sequência pula essa escolha. O quadro percorre `Tournament::GetGamers()`, filtra com `AchievmentModel::CheckGamerId`, apresenta planeta 3D, nome/informação, retrato do personagem e texto de bônus; confirmar chama `Menu::SetGamerId()` e segue para a garagem existente. A tela não deve ser mantida após a substituição, mas esse ponto de entrada/saída precisa continuar funcional.

**Contratos e dependências encontrados:**

- `Planet::PlayerData` contém `id`, `name`, `bonus`, `photo`, `maxPass`, carros e slots. Na escolha do gamer, `bonus` é serializado/localizado e exibido por `GamersFrame`; nas referências encontradas, não é uma regra numérica de gameplay. `Player::GetName()`/`GetPhoto()` resolvem a identidade por `Tournament::GetPlayerData(gamerId)`.
- `Race::SnProfile::SavePlayer/LoadPlayer` persiste `gamerId` numericamente no XML do perfil. `NetPlayer` envia/valida o mesmo ID em RPC; `CheckGamerId()` impede duplicação entre clientes. `Race::StartRace()` reutiliza IDs para atribuição dos rivais de IA. `AchievmentModel` também guarda e testa gamer IDs, com conteúdo específico de Viper.
- Carros, equipamentos, cargas, posições de piloto/IA e progressão pertencem aos dados nativos de jogadores/planetas. O plano mantém os IDs das vagas de IA 1–5, o número de competidores, a seleção de carros/slots e as regras de campanha; identidade visual/piloto e origem precisam ser ligados sem substituir esses contratos.
- O fallback C++ usa `cHuman = 0`; o XML local usa IDs 4–10 para as escolhas e 1–5 para os rivais. `gamerId` não é um `PilotId` V1 nem há um mapa versionado entre eles. Alterar/reutilizar IDs sem migração afetaria perfil, rede, achievements e atribuição dos bots.
- Não foi encontrada uma tabela de atributos efetivos por personagem no contrato V2. As propriedades atuais de veículos/slots e as cargas de rivais são dados de gameplay reais; o campo texto `bonus` não é seu substituto.

### Inventário V1: elenco funcional e dados

`src/data/characters.ts` tem nove IDs canônicos, e `src/data/pilotos/*.json` contém nome, título, resumo, lore, origem, retratos/ícones, `stats`, especialidades, dois bônus `+1` e IDs de habilidades especiais (*ultimates*). Os valores de `stats` abaixo seguem a ordem **velocidade/aceleração/controle/resistência/agressividade**. Cada perfil V1 soma 30 pontos numa escala de design 1–10; os dois campos em “Bônus” são separados dessas notas.

| Piloto V1 | Origem e título | Lore/resumo do perfil | Notas e especialidades V1 | Bônus V1; habilidade referenciada |
| --- | --- | --- | --- | --- |
| Axel Ryder | Voltaris; **O Astro das Pistas** | Cresceu entre motores e oficinas clandestinas; transformou sucata em carro e corre contra campeões e impérios. | 6/6/6/6/6; velocidade e controle | velocidade +1, disparos +1; `axel-double-shot` |
| Neon Kira | Nyra-7; **A Rainha do Neon** | Rebelde dos distritos neon; invadiu uma transmissão oficial e venceu o favorito. | 9/8/5/4/4; velocidade e aceleração | aceleração +1, óleo +1; `neon-kira-hack-stop` |
| Brok Thorn | Thorgar; **O Rei da Sucata** | Minerador guerreiro que constrói máquinas pesadas para recuperar a honra de sua colônia. | 6/5/4/6/9; aceleração e agressividade | blindagem +1, suspensão +1; `brok-thorn-freeze` |
| Leonard Lyon | Kaelith; **O Rei da Selva** | Predador calculista de um mundo selvagem; trata curvas como perseguições. | 4/3/5/10/8; resistência e agressividade | controle +1, pneus +1; `leonard-lyon-defensive-leap` |
| Rox Z-7 | Solkar; **O Velocista Cyberpunk** | Sobreviveu a um acidente de testes; voltou com reflexos cibernéticos e tecnologia desconhecida. | 5/6/9/6/4; controle e resistência | velocidade +1, aceleração +1; `rox-z7-forced-acceleration` |
| Vyra Noctis | Noctis Prime; **A Diva Galáctica** | Engenheira que abandonou a pesquisa militar para usar as pistas como laboratório. | 6/10/7/3/4; aceleração e controle | controle +1, bombas +1; `vyra-noctis-position-swap` |
| Dagger Raven | Eclipsis; **O Cavaleiro da Noite** | Ex-escolta traído, vive sob identidade misteriosa enquanto procura os responsáveis pela conspiração. | 5/5/6/6/8; agressividade e resistência | disparos +1, óleo +1; `dagger-raven-bat-lift` |
| Cyber Dragon | Drakoryn; **A Lenda Cibernética** | Piloto blindado de origem incerta, associado a tecnologia além do conhecido. | 7/6/7/5/5; velocidade e controle | blindagem +1, bombas +1; `cyber-dragon-fire-mark` |
| Drax Maré | Tidaris; **O Rei das Correntes** | Piloto de plataformas marítimas, acostumado a oceanos e tempestades. | 5/6/5/8/6; resistência e agressividade | pneus +1, suspensão +1; `drax-mare-spin-shot`, `drax-mare-water-shield` |

**Origens V1:** `src/data/originPlanets.ts` relaciona cada personagem a um destes nove IDs e disponibiliza texto de mundo, arte circular, emblema opcional e, em alguns casos, prévia de pista: **Voltaris** (megafábricas, fornalhas, lava e cânions industriais); **Nyra-7** (montanhas violetas e fendas de energia; lore também cita metrópole neon); **Thorgar** (mineração, picos gelados e ventos extremos); **Kaelith** (florestas, desertos minerais e rios/oceanos); **Solkar** (tempestades elétricas azuis e fendas energéticas); **Noctis Prime** (montanhas violetas, tempestades e vórtice); **Eclipsis** (cinzas, planícies negras, crateras e lava); **Drakoryn** (cidades fortificadas e tempestades de plasma); **Tidaris** (oceanos, arquipélagos, costas e correntes).

**Composição visual V1:** a seleção usa nove cards em grade 3×3, um painel detalhado com retrato de corpo inteiro, nome/título/lore, origem, bônus e prévia de pista, além das abas Piloto/Veículo e ações Voltar/Confirmar. Mouse e teclado suportam seleção; setas percorrem a grade, Enter confirma, Escape volta e P/V alternam o painel. Selecionar/confirmar atualiza `pilotId` no serviço `Championship` e encaminha para o fluxo de veículos. O estado aceita apenas IDs da lista V1 e possui alias legados para IDs históricos. A etapa 4 deve conservar a confirmação como identidade real no V2, mas continuar à garagem nativa, sem importar a garagem/regras web. O layout e os estados serão portados para widgets C++/DirectX 9; Phaser/Vite e código web não entram no executável.

### Correspondência e lacunas

Não foi encontrada correspondência direta por identidade/nome entre os sete gamers do XML V2 (`Snake`, `Tarquin`, `Garry`, `Kristoph`, `Violet`, `Viper`, `Tyler`) e os nove IDs V1. Viper é também uma identidade usada como rival e em achievement, mas não coincide com nenhum piloto V1. As semelhanças lexicais (por exemplo, Violet/Vyra) não comprovam equivalência de personagem. Logo, **nenhum atributo efetivo pode ser declarado correspondência direta por enquanto**; não faremos associação automática de identidades.

| GamerId legado V2 | Nome / bônus textual Motor Rock (não mecânico) | Piloto V1 proposto | Critério da proposta; não equivale a identidade direta |
| ---: | --- | --- | --- |
| 0 (fallback) / 10 (XML local) | Tyler; dano +1, armadura +1 | Axel Ryder | Protagonista/underdog de corrida como apresentação; preservar os dois aliases para carregar saves. |
| 4 | Snake; velocidade +1, armadura +1 | Rox Z-7 | Ambos associados à obsessão por velocidade/circuitos. |
| 5 | Tarquin; velocidade +1, dano +1 | Leonard Lyon | Ex-estrela de campeonatos para rival calculista que persegue o título; associação narrativa, não factual. |
| 6 | Garry; armadura +2 | Brok Thorn | Perfil de origem selvagem e resistência/armadura aproximam a apresentação. |
| 7 | Kristoph; dano +2 | Neon Kira | Trapaça/oportunismo para uma piloto hacker e provocadora. |
| 8 | Violet; velocidade +2 | Vyra Noctis | A associação usa o papel de piloto feminina; nomes, lore e atributos não correspondem diretamente. |
| 9 | Viper; dano +1, armadura +1, velocidade +1 | Dagger Raven | Persona das sombras para o cavaleiro noturno/identidade misteriosa. |
| Novo GamerId 11, provisório | Sem seleção V2 correspondente | Cyber Dragon | Primeiro piloto adicional, com seu perfil V1 próprio: notas 7/6/7/5/5, blindagem +1 e bombas +1. |
| Novo GamerId 12, provisório | Sem seleção V2 correspondente | Drax Maré | Segundo piloto adicional, com seu perfil V1 próprio: notas 5/6/5/8/6, pneus +1 e suspensão +1. |
| IDs de rivais 1–5 por planeta | Mardock, Rip, Shred, Stinkle, K-Jin, Butcher, Gank, Viper e `Comp4`/`Comp5` | Usar os nove IDs V1 nos cinco slots de IA existentes ao longo da campanha | Manter IDs de slots, número de oponentes, carros, peças, cargas, dificuldade e progressão. Na implementação, gerar a tabela planeta×slot→`pilotId`; não preservar nomes Motor Rock como uma seleção paralela. |

O proprietário confirmou usar este **mapping de produto** na solicitação da etapa 4.2. As associações são baseadas em papel narrativo/arquetípico, não em equivalência literal ou de atributos. Os bônus legados da tabela são apenas legendas no V2 e não fornecem efeitos a preservar. Nenhuma associação foi escrita nos dados e a implementação/migração ainda não foi autorizada.

### Etapa 4.2 — bônus nativos Motor Rock (decisão atualizada em 30/11/2026)

A proposta anterior de transportar ratings, especialidades e bônus V1 para a física foi **descartada**. O catálogo usa exclusivamente as três legendas encontradas nos sete gamers originais: velocidade, dano e armadura. A correspondência de produto permanece a aprovada na etapa 4.2; os valores abaixo são exibidos, não modificadores de corrida.

| Piloto V1 | GamerId legado / substituído | Bônus Motor Rock a exibir |
| --- | --- | --- |
| Axel Ryder | Tyler (0/10) | dano +1; armadura +1 |
| Rox Z-7 | Snake (4) | velocidade +1; armadura +1 |
| Leonard Lyon | Tarquin (5) | velocidade +1; dano +1 |
| Brok Thorn | Garry (6) | armadura +2 |
| Neon Kira | Kristoph (7) | dano +2 |
| Vyra Noctis | Violet (8) | velocidade +2 |
| Dagger Raven | Viper (9) | dano +1; armadura +1; velocidade +1 |
| Cyber Dragon | novo ID 11 | dano +1; armadura +1 |
| Drax Maré | novo ID 12 | velocidade +1; armadura +1 |

Cyber Dragon e Drax Maré recebem dois bônus `+1` de categorias nativas. Somados aos sete perfis herdados, os valores ficam equilibrados entre as categorias (dano 6, armadura 7, velocidade 6 pontos). A interface reserva até três linhas para o caso de Dagger Raven; valores e linhas excedentes permanecem vazios. Não importar `acceleration`, `control`, `endurance`, `aggression`, pneus, suspensão, cargas de armas ou `ultimateIds` do V1.

**Resultado da investigação/teste de fluxo (30/11/2026):** `Planet::PlayerData::bonus` é lido e escrito no XML e preenchido a partir do catálogo; não há leitura desse campo pelos sistemas de corrida. Os `PilotProfile::bonuses` são usados para compor a exibição, não são consultados por `GameCar`, `MobilityItem`, `ArmorItem`, armas ou PhysX. Velocidade efetiva, torque, resistência e dano continuam vindo dos carros, peças, slots e regras originais Motor Rock. Portanto, os valores restaurados são informativos; nenhuma mecânica nova foi implementada. Uma eventual aplicação mecânica exigirá autorização, contrato definido e teste A/B de gameplay separado.

Com o catálogo runtime local de sete escolhas, faltam **dois** registros para completar nove pilotos; a proposta reserva os IDs provisórios 11 e 12 para Cyber Dragon e Drax Maré. Se o V2 for instalado sem `tournamet.xml` e usar o fallback C++ de um gamer, faltam **oito**. Isto torna necessário um catálogo V1 versionado e um processo explícito para adicionar os IDs, sem depender de editar manualmente um arquivo XML existente em `bin/Release`. Os 14 retratos carregados no V2 não reduzem essa lacuna: há retratos sem escolha funcional e dois slots genéricos no catálogo runtime.

### Estratégia de substituição e atributos

1. Criar um catálogo de domínio para nove perfis V1 com IDs estáveis, nome/localização, resumo/lore, retrato, origem, atributos e bônus. Separar esses perfis de `Tournament::Planet`: a classe atual agrega progressão, pistas, clima, carros, peças, preço e estado de campanha; origem visual de piloto não é planeta de campeonato.
2. Manter um mapeamento explícito entre cada `pilotId` V1 e um `gamerId` estável aceito por `Player`, `Tournament::GetPlayerData`, achievements e rede. Preservar o ID 0 de perfis criados pelo fallback, os IDs runtime 4–10 e os IDs de IA/campeonato 1–5; evitar reciclar IDs sem migração. Reservar novos IDs para os dois pilotos adicionais somente após aprovação do mapa de compatibilidade.
3. Substituir o `GamersFrame`/seletor atual como tela da escolha humana pelo layout V1, mas conservar o mesmo contrato de confirmação: aplicar identidade ao jogador antes da garagem, refletir nome/retrato no `Player`, e manter encaminhamentos de novo perfil, skirmish e conexão sem alterar número de competidores ou modos.
4. Em campanha, manter os cinco slots de rivais por planeta, os IDs de IA, os carros, os slots/charges por passagem e o progresso. Associar os novos registros de identidade aos pontos de consumo existentes; não copiar caminhos de IA, dificuldade ou dinâmica de corrida do V1. A tela V1 não bloqueia nenhum dos nove cards: a seleção nova deve apresentar os nove como opções, desacoplando apenas o filtro legado `CheckGamerId` da disponibilidade do piloto, sem conceder, apagar ou reiniciar achievements.
5. Importar retratos, nomes e origens para a apresentação, preservando a correspondência de produto aprovada. Exibir os bônus nativos da tabela da etapa 4.2 como informação; não importar ratings/especialidades/`ultimateIds` do V1 e não reinterpretar os bônus textuais como estatísticas físicas. Qualquer proposta futura de aplicar bônus ao gameplay exige aprovação separada e teste controlado.
6. Habilidades V1 identificadas pelos `ultimateIds` ficam fora do porte de efeitos até decisão explícita: não criar poderes novos de combate só por constarem no JSON. Podem permanecer como referência narrativa/metadado se os direitos permitirem.

### Atributos e bônus realmente ligados ao gameplay

No V2, o campo do gamer `Planet::PlayerData::bonus` só é serializado/carregado e mostrado como texto no `GamersFrame`; não encontrei cálculo de corrida que consuma esse campo. Os bônus localizados dos sete gamers (velocidade, dano, armadura) não alteram a simulação por si mesmos. Já os `cars`/`slots` associados a `PlayerData` dos rivais são funcionais: `Planet::StartPass()` limpa e atribui carro, peças e cargas para cada jogador conforme mundo e passagem. Essas configurações de campanha são baseline real e serão preservadas.

Os atributos mecânicos reais vivem nos recursos Motor Rock: `MobilityItem::CarFunc` (motor/torque e curvas longitudinal/lateral de pneus), `ArmorItem::CalcLife`, `WeaponItem` (dano/cargas) e os valores de roda/suspensão aplicados ao PhysX em `DataBase`/`GameCar`. `Garage::GetSpeedSkill/GetArmorSkill/GetDamageSkill` produz indicadores da UI a partir dos itens equipados; não é um sistema de bônus de personagem. O código atual não tem um modificador de piloto per-Player que possa receber diretamente `+1` do V1.

| Campo/bônus V1 | Destino Motor Rock proposto | Restrição de integração |
| --- | --- | --- |
| `speed`, `acceleration` | Modificador por piloto na mobilidade do carro (motor/torque e limite operacional), ligado ao Player/AI ativo | Não alterar `Car`/`MapObjRec` compartilhado nem tratar o indicador `GetSpeedSkill()` como física. Calibrar antes da implementação. |
| `control`, `tires` | Modificador por piloto de esterço/curva lateral e parâmetros longitudinais/laterais de roda | As curvas de pneus entram na física do carro; não editar `WheelItem` compartilhado nem reutilizar diretamente a matemática V1. |
| `armor` | Ajuste controlado da vida aplicada pelo slot `ArmorItem` do Player/AI | Preservar valores de base/upgrade e limitar o bônus individual para não alterar balanceamento global. |
| `shotCount`, `bombCount`, `oilSlickCount` | Cargas iniciais dos slots `WeaponItem`/mina/óleo correspondentes | Só aplicar quando o carro e o slot nativo suportarem o item; não inventar armas/slots nem ignorar limites de carga. |
| `suspension` | Possível modificador per-player de mola, amortecimento ou curso de roda | Atua diretamente em `NxWheelShape`/PhysX; alto risco de dirigibilidade. É o primeiro bônus a exigir prova isolada e regressão dinâmica específica antes de confirmar o mapeamento. |
| Notas `endurance`/`aggression` e especialidades | Manter no perfil/lore até existir contrato Motor Rock demonstrado | Não converter em resistência de carro, agressividade de IA ou fórmula de handling por inferência. |

**Distribuição atual:** o catálogo preserva os bônus originais dos sete gamers pela tabela da etapa 4.2; Cyber Dragon e Drax Maré recebem pares nativos `+1` balanceados. Não existem ratings personalizados, alterações de parâmetros por piloto ou efeitos de `ultimate`. Preservar todos os carros, slots/cargas, configurações de dificuldade, adversários e regras de corrida originais.

**Save/load, rede e achievements:** o perfil Motor Rock grava `gamerId` como inteiro em `Profile\\*.xml`; `tournamet.xml` contém o catálogo de gamers e rivais; RPCs replicam/validam `gamerId`; achievements referenciam IDs específicos. Em particular, `AchievmentModel::cViper` resolve o ID antigo de Viper; o mapping proposto GamerId 9→Dagger precisa preservar essa identidade via alias/migração, sem transferir ou desbloquear achievement automaticamente. O plano exige versão/migração compatível, preservar IDs/seleções anteriores por cópia de teste e recuperação em erro. Não sobrescrever nem resetar os arquivos reais. Um catálogo novo deve coexistir com a desserialização de versões antigas; atualizar somente os arquivos de fallback não migra o `tournamet.xml` local já existente.

### Catálogo XML, fallback C++ e dados runtime

`Tournament::LoadLib()` carrega `tournamet.xml` quando existe e só chama `LoadGamers()/LoadPlanets()` como fallback quando o arquivo não abre. Isso explica os 7 gamers/6 mundos do XML local contra Tyler/5 mundos do fallback. **Proposta de unificação:** manter uma definição canônica versionada e única de gamers/pilotos, origens, rivais, mundos e dados de carro/slots por passagem; tanto o caminho XML quanto o fallback C++ devem construir os mesmos objetos a partir dela, sem listas independentes.

O runtime deverá separar essa definição imutável do estado que muda durante o jogo. A migração lerá os documentos antigos e mapeará gamercatalog e `PlayerData` antigo para IDs semânticos (`pilotId` para identidade, `gamerId`/`id` numérico estável para compatibilidade e vaga de IA). Deve preservar estados/pass dos seis mundos, o conjunto de cinco slots de IA, carros/slots/cargas por passagem e selections dos perfis. Os IDs de concorrente 1–5 não serão substituídos por pilot IDs: serão chaves de vaga, com uma referência de identidade separada.

A estratégia recomendada é uma fonte canônica versionada no V2 (XML com número de esquema e chaves localizadas é compatível com o atual leitor de recurso; uma estrutura C++ única também é possível, mas não duplicada), carregada tanto no primeiro uso quanto nas atualizações, e um formato runtime/versionado para estado/save. O deploy local precisa garantir que a mesma versão da definição esteja disponível no caminho de recursos do `bin/Release` e para todos os peers de rede. A migração do arquivo local antigo precisa rodar em cópia antes de qualquer escrita; falha/ID desconhecido deve preservar arquivo e progresso e apresentar erro recuperável, nunca regenerar o catálogo por cima.

### Estratégia de planeta 3D dentro de “Origem”

**Pipeline V2 confirmado:** `ResourceManager` carrega `GUI\\planet.r3d`; cada objeto `Planet` associa um `IndexedVBMesh` a uma `Tex2DResource`. `Menu::CreateViewPort3d()` cria um `gui::ViewPort3d`, define tamanho/estilo e orientação; `Menu::CreateMesh3d()` cria o `gui::Mesh3d`, conecta mesh/material-textura. `GamersFrame` usa o mesmo mesh e a textura da origem num `ViewPort3d`, anima em estilo `msAnim`, gira o box inicialmente no eixo X e aplica rotação contínua ao redor de Z. `ViewPort3d` também oferece `msStatic`, `msMouseOverAnim` e `msViewer`.

`Context::DrawView3d()` enquadra automaticamente a bounding box do mesh no tamanho do viewport, centraliza conforme `GetAlign()` e escala o objeto ao retângulo. A posição/tamanho do widget vem de `SetPos/SetSize` em coordenadas do quadro pai; não existe no trecho investigado uma câmera independente ajustável para cada mini-planeta. O material atual usa o sampler/textura padrão do mesh, sem shader específico para os efeitos pintados nas artes V1. O viewport principal existente ocupa o centro da tela com raio derivado da altura (limitado a 300 unidades e multiplicado por 3.1), portanto **não deve ser ampliado/copied para o quadro Origem**.

**Viabilidade:** tecnicamente alta para renderizar nove esferas pequenas usando um viewport independente do painel `CharacterDetails`; reutiliza o pipeline Direct3D 9 do jogo. A escala pequena vem do retângulo/viewport localizado na área que hoje recebe a imagem de origem (~100×92 unidades no layout de referência V1), não de aumentar a cena planetária do `GamersFrame`. A rotação pode ser discreta ou controlada pelo foco, condicionada a prova de performance e legibilidade.

**Impedimento visual de textura:** as nove artes `src/assets/planets/*-planet.png`/`voltaris-globe.png` têm cerca de 1254×1254 (Drax: 1261×1247), transparência circular, recorte de hemisfério e iluminação/atmosfera já pintadas; somam aproximadamente 29,1 MB. São imagens renderizadas do globo, **não texturas equiretangulares/UV**. Aplicá-las diretamente no sampler de uma esfera tende a projetar o contorno/halo sobre a superfície e distorcer regiões; não produz um planeta que possa girar mantendo fidelidade. A rota proposta é derivar, em cópias autorizadas, mapas de cor UV por planeta a partir da arte como referência, reconstruindo projeção da face visível, costas, polos, borda e seam. A imagem original permanece inalterada. Se a reconstrução não preservar suficiente o visual em rotação, apresentar textura fixa/rotação mínima, mapa artisticamente reconstruído ou alternativa em tela ao proprietário antes de adotar uma fidelidade inferior.

`planet.r3d` e seus UVs/malha não foram inspecionados visualmente nem medidos por ferramenta nesta análise; o código demonstra uso em runtime, mas densidade de polígonos, orientação UV, suporte de transparência, mipmaps e aparência com as nove texturas ainda são **não validados**. A 4.4 usa imagens estáticas locais de origem como previsto; o planeta 3D continua reservado à prova da 4.5. O proprietário autorizou explicitamente copiar os assets V1 necessários para uso local no V2, sem autorização de redistribuição pública. A licença independente das imagens ainda não está confirmada; não publicar nem distribuir esses assets/derivados sem a verificação aplicável.

### Ordem proposta de trabalho da etapa 4

| Subetapa | Trabalho futuro | Evidência / critério de aceite |
| --- | --- | --- |
| 4.1 | Diagnóstico e proposta de compatibilidade | **Concluído como análise nesta solicitação:** sete IDs runtime, nove pilotos V1, bônus/campo real, dependências, mapping proposto e pipeline 3D; sem escrita de código/dados. |
| 4.2 | Mapping 7→9 e bônus nativos Motor Rock | Mapping confirmado; bônus dos sete restaurados como informativos, pares `+1` nativos equilibrados para os dois adicionais. Nenhuma mecânica nova aprovada ou implementada. |
| 4.3 | Unificar catálogo versionado XML/fallback e definir o formato de estado/migração | Catálogo carregado e IDs canônicos únicos; fluxo nativo e uma corrida com nomes de IA observados. Persistência/migração, loadouts, rede e achievements permanecem pendentes e foram alocados pelo proprietário a 4.6/4.7. |
| 4.4 | Substituir `GamersFrame` pela tela RIFFSHOT portável a C++/DirectX 9 | **Em andamento:** fundo e composição preservados; sem carro temporário e sem ratings V1. Retratos/backgrounds individuais, até três bônus nativos por piloto. Atlas normalizado por alpha para altura visível comum de 86 px; caixa máxima de 560×70 unidades de layout, centro X=759 e baseline Y=589. DRAK MARÉ mantém o K cromado original; o vazamento alfa à esquerda de Rox Z-7 foi excluído do recorte. Build incremental concluído; cinco capturas reais atuais de DRAK, Rox, Axel, Brok e Dagger estão em `screenshot/name-fix-*.png`; as nove capturas anteriores permanecem em `screenshot/pilot-*.png`. Confirmar/Voltar e aceite do proprietário pendentes. |
| 4.5 | Implementar prova 3D pequena para uma origem no quadro da tela | **Não iniciada:** substituir a superfície plana atual por malha esférica real e validar UV/seam, iluminação, mipmaps, rotação e performance, sem ampliar o planeta para ocupar a tela. Prosseguir após aceite da 4.4. |
| 4.6 | Integrar identidades/bônus com humano, IA/campanha, save/load, rede e achievements | IDs coerentes por perfil e RPC; todos os nove usados sem alterar vagas AI, carros/slots/passagens, número de competidores ou dificuldade; efeitos limitados aos bônus aceitos. |
| 4.7 | Regressão completa focada e aceite da etapa | Nove escolhas, retorno/confirmar, profiles antigos/novos em cópias, campanha/skirmish, IA, rede conforme disponibilidade, achievements, atributos, origem 3D e comparação dinâmica com a baseline. Não iniciar etapa 5. |

**Critérios de aceite da etapa 4:** não há caminho para a seleção antiga; cada um dos nove IDs V1 é aceito e persistido pelo sistema V2; nome/retrato/origem/bônus refletem o piloto selecionado; os dados aparecem nos fluxos nativos de jogador e IA; atributos e cargas dos veículos/campanha permanecem consistentes com as decisões aprovadas; saves antigos são migrados/recuperáveis; a origem 3D pequena corresponde visualmente ao piloto e funciona nas resoluções aprovadas; gameplay original, dificuldade, AI slots, número de competidores e progressão são regressados; aceite visual/funcional explícito do proprietário. Na revisão 4.4, o fundo e layout aprovado permanecem estáticos; o quadro não mostra carro temporário nem notas de ratings; cada piloto usa retrato/background próprio e nameplate separado; a arte do planeta é desenhada numa superfície plana dentro de uma viewport 3D, como preparação composicional. A esfera 3D real permanece tarefa da 4.5; troca/apresentação final dos veículos permanece na etapa 5.

**Pendências/riscos de produto:** confirmar o mapeamento piloto→slots de IA e IDs numéricos 11/12 conforme a decisão específica da tarefa. O mapping de identidade 7→9 foi confirmado. A seleção V1 requer nove opções disponíveis; preservar os achievements existentes sem conceder/apagar progresso. Não reinterpretar sem migração as conquistas ligadas a Viper/GamerId 9. Qualquer mecânica de bônus requer aprovação separada; os bônus atuais são informativos.

**Pendências técnicas/licenças:** a fonte de perfis já foi unificada no código para catálogo/runtime XML e fallback, mas equivalência completa das listas de planetas e rivais ainda não foi demonstrada; migração persistente de saves XML sem reset, aliases/achievements, runtime e recuperação seguem pendentes para 4.6/4.7. Confirmar/Voltar e teste A/B dinâmico permanecem pendentes; os bônus catalogados são informativos, sem consumidor mecânico conhecido. A malha esférica, UV das artes V1 e custo da viewport 3D também permanecem para 4.5. O uso local dos assets da seleção foi autorizado pelo proprietário; direitos de distribuição não foram confirmados. A 4.4 aguarda aceite; a esfera 3D da 4.5 não foi iniciada.

### Registro da validação runtime da subetapa 4.3 — 29/11/2026

- Foi preparada uma cópia descartável de `bin/Release` em `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage43-runtime-test\RIFFSHOT-RACING-V2\bin\Release`, junto com a cópia do asset visual de menu no caminho relativo correspondente. A execução e os XMLs graváveis ficaram nessa cópia, não no ambiente principal.
- A compilação incremental do alvo `RRR3d` no preset `msvc-x86-physx283-release` terminou com `BUILD_EXIT_CODE=0` (registro da sessão). O executável isolado iniciou com PhysX 2.8.3, carregou os recursos e registrou no `appLog.txt`: `pilot catalog loaded: version=1 profiles=9`, seguido por `race loadlib` e `game start`.
- `ValidatePilotCatalog()` foi executado no carregamento. O código verifica exatamente nove entradas, IDs de piloto canônicos sem duplicação, de um a três bônus nativos por piloto, categorias/valores permitidos e os aliases de Tyler `0`/`10` e IDs adicionais `11`/`12`. Isso confirma a integridade das chaves do catálogo carregado, não a unicidade em sessão de rede.
- O `tournamet.xml` legado foi aberto no arranque sem falha; uma leitura XML independente confirmou seis planetas e sete registros legados de gamer. SHA-256 antes/depois da primeira execução isolada permaneceu `91EE677C0B775C896AA7BF9C632CF60E0311035C0B913D9D8636CE5A7BEFAE74`. Também permaneceram idênticos entre origem e cópia de teste `race.xml`, `user.xml`, `achievment.xml`, `garage.xml`, `workshop.xml` e `db.xml`. No primeiro arranque, o executável chegou à garagem, não ao `GamersFrame`; o fluxo de novo campeonato foi alcançado no follow-up abaixo.
- **Não validado dinamicamente no primeiro arranque:** navegação/confirmar/voltar na seleção de pilotos; leitura de perfil legado; escrita/reabertura de saves; corrida/campanha; atribuição de IA/loadouts; rede e achievements. O XML de campeonato não foi escrito nem migrou versão nesse primeiro carregamento.
- Ratings/bônus existentes no catálogo permanecem metadados inertes nesta subetapa; nenhum modificador de atributos de piloto ou parâmetro de física foi aplicado/ajustado durante a validação. Não houve alteração de XML, save ou binário no ambiente principal nesta execução. A DLL principal já diferia do backup pré-build da subetapa anterior, enquanto o executável e XMLs conferidos correspondiam aos backups; isso antecede este teste isolado.
- Evidência do primeiro arranque: `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage43-runtime-test\evidence\pilot-catalog-load-initial.log`; capturas da garagem em `screen.png` e `screen-after-escape.png`. O follow-up está registrado abaixo.

**Resultado parcial do primeiro arranque:** carga runtime e unicidade interna dos nove IDs confirmadas; compatibilidade de leitura do XML legado confirmada sem escrita. Seleção, saves de perfil, IA e campanha não foram testados nesse primeiro arranque.

### Follow-up runtime com perfil sintético — 29/11/2026

- Por autorização do proprietário, foi criado apenas na cópia descartável `Profile\profile1.xml`, fixture XML mínimo de save legado com `plrId=0`, `gamerId=9` e `netSlot=-1` (hash inicial `79EFCBC18BDD6A97909D68C302BB13EAD9AE7A3FD0030C5FF64C0B26B045AC0E`). Nenhum perfil/save real foi copiado ou alterado.
- A navegação real `Um Jogador → Torneio → Novo Jogo → dificuldade` chegou ao `GamersFrame`. `screen-after-wait.png` mostra Axel Ryder, lore/bônus e planeta; `pilot-02.png` e `pilot-03.png` mostram Dagger Raven e Drax Maré. O avanço rápido de setas não produziu capturas confiáveis dos outros seis estados; **não afirmar que todos os nove foram percorridos/confirmados**.
- Uma corrida real exibiu adversários de IA **Rox Z-7**, **Leonard Lyon** e **Brok Thorn** na pista (`screen-front.png`). Ao retornar ao menu de corrida, o HUD mostrou `Planeta: Intaria`, `Corrida: 4/16` e `Divisão: B` (`screen-after-escape-game.png`). Isso confirma que uma corrida chegou à simulação e que nomes de IA do catálogo foram exibidos, mas não comprova os cinco slots, loadouts por passagem ou conclusão/progressão da corrida.
- Não há evidência de leitura ou regravação do fixture legado: `Profile\profile1.xml` manteve o conteúdo/hash inicial e `race.xml` continuou listando somente `profile1`. O log da execução registra `pilot catalog loaded: version=1 profiles=9` e `Error: Unable to open Profile\\skirmish.xml`, mas não registra leitura de `Profile\\profile1.xml`. O runtime criou `Profile\\skirmish.xml` com dificuldade `gdHard` somente no diretório descartável.
- Nenhuma conquista foi concedida/verificada em partida concluída. O hash bruto do `achievment.xml` de teste difere após a execução, mas a comparação estrutural XML normalizada resultou em `DIFF_COUNT=0`; o registro Viper continua com `gamerId=9`. Isso confirma leitura/reescrita equivalente dos dados no teste, não o disparo de uma conquista. O arquivo `achievment.xml` principal permaneceu intacto. Não houve segundo peer/servidor para teste de rede. Persistência/migração do perfil, awards e rede permanecem **não validados**.
- Evidências ficam em `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage43-runtime-test\` (`screen-after-wait.png`, `pilot-02.png`, `pilot-03.png`, `screen-front.png`, `screen-after-escape-game.png`, `appLog.txt`, `Profile\profile1.xml` e `Profile\skirmish.xml`). A cópia de runtime e o perfil sintético ficaram fora do ambiente principal; o `race.xml` de teste avançou `tutorialStage` para 2, sem alteração do `race.xml` principal.
- Nenhum modificador de atributo de piloto nem parâmetro de física foi aplicado/ajustado. Nenhum commit/push foi feito.

**Resultado do follow-up:** confirmado acesso nativo ao `GamersFrame` e observada uma corrida de campeonato com três nomes de IA do catálogo; não confirmados os nove percursos/confirmar, persistência/migração do perfil sintético, loadouts completos, rede ou achievements. Essas validações amplas permanecem pendentes e serão retomadas em 4.6/4.7, conforme decisão posterior do proprietário. A 4.4 foi autorizada em separado.

### Implementação inicial da subetapa 4.4 — 29/11/2026 (layout substituído)

- A primeira proposta local usou nove cards RIFFSHOT em grade 3×3, cenário, retrato de corpo inteiro e textos de lore/origem; essa composição foi **substituída integralmente nesta revisão** e seus assets exclusivos foram removidos do V2.
- Os cards foram ligados à ordem canônica de `GetPilotCatalog()` e ao `gamerId` do perfil, sem assumir que a ordem de `Tournament::GetGamers()` corresponde à ordem visual. Um teste real de seleção revelou a divergência; a implementação foi corrigida e a captura posterior mostrou o mesmo piloto no card selecionado, retrato, nome e bônus nativos.
- Assets copiados de V1 para `assets/ui/character-selection` somente para uso local do V2, conforme autorização do proprietário. Nenhum arquivo do projeto V1 foi alterado. Planetas permanecem imagens estáticas; viewport 3D não foi iniciado.
- O alvo `RRR3d` compilou incrementalmente com `BUILD_EXIT_CODE=0` pelo preset `msvc-x86-physx283-release`, após as alterações finais no código. Warnings observados em `lslMath.inl` (C4244) e `lslVariant.h` (C4018) são de headers legados e não impediram o build.
- A antiga grade/lore não é mais a implementação corrente. O histórico acima é mantido apenas para explicar a primeira tentativa; não reutilizar os seus assets/exibição.

### Revisão visual da subetapa 4.4 — 29/11/2026

- O `GamersFrame` foi refeito conforme os arquivos do proprietário em `References`: `character-selection-background.png` como fundo estático; `character-selection-target.png` como gabarito; `select-hero.png` como arte do botão; `pilot-nameplates.png` como atlas de nomes cromados; `pilot-cards-grid.png` como fonte das cartas. `character-selection-explanation.png` não estava na pasta e não foi necessário.
- Os assets de runtime foram copiados sem alteração para `assets/ui/character-selection/`; as referências originais permaneceram intactas. O V2 desenha apenas o card selecionado na moldura inferior esquerda; os nomes embutidos foram removidos na derivação local `pilot-cards-grid-clean.png`, preservando retrato, moldura, ícone e faixa preta. `pilot-nameplates.png` é recortado por piloto sobre a placa central.
- Os elementos dinâmicos são widgets independentes do fundo: viewport Direct3D 9 com modelo de carro selecionado da lista nativa de garagem como preview temporário; artwork 2D do planeta no topo direito; card/retrato V1; `PLAYER 1`; bônus informativos do catálogo; nomeplate e hitboxes das setas/confirmar. O preview não grava nem altera veículo, atributo ou seleção de gameplay. A transformação 3D do planeta fica na 4.5 e a substituição dos veículos na etapa 5.
- A tela não cria lore ou descrições; a carga e os arquivos específicos do layout anterior foram removidos do V2. Os assets de runtime da revisão são o fundo, nameplates, SELECT HERO, atlas limpo de cards e nove artworks 2D de planetas.
- Por decisão do proprietário, metadados de apresentação `title`, `summary`, `lore`, `originName`, `originDescription` e chaves de retrato foram removidos de `PilotProfile`; o fallback `Race::LoadGamers()` não popula mais `Planet::Info`. `Planet::PlayerData::bonus` continua contendo a formatação textual dos bônus para preservar o contrato de save; os mesmos dados são exibidos na tela, sem efeito mecânico.
- `cmake --build --preset msvc-x86-physx283-release --target RRR3d --parallel 4` concluiu com `BUILD_EXIT_CODE=0`. O executável, a DLL e os assets foram sincronizados para a cópia descartável `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage44-runtime-test\RIFFSHOT-RACING-V2`; o `user.xml` de teste foi temporariamente configurado para desativar filmes, preservando backup `C:\Users\Sille\AppData\Local\Temp\opencode\riffshot-v2-stage44-runtime-test-profile-backup\user.xml.before-disableVideo.xml` e restaurado depois.
- Capturas em `C:\Users\Sille\AppData\Local\Temp\opencode\stage44-fast-final.png`, `stage44-mouse-next.png` e `stage44-keyboard-next.png` registram a versão anterior da 4.4, que ainda mostrava ratings e bonuses V1. São evidências históricas e não validam a configuração atual dos bônus nativos.
- **Correção do registro de validação:** após a última troca do handler de teclado para `Menu::NavElements`, não foi obtida captura funcional confiável do teclado; o teste por mouse continua válido. A captura `stage44-keyboard-next.png` veio de uma iteração anterior e não comprova a versão atual.
- Evidência da revisão já carregando os assets copiados para `assets/ui/character-selection`: `C:\Users\Sille\AppData\Local\Temp\opencode\stage44-fresh-runtime.png`. A atualização via seta do mouse foi capturada em `C:\Users\Sille\AppData\Local\Temp\opencode\stage44-final-mouse-arrow.png` antes da última troca do handler de teclado; a navegação por `Menu::NavElements` compilou, mas requer validação final de entrada.
- **Correção de nameplates (30/11/2026):** a cópia de runtime do V2 usa “DRAK MARÉ” exatamente com K a partir da placa cromada original e normaliza as nove placas pelos limites alfa; `References/pilot-nameplates.png` permanece intacto. Capturas reais atuais: `screenshot/name-fix-drak-mare.png`, `name-fix-rox-z7.png`, `name-fix-axel-ryder.png`, `name-fix-brok-thorn.png` e `name-fix-dagger-raven.png`.
- O preset emitiu warnings de headers antigos (C4244 em `lslMath.inl`, C4018 em `lslVariant.h`), sem impedir o build. `git diff --check` não apontou whitespace; permanecem avisos de finais de linha LF/CRLF.
- Saves reais e o V1 ficaram intactos; nenhum gameplay/física foi modificado. Não houve commit, push ou deploy. Etapa 4.4 aguarda revisão/aceite do proprietário; não iniciar 4.5.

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
| 28/11/2026 | 3 | Direção visual baseada no V1 revertida seletivamente; menu inicial passa a usar referência própria fornecida, sem splash V1 nem logos originais do Motor Rock; implementação local iniciada, aceite pendente | Solicitação explícita do proprietário; `References/Menu de Corrida Rock Neon.png`, asset tratado, mudanças locais no menu/startup e `.gitignore` |
| 28/11/2026 | 3 | Build incremental MSVC x86/PhysX 2.8.3 concluído e menu principal capturado; proprietário aprovou visualmente a apresentação. Validação de submenus ainda pendente | Build preset `msvc-x86-physx283-release` (código 0); execução de `bin/Release/RRR3d.exe`; `screenshots/stage3-menu-after-back-click.png`; aprovação visual explícita do proprietário |
| 28/11/2026 | 4.1 | Diagnóstico e proposta registrados: 7 gamerIds runtime (fallback Tyler), mapping arquetípico proposto para 9 pilotos, bônus de texto versus mecânicas reais, pipeline do planeta e fonte canônica XML/fallback | Leitura estática de `Race.cpp`, `Race.h`, `Player.cpp`, `RaceMenu2.cpp`, `Menu.cpp`, `ResourceManager.cpp`, `NetPlayer.cpp`, `AchievmentModel.cpp`, `Data/portuguese.txt`, `bin/Release/tournamet.xml`; V1 `characters.ts`, `pilotos/*.json`, `originPlanets.ts`, `CharacterSelectionScene.ts`, `CharacterDetails.ts`, `CharacterSelectionAssets.ts` e imagens planetárias. O V1 estava previamente modificado; permaneceu somente leitura. Somente `ROADMAP.md` editado no V2. |
| 28/11/2026 | 4.2 | Mapping 7→9 aceito como direção; tabela numérica proposta para stats e bônus nativos, pendente de aprovação antes da implementação | Solicitação do proprietário; tabela em `ROADMAP.md` baseada nos JSONs V1 e nos alvos de gameplay V2. Nenhum código, save, XML ou asset alterado. |
| 29/11/2026 | 4.4 | Revisão visual implementada no layout enviado; build incremental e captura real em runtime isolado; seta do mouse validada; keyboard handler compilado, mas sem captura final confiável; Confirmar/Voltar, ciclo completo e aceite pendentes | `RaceMenu2.h/.cpp`, `ResourceManager.cpp`, `assets/ui/character-selection/`; build `msvc-x86-physx283-release`; capturas `%TEMP%\opencode\stage44-fast-final.png` e `stage44-final-mouse-arrow.png`; sem commit/push. |

### Modelo de registro por tarefa futura

- Data / etapa / sub-tarefa autorizada:
- Status e critérios de aceite atendidos ou pendentes:
- Implementado (arquivos/decisões):
- Validado (comando, revisão, resultado e evidência):
- Não validado / bloqueios / riscos:
- Preservação (baseline, saves, Git e projetos originais):
- Commit / push / publicação: sim ou não, com autorização correspondente:
- Próxima ação e aceite necessário:

**Próxima ação:** concluir a validação funcional/visual da 4.4 e solicitar aceite explícito do proprietário; não iniciar a 4.5 antes desse aceite. Retomar em 4.6/4.7 as pendências amplas de 4.3 conforme a decisão do proprietário. Manter pendente a validação funcional/submenus da etapa 3. Assets da seleção estão autorizados apenas para uso local; distribuição continua condicionada a direitos aplicáveis. Não iniciar a etapa 5.
