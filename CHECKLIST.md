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
**Status:** QA funcional aprovado na Performance Windows em 05/12/2026. O planeta de Rox Z-7 fica no trabalho de assets, fora deste fechamento.
- [x] Visual do menu principal aprovado na rodada de 28/11.
- [x] Catálogo inicial de nove pilotos integrado à main (`98dfdbcb`).
- [x] Prévias 3D e interface de habilidades adicionadas à main (`dd31f964`).
- [x] Testar Opções, Créditos, Saída, Voltar, teclado e foco no candidato Windows.
Evidência parcial (Infinity, 05/12/2026, Performance, etapa 3): Opções abriu; Voltar retornou ao menu; Autores/Créditos abriu e Esc retornou; Sair encerrou normalmente (Exit no log). Foco do PID verificado antes de cada entrada. Setas e Enter também abriram Opções sem cursor sobre o menu. Não cobre todas as telas pelo teclado.
- [x] Conferir os nove pilotos, Confirmar/Voltar e persistência/migração da seleção; manter bônus informativos.
Montagem de QA com os nove pilotos: todos exibiram nome, retrato e planeta, incluindo Rox Z-7; nesta build a plataforma 3D ficou vazia. Ainda pendem cobertura de Confirmar/Voltar, comprovante de seleção escolhida após reabrir e migração com perfil antigo.
Performance com base 48a5a8e0 (05/12/2026): Axel Ryder e Neon Kira exibiram as previas 3D. Confirmar a Neon Kira, comprar o Marauder na partida de QA e voltar ao menu gravou gamerId=7; depois de fechar normalmente e reabrir, Torneio > Continuar mostrou Neon Kira, Marauder e saldo 2.000 no Race Hub. Ainda faltam a revisao das demais previas na build atual, Voltar na selecao e a migracao de perfil antigo.
Complemento na Performance: setas e Enter abriram Autores; Esc voltou ao menu. Enter sem foco no botao Voltar nao saiu dos creditos. Save de QA com ID legado 0 no formato do jogo abriu como Axel Ryder no Race Hub, com Marauder e saldo 2.000; o arquivo legado nao foi regravado. A continuidade voltou a apontar para a Kira, cujo save permaneceu identico.
Performance: Esc na selecao de pilotos voltou ao menu sem confirmar. Capturas da build atual mostram as previas de Axel, Neon Kira, Brok Thorn, Rox Z-7, Vyra, Dagger, Cyber Dragon e Drax. A previa do Leonard Lyon foi verificada na Performance: carro 3D e planeta visiveis. Com isso, os nove pilotos tiveram o veiculo conferido na build atual. O veiculo do Rox apareceu; Leonardo confirmou que o planeta dele ainda nao foi colocado.
Reteste pelo teclado (05/12/2026, 17h57 BRT): Leonard > Rox com seta direita > Leonard com seta esquerda funcionou. Esc logo depois da volta nao retornou ao menu nesse teste; o processo da Performance encerrou e o Windows registrou evento 1000, excecao 0xc0000005. Esc ja havia voltado ao menu em outra rodada. Causa ainda nao isolada. Hash do save da Kira permaneceu igual.
- [x] Separar o planeta de Rox Z-7 como conteudo pendente (integracao futura do asset), sem tratar como defeito de navegacao.
Reteste com a correcao local: Esc na previa parada de Axel e Esc apos Leonard > Rox > Leonard retornaram ao menu sem fechar o jogo. A Performance seguiu aberta e o save da Kira manteve o mesmo hash. O retorno da selecao passou a ocorrer no quadro seguinte, fora do processamento da tecla. A correção incluída nesta entrega é somente o retorno adiado de GamersFrame, sem mudanças na garagem, no Race Hub ou no gameplay.

## Etapa 4/8 · Car Selection e Axel

**Objetivo:** garagem/loja fiel à referência e Axel visualmente correto em pista.
**Status:** Etapa concluída por decisão do Leonardo em 06/12/2026. O último item foi encerrado por aceite manual, não por validação completa automatizada em pista.
- [x] Loja e pacote inicial do Axel integrados à main (`823490ac`).
- [x] Topo e rodapé da HUD bordô aprovados na rodada registrada.
- [x] HUD aprovada publicada na main (25875215); build passou. O aceite visual foi pelo Conectar, não por nova abertura da main.
- [x] Giro das rodas observado na variante de teste; apoio dos pneus aprovado na garagem.
- [x] Laterais até a borda, sem esticar arte nem adicionar fundo preto; conferir dados nos encaixes.
QA Performance (05/12/2026): HUD conferida em 1280 x 720 e 1920 x 1080 na copia descartavel. Molduras nas extremidades, garagem visivel e preco, saldo e atributos nos encaixes. QHD ainda nao foi conferido nesta rodada.
- [x] Testar compra, saldo insuficiente, equipar, trocar cor, voltar e reabrir perfil descartável.
QA da loja (05/12/2026): compra e equipamento do Marauder por 18.000, de um saldo de 20.000. A tentativa de comprar o Dirtdevil por 20.000 com saldo de 2.000 foi recusada. A cor azul apareceu no Race Hub; jogador, cor e saldo foram preservados ao fechar e reabrir pelo Torneio > Continuar. Nove arquivos de saves/configuracao reais mantiveram os mesmos hashes.
- [x] Confirmar Axel escolhido na pista, giro e esterço, folga/apoio, para-lamas nas duas diagonais e pouso.
QA do Axel (05/12/2026): compra gratuita e equipamento confirmados; o Axel entrou na largada a 1920 x 1080, mas as quatro rodas ficaram invisiveis, tambem observadas ausentes nas duas diagonais da loja. As quatro malhas V2 ja estavam presentes e iguais ao runtime Performance; o banco carregado ainda referenciava o arquivo legado de 138 bytes nos quatro encaixes. Giro, estercamento visual, apoio e pouso nao foram aprovados.
Reteste isolado do Axel com as quatro malhas V2 (05/12/2026, 18h54 BRT): a troca das referencias das quatro rodas, sem alteracao da fisica, restaurou as rodas visiveis na garagem/Race Hub em 1920 x 1080. Ao iniciar a corrida, a copia descartavel fechou antes da largada; o evento 1000 do Windows confirmou a excecao 0xc0000005 no PID 300. A carga em pista, giro, esterco, apoio e pouso seguem sem aceite. Nenhuma referencia foi alterada na instalacao do usuario.
QA Develop (06/12/2026): cópia de teste sem importação de perfil real, com binários da build aprovada (hashes conferidos), quatro referências das rodas V2 no db.xml e quatro cadastros de peças padrão no workshop.xml. Os verificadores confirmaram que não há ajustes restantes nesses oito vínculos e que nenhum outro registro foi alterado. O runtime abriu o menu e o atalho oficial chegou à Car Selection. A primeira fixture selecionou o Axel pela garagem nativa e chegou ao início do carregamento da pista, sem comprovar largada. O teste em pista não foi concluído nessa build; o encerramento da etapa foi uma decisão manual do proprietário, sem converter esse ensaio em aprovação técnica. A entrega preserva os modelos e a física já publicados em 25875215, sem as mudanças experimentais posteriores.
- [x] Pacote do Axel com quatro rodas na main. Altura e amortecimento experimentais ficaram limitados ao modo QA (25875215); o teste completo em pista permanece acima.

## Etapa 5/8 · Race Hub e ciclo de corrida

**Objetivo:** fechar o primeiro percurso jogável completo numa mesma versão Windows.
**Status:** concluída por aceite do proprietário. A pendência da HUD (RIF-001) foi validada nas duas resoluções.
- [x] Procedimento de validação isolada para o Race Hub documentado na worktree.
- [x] Validar entrada pós-loja, HUD superior/inferior, estados dos controles e valores reais.
- [x] Conciliar mudanças comuns de CarSelection/RaceHub em integração dedicada, sem substituir arquivos inteiros.
- [x] Testar menu → piloto → garagem → Race Hub → evento → corrida completa → resultado → retorno → reabertura.
- [x] Confirmar disponibilidade/bloqueio e recompensa/desbloqueio uma só vez, com perfil descartável.

QA da HUD (08/12/2026): o proprietário aprovou 1280 × 720. Em 1920 × 1080, o fluxo real Torneio novo → Axel Ryder → compra do Marauder → Race Hub mostrou piloto e carro corretos, saldo 2.000 (20.000 menos 18.000), divisão B, corrida 1 de 8, pontos 0 de 1.400 e atributos 6/40/62. O título e os valores ficaram dentro das molduras, sem sobreposição. O resultado usou a DLL 1F2E12CEBA9D559C776540BEB57AB0B8A96D0956959F3BA96FA7DC85CD6154F9; SHA-256 da captura de QA: 4d804ea523738b60356ea7a33c3e32ec22f44a3b183e8c10f9a959054b820070.

O proprietário confirmou o aceite anterior do ciclo de corrida, pódio, recompensa e reabertura e encerrou a etapa com o reteste da HUD. Esses ensaios de ciclo não foram repetidos integralmente na build desta última captura.

A entrega corrige somente a HUD superior da Divisão B e adia o início da corrida offline até o fim do processamento do clique. Não leva mudanças experimentais de física, assets do Axel nem ferramentas de performance.

## Etapa 6/8 · Campanha e qualidade visual

**Objetivo:** ampliar o ciclo aprovado, preservando os sistemas nativos.
**Status:** laboratório de assets parcial; campanha e regressão ainda abertas.
- [ ] Inventariar procedência e créditos; deixar fora da distribuição assets sem direitos demonstrados.

### Abertura da campanha por piloto (planejamento)
- [ ] Definir para cada piloto o planeta natal, o veículo exclusivo e o circuito da estreia.
- [ ] Planejar o NPC que banca o veículo provisório e o fluxo oferta → compra → primeira corrida no planeta natal.
- [ ] Definir o critério da estreia que libera o carro exclusivo do piloto, com recompensa única e possibilidade de tentar de novo. Confirmar no save ao reabrir.
- [ ] Provar o editor de mapas numa cópia de pista do Motor Rock para o planeta do Axel: reaproveitar modelos compatíveis, mudar o traçado e validar largada, colisões, voltas e adversários.
- [ ] Só depois da prova, avaliar pista própria do zero e replicar a abertura para os demais pilotos.

### Tarefas pendentes preservadas da Develop
- [ ] Implementar a escolha do piloto e a exibição do carro exclusivo na seleção, sem disponibilizar esse carro para venda ou uso antes da vitória.
- [ ] Implementar a compra de um veículo disponível com o saldo inicial e encaminhar a estreia para a pista do planeta natal do piloto, reaproveitando uma tela existente.
- [ ] Exibir todos os planetas na tela Planetas (originais do jogo e natais dos pilotos jogáveis). Abrir com o planeta natal do piloto escolhido em primeiro e selecionado; antes da estreia, apenas ele fica desbloqueado. Exibir os demais com cadeado, sem permitir entrada. Validar com Axel e outro piloto; reutilizar a HUD e o catálogo existentes sem mudar física, rotas, prêmios ou regras depois da corrida.
- [ ] Criar uma pista própria por planeta após a prova do Axel, com assets de procedência comprovada e sem modificar a física.
- [ ] Implementar derrota sem prêmio nem perda do carro comprado; permitir voltar à mesma corrida e tentar novamente.
- [ ] Implementar a vitória com desbloqueio do veículo exclusivo do piloto uma única vez, persistido no save.
- [ ] Adicionar o botão provisório Garagem à esquerda e exibir somente os carros já adquiridos pelo jogador na campanha atual, incluindo carros comprados e prêmios persistidos.

### Entregue em desenvolvimento — estreia do Axel na main

- [x] Compra inicial e encaminhamento para a estreia do Axel reaproveitando o fluxo atual.
- [x] Rota do Axel aponta para Voltaris quando o mapa existe, com Fundição como pista de teste.
- [x] Resultado da estreia do Axel com derrota sem carro-prêmio e opção de revanche.
- [x] Vitória do Axel com concessão única do carro exclusivo e leitura/gravação da posse no código da campanha.
- [x] Integração do recorte do Axel na main, preservando a seleção, o carrossel, a HUD, os retratos e as artes atuais.

**Situação:** implementado no código, sem aceite. A build do Conectar não foi substituída. As tarefas completas que abrangem outros pilotos, pistas ou validação continuam abertas.

### QA / Testes

- [x] Comparação do laboratório de veículos chegou a largada, aceleração, esterço e frenagem nas duas cópias. Sem prova de equivalência completa.
- [ ] Validar casos de campanha e persistência, e completar comparação de comportamento com a baseline.
- [ ] Revisar textos, acentos, nomes dos pilotos, unidades e os estados COMPRAR/EQUIPAR.
- [ ] Verificar a conciliação da principal do Riffshot (Infinity): preservar a HUD aprovada e o trabalho local; separar RIF-002 e os trechos validados da estreia. Sem nova cópia, merge ou publicação nesta preparação.
- [ ] Validar, na build da revisão integrada, compra, derrota ou abandono, revanche, concessão única do prêmio e reabertura do save de teste.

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

### Prova técnica web já prevista
- [ ] Preparar uma prova isolada de renderização, carregamento de assets, teclado e toque, sem substituir a versão Windows.

## Etapa 9/10 · Porte web jogável
**Dependência:** prova técnica e arquitetura da etapa 8 aprovadas.
- [ ] Implementar uma candidata local que rode uma corrida completa no navegador, da seleção ao resultado.
- [ ] Implementar teclado, toque, áudio e persistência de teste preservando física, IA e regras do Windows.
- [ ] Entregar a candidata e seu identificador pro QA sem mudar o Conectar nem publicar.

## Etapa 10/10 · QA Testes · Navegador e celular
**Dependência:** candidata jogável entregue na etapa 9.
- [ ] Validar a mesma candidata em corrida completa no navegador desktop com teclado e no navegador móvel com toque.
- [ ] Verificar HUD, áudio, resultado, recarga e save descartável nos dois ambientes.
- [ ] Medir FPS, tempo por quadro e memória nos alvos combinados e comparar as regras da corrida com Windows.
- [ ] Registrar versão, aparelhos, navegadores, evidências e limitações. Regressão ou teste obrigatório pendente bloqueia o aceite.

## Bugs

- [x] RIF-001: Race Hub em 1280×720: os valores de dinheiro, corrida e pontuação necessária encostam ou sobrepõem os rótulos na HUD superior. Repro: Torneio > comprar Marauder > Race Hub. Aceite: legível em 1280×720 e 1920×1080, sem mudar molduras, valores reais, economia ou navegação.
- [ ] RIF-003: Ao sair normalmente pelo menu, a candidata C24BC32C/C68256E3 encerra com 0xC0000005 em Rock3dGame.dll. Evidência: 20261209-cadeado-axel-runtime-C24BC32C.md. Aceite: saída normal após abrir loja, em 720p e 1080p, sem erro ou evento de falha; perfil de QA reabre íntegro. Não alterar física, saves reais ou build em uso.
- [ ] RIF-004: Depois de comprar o Marauder na estreia do Axel, Voltar em Voltaris reabre a mesma tela. Aceite: Voltar leva ao menu da campanha, exibe saldo de R$ 2.000 e permite salvar e sair sem correr. Reabrir o perfil descartável preserva o carro, o saldo e a estreia pendente. Evidência: 20261210-EB0D6AF1-qa-preco-e-retorno.md.
