# Campanha por piloto — matriz de propostas

**Status:** proposta de planejamento para revisão da Infinity; não é cânone aprovado nem dado de runtime.

## Limites e referências

- Os nove `originId` abaixo são os valores já existentes em `PilotCatalog.cpp`. Servem como referência de planeta; o catálogo não prova, por si só, que a associação como planeta natal foi aprovada.
- Os nomes dos veículos e circuitos desta matriz são propostas narrativas. Não alteram `PilotCatalog`, catálogo de veículos, física, regras, saves ou mapas.
- O banco local registra `axel` e `marauder` entre os IDs de runtime. A rota de desenvolvimento atual usa `axel` como recompensa do Axel, ainda sem aceite funcional. Os modelos de `assets/ui/character-selection/vehicles3d/<pilot-id>/` são prévias visuais, não IDs de runtime nem prova de licença de uso.
- O Marauder é veículo comum/provisório usado no teste, não prêmio de piloto. Não o associar como exclusivo; sua presença na garagem comum permanece sujeita às regras nativas.
- O nome aprovado para a referência técnica é **Pista de teste do Axel**: `Data/Map/World1/map1.r3dMap` (`scIntaria`, mundo `wtWorld1`, quatro voltas; SHA-256 `41B8FDBBB59C2C5C802762D327EAD6576688B6501CF09D8665D273CABD5321E4`). É uma base para validar uma cópia isolada, não a pista final de Voltaris. Nenhum mapa foi criado ou alterado.
- Não se introduz tela nova: a apresentação deve usar o fluxo existente, conforme a decisão registrada para a campanha.

## Matriz

Todas as três associações de cada linha permanecem **propostas**, exceto o fato de que o `originId` já consta no catálogo. “ID pendente” significa que não se deve implementar ou gravar essa associação no jogo ainda.

| Piloto (`pilotId`) | Planeta de referência (`originId`) | Veículo exclusivo — proposta | Circuito da estreia — proposta |
|---|---|---|---|
| Axel Ryder (`axel-ryder`) | `voltaris` (catálogo) | Veículo do Axel; candidato nativo `axel`. Confirmar que pode ser concedido como exclusivo. | **Circuito de estreia em Voltaris** (proposta; mapa e traçado final pendentes). Usar a **Pista de teste do Axel** somente para validar o processo de edição em cópia; ela não é a pista final de Voltaris. |
| Neon Kira (`neon-kira`) | `nyra-7` (catálogo) | Prévia `neon-kira` como referência visual; ID nativo pendente. | **Circuito Prisma de Nyra-7**; nome e mapa nativo pendentes. |
| Brok Thorn (`brok-thorn`) | `thorgar` (catálogo) | Prévia `brok-thorn` como referência visual; ID nativo pendente. | **Passagem Boreal de Thorgar**; nome e mapa nativo pendentes. |
| Leonard Lyon (`leonard-lyon`) | `kaelith` (catálogo) | Prévia `leonard-lyon` como referência visual; ID nativo pendente. | **Estrada da Herança de Kaelith**; nome e mapa nativo pendentes. |
| Rox Z-7 (`rox-z7`) | `solkar` (catálogo) | Prévia `rox-z7` como referência visual; ID nativo pendente. | **Anel de Impulso de Solkar**; nome e mapa nativo pendentes. |
| Vyra Noctis (`vyra-noctis`) | `noctis-prime` (catálogo) | Prévia `vyra-noctis` como referência visual; ID nativo pendente. | **Rota da Sombra de Noctis Prime**; nome e mapa nativo pendentes. |
| Dagger Raven (`dagger-raven`) | `eclipsis` (catálogo) | Prévia `dagger-raven` como referência visual; ID nativo pendente. | **Circuito do Eclipse de Eclipsis**; nome e mapa nativo pendentes. |
| Cyber Dragon (`cyber-dragon`) | `drakoryn` (catálogo) | Prévia `cyber-dragon` como referência visual; ID nativo pendente. | **Caldeira de Drakoryn**; nome e mapa nativo pendentes. |
| Drax Maré (`drax-mare`) | `tidaris` (catálogo) | Prévia `drax-mare` como referência visual; ID nativo pendente. | **Rota das Marés de Tidaris**; nome e mapa nativo pendentes. |

## Handoff para QA do planejamento

O QA desta entrega deve revisar somente a matriz e suas ressalvas como planejamento. As associações seguem propostas, não cânone nem dados de runtime.

## Pendências separadas de integração

1. Confirmar IDs nativos e disponibilidade dos veículos exclusivos; mapear as referências visuais a conteúdo autorizado, sem reutilizar assets de licença incerta em distribuição.
2. Validar a cópia da **Pista de teste do Axel** no editor e no jogo — cenário, largada, colisões, adversários, checkpoints e voltas. Essa prova técnica é separada do QA do planejamento e não transforma a cópia no circuito final de Voltaris.
3. Aprovar ou revisar os nomes e associações antes de integrar conteúdo. Regras de recompensa, persistência e recomeço permanecem em tarefa própria.


## Apoio inicial e fluxo da estreia

- A equipe de box do planeta natal apresenta, na loja existente, o orçamento inicial já disponível. A fala não credita um segundo valor, não cria outra tela e não altera saves.
- Na prova do Axel, mantêm-se R$ 20.000 iniciais e R$ 18.000 pelo Marauder. Cancelar conserva o saldo. Confirmar faz um único débito, equipa o carro comprado e abre a seleção de planetas. Nos demais pilotos, o contrato admite os carros iniciais do catálogo autorizado.
- O planeta natal abre primeiro e selecionado; os outros podem ser vistos sem permitir entrada fora da regra. Voltar, reabrir ou tentar a estreia de novo não recredita o orçamento nem duplica a compra.
- Não alterar prêmios, pontos, carros exclusivos ou ordem de desbloqueio. Usar a fala opcional do NPC como texto do fluxo atual, sem elevar a proposta de nomes de pistas e carros a dados aprovados do jogo.
- Aceite posterior do pacote: no mesmo save descartável, conferir oferta e cancelamento, compra única e saldo, primeira visita ao planeta natal e reabertura sem créditos duplicados. Isso é planejamento de Desenvolvimento, não abre QA avulso.


## Definição de Desenvolvimento dos nove circuitos


Os planetas a seguir já constam do catálogo. Esta tabela registra nomes e direções visuais propostos, não aprova carros, pistas ou prêmios de runtime. As chaves `premio-*` são chaves de projeto, não IDs nativos carregáveis. Os mapas e veículos dos outros oito ainda precisam ser aprovados e produzidos. Axel usa `axel` na rota atual; o Marauder é carro comum/provisório, não prêmio.


| Piloto | Planeta | Circuito | Veículo exclusivo / referência | Direção do traçado |
|---|---|---|---|---|
| axel-ryder | voltaris | Fundição do Axel — **prova atual**, não circuito final | `axel` (prévia axel-ryder; rota de desenvolvimento) | Traçado industrial como prova, com reta entre galpões e retorno na fundição. |
| neon-kira | nyra-7 | Circuito Prisma de Nyra-7 | premio-neon-kira (prévia neon-kira) | Boulevard largo, chicane central e retorno em S no setor de luzes. |
| brok-thorn | thorgar | Passagem Boreal de Thorgar | premio-brok-thorn (prévia brok-thorn) | Retas entre paredões seguidas de duas curvas fechadas; sem alterar aderência do jogo. |
| leonard-lyon | kaelith | Estrada da Herança de Kaelith | premio-leonard-lyon (prévia leonard-lyon) | Subida curta, sequência de dois cotovelos e reta em descida. |
| rox-z7 | solkar | Anel de Impulso de Solkar | premio-rox-z7 (prévia rox-z7) | Oval externo rápido com uma seção interna técnica entre duas entradas bem sinalizadas. |
| vyra-noctis | noctis-prime | Rota da Sombra de Noctis Prime | premio-vyra-noctis (prévia vyra-noctis) | Trecho noturno com curvas suaves e bordas de pista legíveis, sem esconder obstáculos. |
| dagger-raven | eclipsis | Circuito do Eclipse de Eclipsis | premio-dagger-raven (prévia dagger-raven) | Dois ápices encadeados seguidos de um carrossel de retorno. |
| cyber-dragon | drakoryn | Caldeira de Drakoryn | premio-cyber-dragon (prévia cyber-dragon) | Espiral externa com mudanças suaves de inclinação; sem acrescentar salto obrigatório. |
| drax-mare | tidaris | Rota das Marés de Tidaris | premio-drax-mare (prévia drax-mare) | Pontes largas ligando três ilhas e um trecho final sinuoso, sem variar a física com a maré. |


A definição não autoriza redistribuir modelos nem mudar a física. A etapa só vai para QA quando os trabalhos de implementação restantes estiverem prontos na mesma candidata.

## Modelos 3D existentes na seleção de pilotos

Levantamento de 13/12/2026 na main: o código da seleção resolve a pasta pelo ID do piloto. Estes nove modelos existem e são referências visuais distintas; a presença em tela não confirma carro jogável, física, pista ou direito de distribuição.

| Piloto | Prévia 3D da seleção | Situação |
| --- | --- | --- |
| Axel Ryder | assets/ui/character-selection/vehicles3d/axel-ryder/primitive_0_0.r3d | ID runtime `axel` na rota de desenvolvimento; estreia ainda em prova |
| Neon Kira | assets/ui/character-selection/vehicles3d/neon-kira/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Brok Thorn | assets/ui/character-selection/vehicles3d/brok-thorn/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Leonard Lyon | assets/ui/character-selection/vehicles3d/leonard-lyon/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Rox Z-7 | assets/ui/character-selection/vehicles3d/rox-z7/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Vyra Noctis | assets/ui/character-selection/vehicles3d/vyra-noctis/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Dagger Raven | assets/ui/character-selection/vehicles3d/dagger-raven/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Cyber Dragon | assets/ui/character-selection/vehicles3d/cyber-dragon/primitive_0_0.r3d | Prévia visual; ID jogável pendente |
| Drax Maré | assets/ui/character-selection/vehicles3d/drax-mare/primitive_0_0.r3d | Prévia visual; ID jogável pendente |

Escopo atual: somente a estreia do Axel. Marauder é provisório como carro comum; não vira exclusivo de outro piloto. Liberar as demais estreias só depois do QA do Axel e de confirmar, por piloto, o carro em corrida e a pista correspondente.


## Cruzamento de vínculos — 13/12/2026

Esta seção registra o pedido do Léo para vincular os nove pilotos aos
`originId` do catálogo e separa **registro existente**, **sugestão** e
**dependência de produção**. Um arquivo R3D de seleção não é, por si só, um
veículo de corrida. Nenhuma sugestão abaixo habilita uma estreia.

| Piloto | Planeta natal (`originId`) | Modelo R3D já conferido | Veículo jogável / trabalho restante | Circuito / trabalho restante |
|---|---|---|---|---|
| Axel Ryder (`axel-ryder`) | `voltaris` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/axel-ryder/primitive_0_0.r3d` | `axel` — ID de runtime e `rewardRecord` já configurados na rota atual; vínculo de desenvolvimento, ainda sem aceite funcional. | A rota tenta `Data/Map/RiffshotDebut/voltaris.r3dMap`, ausente. `Data/Map/World1/Fundicao-do-Axel-prototipo.r3dMap` existe e permanece fallback de prova, não circuito final. |
| Neon Kira (`neon-kira`) | `nyra-7` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/neon-kira/primitive_0_0.r3d` | Nenhum ID aprovado. Converter uma cópia autorizada da prévia em veículo próprio de runtime: registro `ctCar`, malha/material, rodas, descritor PhysX e dados nativos de garagem/oficina. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Nyra-7; “Circuito Prisma de Nyra-7” é apenas nome sugerido, sem ID de pista. |
| Brok Thorn (`brok-thorn`) | `thorgar` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/brok-thorn/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Thorgar; “Passagem Boreal de Thorgar” é apenas nome sugerido, sem ID de pista. |
| Leonard Lyon (`leonard-lyon`) | `kaelith` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/leonard-lyon/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Kaelith; “Estrada da Herança de Kaelith” é apenas nome sugerido, sem ID de pista. |
| Rox Z-7 (`rox-z7`) | `solkar` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/rox-z7/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Solkar; “Anel de Impulso de Solkar” é apenas nome sugerido, sem ID de pista. |
| Vyra Noctis (`vyra-noctis`) | `noctis-prime` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/vyra-noctis/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Noctis Prime; “Rota da Sombra de Noctis Prime” é apenas nome sugerido, sem ID de pista. |
| Dagger Raven (`dagger-raven`) | `eclipsis` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/dagger-raven/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Eclipsis; “Circuito do Eclipse de Eclipsis” é apenas nome sugerido, sem ID de pista. |
| Cyber Dragon (`cyber-dragon`) | `drakoryn` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/cyber-dragon/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Drakoryn; “Caldeira de Drakoryn” é apenas nome sugerido, sem ID de pista. |
| Drax Maré (`drax-mare`) | `tidaris` — confirmado em `PilotCatalog.cpp`; alvo do vínculo solicitado | `assets/ui/character-selection/vehicles3d/drax-mare/primitive_0_0.r3d` | Nenhum ID aprovado. Converter a prévia autorizada em novo veículo de runtime e completar os dados físicos/visuais nativos. | Nenhuma rota ou pista de estreia configurada. Produzir e validar circuito próprio de Tidaris; “Rota das Marés de Tidaris” é apenas nome sugerido, sem ID de pista. |

### Evidência do banco nativo e limites dos IDs

- `PilotCatalog.cpp::MakePilot` limpa `vehicleId` para todos os nove perfis;
  portanto, nenhum vínculo piloto→carro exclusivo está registrado no catálogo.
- `CampaignDebutRoutes.h` contém uma única entrada: Axel/Voltaris, recompensa
  `axel`, pista autoral `Data/Map/RiffshotDebut/voltaris.r3dMap` e fallback de
  teste da Fundição em `World1`. A rota autoral não existe no runtime atual.
  Antes de produzir esse mapa, confirmar também `worldIndex`: o campo autoral
  está em `1` (enum zero-based `wtWorld2`), enquanto o fallback está em `0`
  (`wtWorld1`). Não inferir nem corrigir a intenção sem validar a futura pista.
- `DataBase.cpp` registra carros de runtime como `marauder`, `dirtdevil`,
  `manticora`, `airblade`, `guseniza`, `podushka`, `monstertruck`, `devildriver`,
  `buggi`, `tankchetti`, `mustang` e `xCar`, além de variantes de chefe. A
  existência desses IDs não os associa a nenhum dos oito pilotos. **Não
  escolher nem rebatizar esses carros como prêmios.** `marauder` é somente carro
  comum/provisório; não é recompensa de piloto.
- O registro de runtime `axel` está presente no banco local e a rota atual o
  usa como recompensa. Isto confirma o ID técnico configurado, não o aceite da
  estreia nem os direitos de distribuição dos modelos. O README das prévias
  informa autoria/licença desconhecidas para os veículos convertidos; resolver
  os direitos antes de empacotar ou redistribuir.
- `Tournament::LoadPlanets` em `Race.cpp` define pistas nativas em
  `Data/Map/World1..World6`. São pistas do torneio Motor Rock; não há nelas
  associação aprovada aos oito `originId` acima. Seus IDs não devem ser
  reaproveitados como circuitos natais sem decisão específica. A referência
  `World1/map1.r3dMap` continua pista de teste de Intária, não Voltaris.

### Liberação das oito estreias posteriores

Manter as oito corridas desabilitadas até que o teste funcional do Axel tenha
resultado e aceite da Infinity. Depois disso, liberar cada piloto
individualmente somente quando houver: (1) ID exclusivo novo aprovado e
convertido para runtime, com procedência/licença resolvida; (2) circuito
autoral `.r3dMap` próprio, com largada, rota, checkpoints e voltas conferidos;
(3) entrada de rota vinculada ao `pilotId` e `originId`, sem fallback para
mapas de teste; e (4) revisão de impacto e autorização antes de integrar
contratos compartilhados. A conclusão de um piloto não libera os demais.

### Plano para a próxima integração — não executado

1. Preservar a revisão `main`, o diff local e os arquivos em uso por Yen; obter
   confirmação explícita de que `PilotCatalog.cpp`, `CampaignDebutRoutes.h`,
   `Race.cpp`, `DataBase.cpp`, registros do banco e arquivos de garagem/oficina
   não estão sendo editados em paralelo.
2. Aprovar, por escrito, cada ID de carro exclusivo e respectiva origem/licença;
   converter o modelo em cópia controlada e fechar o contrato de rodas, materiais
   e dados físicos sem alterar parâmetros de gameplay aprovados.
3. Produzir e verificar a pista própria em área de desenvolvimento autorizada.
   Não usar a Fundição como circuito final nem clonar uma pista nativa para
   preencher a matriz.
4. Somente após os itens 2–3, preparar e revisar a tabela de dados de rota por
   piloto. Executar análise de impacto GitNexus na fonte canônica antes de
   editar arquivos compartilhados; se a análise ou o isolamento de Yen não
   estiverem disponíveis, parar antes da edição.
5. Habilitar uma única rota por vez após o gate do Axel e validar a associação
   na candidata definida pela Infinity. Não alterar prévias, física, saves,
   binários, Conectar ou o bug RIF-005.

**Estado desta atualização:** definição documental concluída; integração de
dados não aplicada porque, além do Axel em prova, não há IDs exclusivos ou
circuitos autorais aprovados para integrar. Não é aceite de QA nem conclusão da
Etapa 6.

