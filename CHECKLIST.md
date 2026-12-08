# RIFFSHOT RACING V2 · Checklist

Atualizado em 05/12/2026 com a auditoria da main em `dd31f964`, worktrees e registros de QA. Uma caixa marcada afirma só o que está escrito nela. O [Desenvolvimento](ROADMAP.md) guarda a estratégia e os critérios de passagem.

## Etapa 1/8 · Baseline Motor Rock

**Objetivo:** preservar uma referência jogável do Motor Rock.
**Status:** concluída localmente pelo aceite manual de 28/11.
- [x] Motor Rock compilado e aberto; jogabilidade da baseline aceita pelo proprietário.
- [x] Origem e pré-requisitos da baseline documentados.

## Etapa 2/8 · V2 independente

**Objetivo:** build Windows identificável e teste isolado.
**Status:** concluída; descoberta dos caminhos e save isolado verificados no Windows.
- [x] Build independente relatada e abertura do V2 confirmada pelo proprietário (28/11).
- [x] Ferramentas de execução e captura multi-worktree na main (`acee3260`).
- [x] Reproduzir a build limpa do candidato atual e guardar commit, preset, log e hash.

Evidência (Normandy, 05/12/2026): candidato `dd31f964`, preset `msvc-x86-physx283-release`, build 136/136. SHA-256 do executável: `CD7DBA0CDC0F01FAFFC7F25991BAB3340375C490E1F51CDEAAA3E6F309B95FCC`. Log local: `build-direct-20261205.log`. Não comprova isolamento em execução.

- [x] Inventariar caminhos dos saves/configurações e provar isolamento em execução.

Evidência (Infinity, 05/12/2026, Performance): executável e DLLs da worktree conferidos por SHA-256 com a cópia de QA existente. Chegou a game init menu e fechou normalmente. A cópia em teste registrou sua própria atividade; hashes de user.xml, dados/arquivos verificáveis em Profile e appLog.txt permaneceram iguais na main, no runtime original do Performance e no segundo sandbox (ausências também foram checadas). Configuração: user.xml no runtime; campanha: Profile/<nome>.xml no runtime. Campanha de QA iniciada, compra fictícia do Marauder por 18.000, saída pelo menu e save profile4.xml gerado. Após encerrar e iniciar um novo processo, Continuar restaurou o Marauder e o saldo de 2.000. SHA-256 do save: 90F35A44FB935A27DF4845D26DBE043EBE18B6F9F9B2AE8F67FC2CF431868934. Configurações e saves dos três runtimes protegidos permaneceram idênticos após fechar. Não é teste de corrida nem de desempenho.

## Etapa 3/8 · Menu e pilotos

**Objetivo:** concluir navegação do menu à escolha de piloto sem mudar gameplay.
**Status:** menu aprovado visualmente na rodada histórica; seleção implementada, regressão aberta.
- [x] Visual do menu principal aprovado na rodada de 28/11.
- [x] Catálogo inicial de nove pilotos integrado à main (`98dfdbcb`).
- [x] Prévias 3D e interface de habilidades adicionadas à main (`dd31f964`).
- [ ] Testar Opções, Créditos, Saída, Voltar, teclado e foco no candidato Windows.
- [ ] Conferir os nove pilotos, Confirmar/Voltar e persistência/migração da seleção; manter bônus informativos.
- [ ] Validar ou separar as origens e assets ainda pendentes, incluindo o planeta do Rox Z-7.

## Etapa 4/8 · Car Selection e Axel

**Objetivo:** garagem/loja fiel à referência e Axel visualmente correto em pista.
**Status:** HUD aprovada e publicada na main; validação do Axel em pista ainda aberta.
- [x] Loja e pacote inicial do Axel integrados à main (`823490ac`).
- [x] Topo e rodapé da HUD bordô aprovados na rodada registrada.
- [x] HUD aprovada publicada na main (25875215); build passou. O aceite visual foi pelo Conectar, não por nova abertura da main.
- [x] Giro das rodas observado na variante de teste; apoio dos pneus aprovado na garagem.
- [ ] Laterais até a borda, sem esticar arte nem adicionar fundo preto; conferir dados nos encaixes.
- [ ] Testar compra, saldo insuficiente, equipar, trocar cor, voltar e reabrir perfil descartável.
- [ ] Confirmar Axel escolhido na pista, giro e esterço, folga/apoio, para-lamas nas duas diagonais e pouso.
- [x] Pacote do Axel com quatro rodas na main. Altura e amortecimento experimentais ficaram limitados ao modo QA (25875215); o teste completo em pista permanece acima.

## Etapa 5/8 · Race Hub e ciclo de corrida

**Objetivo:** fechar o primeiro percurso jogável completo numa mesma versão Windows.
**Status:** implementação local; fluxo integrado sem aceite.
- [x] Procedimento de validação isolada para o Race Hub documentado na worktree.
- [ ] Validar entrada pós-loja, HUD superior/inferior, estados dos controles e valores reais.
- [ ] Conciliar mudanças comuns de CarSelection/RaceHub em integração dedicada, sem substituir arquivos inteiros.
- [ ] Testar menu → piloto → garagem → Race Hub → evento → corrida completa → resultado → retorno → reabertura.
- [ ] Confirmar disponibilidade/bloqueio e recompensa/desbloqueio uma só vez, com perfil descartável.

## Etapa 6/8 · Campanha e qualidade visual

**Objetivo:** ampliar o ciclo aprovado, preservando os sistemas nativos.
**Status:** laboratório de assets parcial; campanha e regressão ainda abertas.
- [x] Comparação do laboratório de veículos chegou a largada, aceleração, esterço e frenagem nas duas cópias. Sem prova de equivalência completa.
- [ ] Validar casos de campanha e persistência, e completar comparação de comportamento com a baseline.
- [ ] Revisar textos, acentos, nomes dos pilotos, unidades e os estados COMPRAR/EQUIPAR.
- [ ] Inventariar procedência e créditos; deixar fora da distribuição assets sem direitos demonstrados.

## Etapa 7/8 · Candidato Windows e performance

**Objetivo:** medir um candidato integrado e reproduzível.
**Status:** abertura em janela QHD registrada; QHD interno e 120 FPS ainda não comprovados.
- [x] Smoke posterior chegou ao menu em janela 2560×1440. Não é teste de resolução interna.
- [ ] Rever a integração do Performance com a base estável; validar FHD/QHD no mesmo percurso.
- [ ] Registrar resolução interna/backbuffer, refresh, FPS, 1% low, frame time, GPU e evidências.
- [ ] Comparar qualidade de imagem mantendo configuração reproduzível; depois decidir sobre distribuição e multiplayer.

## Etapa 8/8 · Viabilidade web

**Objetivo:** avaliar uma versão web que preserve a referência Windows.
**Status:** inventário e proposta revisados; sem versão web jogável.

Ver [auditoria de viabilidade web](docs/viabilidade-web.md). Próximo gate: prova local do renderer antes da primeira corrida.
- [x] Inventariar renderer, física, áudio, input, arquivos, saves, rede e dependências.
- [x] Propor arquitetura e critérios de equivalência; aprovar antes de criar uma prova isolada.
- [ ] Validar uma corrida de verdade no navegador antes de propor substituir a referência Windows.
