# Etapa 6 — evidências de desenvolvimento e bloqueios

**Revisão-base:** `cf37006ec9169879b5b9555bc5af5936e1219e8b`
**Worktree:** `riffshot-etapa6-normandy-externa` (detached)
**Data da inspeção:** 13/12/2026
**Status:** parcial/bloqueado; este registro não é aceite de QA.

Este documento registra a inspeção da revisão-base e as dependências que
impedem fechar a campanha sem inventar conteúdo ou decisões. Os arquivos da
pasta principal `D:\Projetos\Games\RIFFSHOT-RACING-V2` foram apenas lidos; não
foram alterados. Nenhuma alteração de código, save, binário ou asset foi feita.

## Matriz de campanha encontrada

`PilotCatalog.cpp` contém as nove origens abaixo. `PilotCatalog.h` documenta
`vehicleId` como intencionalmente vazio, e `MakePilot` limpa esse campo para
todos os registros. A matriz narrativa em
`docs/campanha-por-piloto-matriz-proposta.md` não transforma propostas em IDs
de runtime aprovados.

| Piloto | Origem no catálogo | Exclusivo de runtime | Circuito jogável da estreia |
|---|---|---|---|
| Axel Ryder | `voltaris` | `axel` é candidato documentado, não associação final aprovada | Fundição do Axel é proposta; `map1.r3dMap` é referência de teste de Intária, não circuito final |
| Neon Kira | `nyra-7` | Pendente | Pendente |
| Brok Thorn | `thorgar` | Pendente | Pendente |
| Leonard Lyon | `kaelith` | Pendente | Pendente |
| Rox Z-7 | `solkar` | Pendente | Pendente |
| Vyra Noctis | `noctis-prime` | Pendente | Pendente |
| Dagger Raven | `eclipsis` | Pendente | Pendente |
| Cyber Dragon | `drakoryn` | Pendente | Pendente |
| Drax Maré | `tidaris` | Pendente | Pendente |

As seis entradas originais de torneio continuam distintas das nove entradas de
pilotos (`Tournament::LoadPlanets` e `Tournament::LoadGamers`). O limite nativo
é `cTournamentPlanetCount == 5`, isto é, índices `0` a `5`. Não foi alterado.

## Situação por tarefa

1. **Matriz dos nove pilotos — bloqueada.** As origens existem; não há nove
   IDs nativos aprovados de carro exclusivo nem nove mapas finais. As chaves
   `premio-*` do documento de matriz são chaves de projeto, não registros que
   a garagem consiga carregar. Usar nomes de diretórios de prévia como IDs
   nativos seria uma inferência não autorizada.
2. **Abertura da campanha — não implementada nesta revisão.** `Race::AddPlayer`
   concede o saldo inicial nativo de 20.000; a compra usa o fluxo da garagem.
   Não foi encontrada oferta de NPC ligada a financiamento. O custo e a
   política desse financiamento permanecem uma decisão aberta; nenhum valor
   foi acrescentado.
3. **Viajar e desbloqueios — incompleto.** O fluxo nativo apresenta os seis
   planetas originais. `AngarFrame::UpdatePlanets` percorre
   `Tournament::GetPlanets()`, não monta a lista dos nove natais. Nenhuma
   alteração foi feita para não inserir planetas de campanha na progressão do
   torneio normal.
4. **Representações planetárias — bloqueada em Rox e na integração entre telas.**
   Há oito cenas 3D individuais com créditos CC BY 4.0 em
   `assets/ui/character-selection/planets3d/README.md`; essa lista exclui
   intencionalmente Rox Z-7. `assets/ui/character-selection/README.md` confirma
   que a prévia 3D de Rox fica oculta e que os PNGs de `planets/` não são
   carregados atualmente. Não há procedência/licença documentada para usar o
   PNG de Rox como substituto. A tela Viajar usa os seis recursos planetários
   nativos; ainda não compartilha a mesma cena natal da seleção.
5. **Grid de estreia/revanche — não implementado.** A montagem nativa do chefe
   de Intária contém `manticoraBoss`; o fluxo geral de corrida cria jogadores e
   IA sem um modo de estreia isolado por piloto. Não foi comprovado um grid
   de estreia/revanche nem corrigida a regressão A6C5D192. O torneio principal
   não foi alterado.
6. **Resultado, abandono e revanche — bloqueados pela ausência de estado de
   estreia.** `Race::CompleteRace` aplica as regras nativas de dinheiro e
   pontos. Ao abandonar, `CompleteRace(const Results*)` também sintetiza
   posições para jogadores que não terminaram; por isso, não deve ser usado
   isoladamente como sinal de vitória oficial. O texto do pedido exclui
   recompensa no abandono, mas a aplicação dos prêmios monetários nativos a
   resultados sintéticos não foi redefinida: alterar esse comportamento sem
   confirmar a regra aprovada arriscaria mudar a economia.
7. **Exclusivo persistente e garagem por campanha — não implementados.**
   `CampaignCarOwnership` oferece `ReserveReward` e `Acquire`, e
   `Garage::GrantRewardCar` é idempotente para uma oferta `RewardOnly`, mas
   não há chamadas ao grant no código atual nem inicialização da reserva por
   piloto. `GarageFrame::UpdateCarList` trata `axel` como disponível; isso não
   satisfaz o bloqueio antes da vitória. A posse dessa classe é estado em
   memória; `SaveGame` deixa `SaveGarage` comentado, e `SavePlayer` não grava a
   lista de carros adquiridos. Nenhum save real foi lido ou alterado.
8. **Prova da pista do Axel — bloqueada.** O documento de pista identifica
   `Data/Map/World1/map1.r3dMap` como referência de Intária para uma cópia
   isolada, não como Fundição de Voltaris. Registra que o editor não foi
   executado e não comprova carregamento da cópia, largada, colisões, voltas
   ou adversários. Nenhuma pista foi criada/alterada e nenhuma física foi
   modificada.
9. **Textos, interface, áudio e créditos — verificação parcial.** Os oito
   planetas 3D têm autores, fontes e licença listados no README; os modelos de
   carros de prévia têm autor/licença/fonte desconhecidos em
   `assets/ui/character-selection/vehicles3d/README.md`. Esses modelos não
   podem ser incluídos em pacote distribuível sem comprovação de direitos.
   Não houve revisão integral de localização, unidades, sons ou comportamento
   em runtime; a HUD aprovada foi preservada, sem alterações.
10. **Isolamento e publicação — preservados.** A worktree estava limpa no
    início e está na revisão-base solicitada. A pasta principal permaneceu
    intacta; nenhum save foi tocado; não houve build, jogo, aceite de QA,
    Scrum, commit, push, merge ou deploy.

## Evidências e validação executadas

- Inspeção de fonte em `PilotCatalog.cpp`, `Race.cpp`, `RaceMenu2.cpp`,
  `Player.cpp`, `GameMode.cpp` e `CampaignCarOwnership.h`.
- Leitura dos documentos da pasta principal: `ROADMAP.md`, `CHECKLIST.md`,
  `docs/criterio-recompensa-estreia.md`,
  `docs/campanha-por-piloto-matriz-proposta.md` e
  `docs/estreia-pistas-base.md`.
- GitNexus indexado para esta worktree e esta revisão (45.333 nós, 64.938
  relações, 349 fluxos declarados). O índice reportou truncamento de fluxos e
  indisponibilidade da extensão FTS; impactos UNKNOWN foram tratados como
  inconclusivos e confrontados com busca textual. A cópia `RIF003-draft` não
  foi usada como substituta da fonte.
- Memória física livre observada antes de qualquer teste: aproximadamente
  7,6 GB (acima do piso de 500 MB). Nenhum teste/build foi iniciado; a memória
  deve ser verificada novamente antes da próxima execução.
- Não foi encontrada suíte automatizada pelo padrão de arquivos de teste
  consultado. Não houve compilação, execução do jogo/editor ou captura; não há
  evidência dinâmica para declarar qualquer fluxo validado nesta worktree.

## Dependências para completar sem inventar

1. Aprovar os oito vínculos restantes de ID nativo exclusivo, além de confirmar
   `axel`, e indicar o que deve aparecer como carro exclusivo na garagem sem
   permitir compra/equipamento antes da vitória.
2. Aprovar a fonte, autoria e licença de cada um dos nove carros de prévia e
   da representação de Rox Z-7, ou indicar recursos existentes com direitos
   demonstrados.
3. Disponibilizar as oito pistas restantes e confirmar a pista final de
   Voltaris. Para Axel, fornecer/autorizar um runtime descartável que permita
   executar o editor nativo e validar a cópia sem escrever na baseline.
4. Confirmar se a recompensa por dinheiro em um abandono permanece exatamente
   a consequência nativa do resultado sintético ou se há regra oficial distinta.
5. Confirmar como o NPC apresenta o saldo inicial sem criar financiamento,
   crédito ou valor duplicado.

Até essas dependências serem resolvidas, a implementação integrada e os testes
solicitados de Axel + outro piloto, vitória/derrota/abandono/revanche,
persistência, garagem e regressão do torneio permanecem pendentes. Este
documento é um registro de desenvolvimento, não um roteiro de QA formal nem
um aceite.

## Atualização da inspeção na `main` integrada — 13/12/2026

Esta atualização complementa a inspeção histórica acima; não altera seu escopo
nem representa aceite. A pasta ativa está na branch `main`, revisão
`cf37006ec9169879b5b9555bc5af5936e1219e8b`, com alterações locais preexistentes
de integração. Nenhuma delas foi descartada.

### Gate visual da primeira visita

Na versão integrada, `AngarFrame::HomeOnly()` em
`src/Rock3dGame/source/game/RaceMenu2.cpp` retorna `false` assim que
`Race::HasConfiguredCampaignDebut()` encontra uma rota. Para o Axel, isso
desvia da condição de primeira visita (planeta/volta iniciais, passe B e sem
campeão) antes da compra. `Race::RegisterCampaignDebutPurchase()` só marca a
estreia como pendente após a compra; portanto, no estado inicial, pendente e
concluída são ambos falsos e o menu pode exibir/permitir o fluxo nativo em vez
de manter o planeta natal como único desbloqueado.

Uma correção precisa distinguir esse estado inicial da estreia já concluída:
reutilizar apenas `HasConfiguredCampaignDebut()` não basta, e manter o gate
somente por posição da campanha pode voltar a bloquear o jogador depois da
vitória. `Race` persiste os estados pendente/concluída, mas não expõe atualmente
um getter público de conclusão. Não alterei o C++: o GitNexus MCP disponível
lista apenas `RiffshotRacing` e `RIF003-draft`, sem índice da `main` ativa; a
tentativa de impacto para o caminho ativo foi recusada por repositório não
indexado. A análise estática local identificou o trecho, mas não substitui o
impacto obrigatório antes de editar símbolo compartilhado.

### Grid de estreia e revanche

O caminho continua bloqueado por falta de vínculos aprovados, não por ajuste
seguro de contagem. A configuração nativa de Intária tem cinco slots de IA:
`scMardock` usa `manticoraBoss`, e os quatro restantes usam carros de torneio.
O catálogo tem nove pilotos, mas os outros oito ainda não têm `vehicleId`
nativo aprovado. Não atribuí carros por aproximação, não dupliquei pilotos nem
alterei a capacidade de seis participantes, a IA ou o torneio principal.

### Limites desta atualização

- Nenhum fonte C++ foi editado; nenhum build, jogo, save, executável, DLL ou
  mapa foi aberto ou alterado.
- QA funcional e aceite continuam com a Infinity; o documento não marca a
  etapa como concluída.
- `git diff --check` foi executado; apontou somente avisos preexistentes de
  conversão LF/CRLF em arquivos modificados da integração.
- Não houve commit, push, merge, deploy ou publicação.
