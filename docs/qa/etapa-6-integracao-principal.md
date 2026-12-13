# Etapa 6 — integração da estreia na linha principal

Decisão de Leonardo em 08/12/2026: levar as mudanças úteis da prévia para a principal, sem manter uma linha de desenvolvimento paralela nem criar novas cópias. RIF-002 (Yen) é um bug de loja que deve chegar à mesma versão após QA; não é exclusivo da prévia. A Infinity faz QA e coordena o Scrum; integração de código pela responsável, não pela Infinity.

## Origem e destino conferidos

- Principal local: branch main, ea48012a8330bc87ae7673970bd47abdb1e5881f, sem alterações locais pendentes na leitura. Tem um commit próprio de Performance e Car Selection; não pode ser descartado por reset.
- Principal aprovada no remoto: origin/main, 9f93bdf4035a50403b3202e1417757be857a7052, seis commits do lado remoto. Prévia de merge sem alterações mostrou divergências em CHECKLIST.md e RaceMenu2.cpp. Conciliar manualmente e manter a HUD da etapa 5 aceita.
- Develop: 7e8c8da4cea0dbae4c14813780e1fcd1bde3f0fb, com alterações locais em andamento da Yen (RIF-002). Não fazer stash/reset/rebase, nem escrever nessa árvore de código enquanto ela estiver trabalhando.
- Prévia da estreia: mudanças locais não commitadas em Race.cpp e RaceMenu2.cpp, a partir do mesmo 7e8c8da4. Não copiar a DLL ou os arquivos inteiros. O marcador .local de QA e a lógica provisória são de teste, não devem ir à versão principal. Preservar a evidência e a fonte existentes até a substituição verificada. Não gerar outra cópia.

## Ordem e critérios de aceite

1. Aguardar a entrega da Yen no mesmo RIF-002. Identificar revisão e arquivos exatos; validar compra normal de carro não possuído, carro possuído com preço riscado em vermelho e Comprar desativado, sem débito ou duplicação. O bug da persistência do prêmio da estreia continua item separado.
2. A responsável reconcilia o que é útil do commit local com a base remota aprovada e porta só os trechos aprovados da estreia, sem substituição de arquivos nem alterações de física, mapas, saves atuais ou deploy. Não levar para a principal o protótipo dependente do marcador de QA como se fosse implementação pronta.
3. Usar a área de teste já existente para a mesma revisão integrada. Em 720p e 1080p, verificar HUD, entrada e saída do Race Hub e retorno. Derrota mantém o exclusivo bloqueado; vitória concede só o exclusivo do piloto uma vez, sem compra e com persistência ao fechar/reabrir; primeira corrida separada do torneio conforme o checklist. Validar também o RIF-002 nessa revisão. Relatar o que já passou e o que não passou.
4. Só fazer da integração a versão principal de trabalho quando não houver regressão nessas provas; manter a referência aprovada intacta até a substituição. Não criar linha de desenvolvimento permanente duplicada, não publicar ou empurrar mudanças não relacionadas. Consolididação não equivale a aceite da etapa 6 nem autoriza saltar seu gate.


## Estado verificado e entrega da conciliação

- RIF-002 aprovado no mesmo cartão (ff1e5005-26ec-4447-a1c1-bf6e1d73c169), somente na candidata da Yen, DLL 36909cbffc9193796932b27aff9a4e6d74948f46733974b6b3b511643525c61a. Compra real do Marauder em 1080p: saldo de 20.000 para 2.000; nova compra inativa, preço riscado e saldo intacto. Dirtdevil não adquirido segue comprável. Sondas 720p/1080p cobrem posse, concessão e pedido repetido. Corrida real e persistência do prêmio não foram aprovadas por esse teste.
- Preparação da conciliação: compare a base comum 48a5a8e0d32742c66bc7605c2ccda4b132c10c5e, a main local ea48012a e origin/main 9f93bdf4. Em RaceMenu2.cpp priorize o layout da Divisão B e o início da corrida aprovados no remoto. Confira nas diferenças locais o enquadramento de CarFrame e o trabalho útil de Performance/CarSelection; não reaplique trechos equivalentes de GamersFrame e RaceMenu. Preserve o histórico dos dois lados do CHECKLIST.md. Na Develop, extraia a alteração de posse/loja separada dos trechos concorrentes de HUD em RaceMainFrame::OnAdjustLayout; não leve a sonda nem os marcadores .local para a principal.
- Entregue uma proposta de conciliação revisável, com os trechos e caminhos exatos, o que não deve entrar e o resultado de verificação sem alterar a principal. A etapa de aplicação na principal é separada; não faça merge, push, deploy, novo worktree, nova build ou alteração nos saves nesta preparação. Mantenha o cartão separado da prova do editor, do prêmio persistente e do embarque no torneio.


### Preparação assumida pela Infinity

O Leonardo retirou a preparação da Yen e pediu que a Infinity assuma o passo 2. O cartão de preparação anterior foi cancelado antes de qualquer envio. Não muda o RIF-002 aprovado nem o cartão do editor.

Comparação em 08/12: a main remota foi novamente verificada (9f93bdf4) no GitHub. Em RaceMenu2.cpp a seleção em CarFrame::SetCar no local adiciona AxelVisualFit (quatro rodas, ajuste visual), mas RaceMainFrame::OnAdjustLayout no local perderia o espaçamento e os tamanhos aprovados para a Divisão B. Mantenha o trecho aprovado do remoto. Em ResourceManager.cpp, mantenha com ele os cinco registros RaceHubChampionValueHD, RaceHubChampionValueLow, RaceHubChampionTextLow, RaceHubChampionTextFHD e RaceHubChampionTitleFHD. Combinar o layout aprovado com os recursos antigos causou a falha de fonte já observada; esses arquivos formam um conjunto. A lista de assets do Axel e as ferramentas de Performance de ea48012a permanecem separadas dos ajustes de loja e campanha.
