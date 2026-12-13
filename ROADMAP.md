# RIFFSHOT RACING V2 · Desenvolvimento

**Atualização de 05/12/2026, após auditoria autorizada.** O [Checklist](CHECKLIST.md) guarda tarefas e evidências. Para consultar o histórico anterior à reorganização, use `git show 98dfdbcb:ROADMAP.md`. Esta revisão não autoriza integração, mudanças de gameplay nem publicação.

**Resultado:** primeiro uma versão Windows jogável que preserve o comportamento do Motor Rock; depois, uma decisão fundamentada sobre a versão web. O V1 é referência visual e de fluxo, não fonte de física, regras, IA, armas, economia ou progressão.

## Etapa 1/8 · Baseline original — concluída localmente

Preservar o Motor Rock como referência observável. **Saída:** aceite manual e origem documentados. Licenças e distribuição continuam sendo verificações próprias, não parte da aprovação do teste local.

## Etapa 2/8 · V2 independente e verificável — aceito para avançar

Manter build Windows, dependências e perfil de teste isolado. **Saída:** uma build identificada e reprodutível, com inventário de arquivos que o jogo lê/escreve e comprovação de que saves e configs de teste não são compartilhados com o original nem entre worktrees.

## Etapa 3/8 · Menu e pilotos — implementado, regressão aberta

Fechar um percurso curto do menu à seleção de piloto, preservando navegação nativa, retorno e dados informativos. **Saída:** validar menu/submenus, seleção dos nove pilotos, confirmação/voltar e reabertura do perfil. A identidade de Rox Z-7 e os assets faltantes são um item explícito, não bloqueio invisível.

## Etapa 4/8 · Car Selection e Axel — loja aprovada na main; validação em pista aberta

Entregar uma garagem/loja utilizável e fiel à referência bordô; terminar um Axel jogável sem trocar a regra de compra ou a física nativa por acidente. **Saída:** aceite visual das duas laterais e encaixes; compra/equipamento, cor, persistência e carro correto em corrida. Para o Axel, validar quatro rodas, contato com o solo, forros em diagonais, esterço e pouso. Ajustes de suspensão/checkpoints 3D podem continuar em trilha experimental, não entram automaticamente.

## Etapa 5/8 · Race Hub e ciclo de corrida — em trabalho local

Integrar HUD e navegação pós-loja em blocos pequenos. **Saída:** no mesmo binário e perfil descartável, testar evento disponível e bloqueado; completar corrida, resultado e retorno; verificar recompensa/progresso uma vez e após reabrir. Manter o fluxo nativo e usar uma pista/evento do Motor Rock que esteja disponível, sem pressupor mapa do V1.

## Etapa 6/8 · Campanha, qualidade visual e assets — após o primeiro ciclo

Ampliar integração da campanha: regras de desbloqueio, recursos visuais, controle de textos e identidade. **Saída:** comparar casos representativos com a baseline; documentar procedência/créditos, remover embalagem de conteúdo sem direitos demonstrados, validar HUD, interface, áudio e regressões. Não reabrir sistemas já aceitos sem motivo verificável.

**Campanha por piloto (planejada):** planeta natal e carro exclusivo por piloto. A estreia começa no planeta natal com veículo provisório bancado por um NPC; o resultado da corrida libera o carro do piloto conforme regra a definir. Primeiro validar uma pista adaptada pro Axel com o editor do Motor Rock; só depois avaliar circuitos feitos do zero. Ver subtarefas no Checklist.

**Tela Planetas (funcional):** apresentar todos os planetas originais do jogo e os natais dos pilotos jogáveis. Na primeira visita, o planeta natal do piloto escolhido aparece primeiro, selecionado e como único desbloqueado; os demais aparecem com cadeado. Resultado, prêmios e rota da estreia mantêm as regras já validadas. Critério da etapa 6, sem redesign nem liberação das tarefas de pista.

**Planetas natais (arte do menu):** criar uma representação para cada um dos nove pilotos jogáveis, inspirada na descrição do personagem e no estilo dos planetas originais. Reutilizar o modelo, a moldura e os recursos do próprio jogo; manter os seis planetas originais e não aguardar imagens externas. Esta entrega não cria pistas nem altera as regras da campanha.

**Planetas natais na seleção de piloto:** substituir a prévia antiga de cada um dos nove pilotos pela mesma representação exibida em Viajar. Manter retratos, molduras, comandos e fluxo de seleção; não alterar desbloqueios, pistas nem saves. QA: conferir os nove vínculos e comparar o mesmo planeta nas duas telas.

- [ ] Na estreia e na revanche, usar o carro do piloto escolhido pelo jogador e todos os demais pilotos jogáveis, cada um no próprio carro. Reservar o chefe e seu carro para o campeonato principal. Candidata A6C5D192: a corrida herda o slot 1 de Intária (`scMardock`/`manticoraBoss`) antes de renomear os rivais. Corrigir só a montagem desses dois grids, sem alterar o torneio global, e validar a capacidade para todos.

**Andamento da etapa 6 (13/12):** a Normandy integrou na main o fluxo inicial do Axel: compra, estreia, derrota/revanche e prêmio exclusivo persistente no código. Build e QA continuam pendentes; o Conectar mantém o executável anterior. O grid de rivais, a expansão aos demais pilotos, pistas/IDs aprovados e a regressão visual não foram marcados como concluídos.

## Etapa 7/8 · Candidato Windows e performance — trabalho paralelo, aceite após integração

Montar um único candidato estável; reproduzir a mesma corrida em FHD e QHD. **Saída:** prova de resolução interna, tempos de quadro, FPS/1% low, configuração, GPU e artefatos de medição. QHD nativo/120 FPS é meta, não resultado. Disponibilização externa só se decidida e após conferência de licença dos assets e dependências. Multiplayer, se for liberado, exige uma trilha própria de comportamento e rede.

## Etapa 8/8 · Viabilidade web — não iniciada como porte

Comparar as alternativas e os riscos de substituir dependências sem mudar o gameplay. **Saída da viabilidade:** recomendação de arquitetura, inventário, restrições de licença e decisão. Só após aprovação criar prova isolada com corrida real, input, áudio, persistência e equivalência; manter o Windows como referência.

## Ordem de execução recomendada

**Agora:** validar o Axel em pista sem mudar a física oficial. A HUD aprovada do Car Selection e o pacote do Axel já estão na main (25875215). **Depois:** estabilizar e ligar o Race Hub, ensaiando o primeiro ciclo completo. **Só então:** medir o candidato em FHD/QHD, expandir campanha e avaliar web.

**Critério de passagem:** código presente não é aceite. Cada linha do checklist precisa de resultado, data, commit/build, modo/arquivo de evidência e condição pendente. Deixar explícito: concluído, implementado sem aceite, parcial, bloqueado ou planejado. Não usar percentual somando tarefas de naturezas diferentes.

**Numeração:** esta proposta agrupa o trabalho de outro jeito. Se for adotada, manter no histórico a numeração antiga (ex.: 5.4.3 em Vehicles e 4.5 no laboratório de planetas), em vez de reescrever referências passadas.

## Bugs

- [ ] RIF-005: O bloqueio da primeira visita do Axel pode cair antes de comprar o carro. Evidência estática: AngarFrame::HomeOnly() em RaceMenu2.cpp; reprodução em jogo pendente. Aceite: preservar o bloqueio antes da compra, a estreia após comprar e a progressão após vitória e reabertura do save.
