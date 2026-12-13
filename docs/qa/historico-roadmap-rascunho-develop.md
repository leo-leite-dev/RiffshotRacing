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

**Campanha por piloto (planejada):** planeta natal e carro exclusivo por piloto. Na seleção, mostrar o exclusivo do piloto escolhido. Na loja da campanha, listar todos os carros exclusivos de todos os pilotos, independentemente de quem foi escolhido. Exibir os exclusivos bloqueados, sem compra nem uso antecipado; o saldo inicial serve para comprar um carro comum. Depois da vitória na estreia, liberar como prêmio apenas o exclusivo do piloto escolhido; os demais continuam bloqueados. A estreia acontece numa pista do planeta natal. Ao perder, o jogador mantém o carro comprado e pode tentar de novo. Ao vencer, recebe uma única vez o carro exclusivo daquele piloto, com persistência no save. Reaproveitar uma tela existente. Primeiro validar uma pista adaptada pro Axel com o editor do Motor Rock; só depois avaliar circuitos feitos do zero. Ver subtarefas no Checklist.

### Pista de teste do Axel
Provar o fluxo nativo em uma cópia antes de construir as pistas definitivas. Ver [referência técnica](docs/estreia-pistas-base.md). O Checklist separa loja/estreia, pista e revanche/recompensa.

## Etapa 7/8 · Candidato Windows e performance — trabalho paralelo, aceite após integração

Montar um único candidato estável; reproduzir a mesma corrida em FHD e QHD. **Saída:** prova de resolução interna, tempos de quadro, FPS/1% low, configuração, GPU e artefatos de medição. QHD nativo/120 FPS é meta, não resultado. Disponibilização externa só se decidida e após conferência de licença dos assets e dependências. Multiplayer, se for liberado, exige uma trilha própria de comportamento e rede.

## Etapa 8/8 · Viabilidade web — não iniciada como porte

Comparar as alternativas e os riscos de substituir dependências sem mudar o gameplay. **Saída da viabilidade:** recomendação de arquitetura, inventário, restrições de licença e decisão. Só após aprovação criar prova isolada com corrida real, input, áudio, persistência e equivalência; manter o Windows como referência.



### Prova técnica web
Fazer uma prova isolada de renderização, carregamento de assets, teclado e toque. Conferir num navegador de computador e num navegador móvel; registrar arquitetura, licenças, limitações e decisão. A corrida jogável será confirmada na etapa 10, sem repetir ensaio.

## Etapa 9/10 · Porte web jogável
Após a prova técnica, montar uma candidata local com seleção, largada, corrida, chegada e resultado. Cobrir renderização, áudio, teclado, toque e persistência de teste. Preservar física, IA, regras e dirigibilidade da referência Windows. Não trocar o executável do Conectar nem publicar nesta etapa.

## Etapa 10/10 · QA Testes · Navegador e celular
Validar a mesma candidata numa corrida completa em navegador desktop e móvel. Conferir controles, HUD, áudio, resultado e save após recarga, além de FPS, tempo por quadro e memória nos aparelhos-alvo. Comparar com Windows e registrar versão, evidências e limitações. Publicação e app nativo não fazem parte desta aprovação.

## Ordem de execução recomendada

**Agora:** validar o Axel em pista sem mudar a física oficial. A HUD aprovada do Car Selection e o pacote do Axel já estão na main (25875215). **Depois:** estabilizar e ligar o Race Hub, ensaiando o primeiro ciclo completo. **Só então:** medir o candidato em FHD/QHD, expandir campanha e avaliar web.

**Critério de passagem:** código presente não é aceite. Cada linha do checklist precisa de resultado, data, commit/build, modo/arquivo de evidência e condição pendente. Deixar explícito: concluído, implementado sem aceite, parcial, bloqueado ou planejado. Não usar percentual somando tarefas de naturezas diferentes.

**Numeração:** esta proposta agrupa o trabalho de outro jeito. Se for adotada, manter no histórico a numeração antiga (ex.: 5.4.3 em Vehicles e 4.5 no laboratório de planetas), em vez de reescrever referências passadas.
