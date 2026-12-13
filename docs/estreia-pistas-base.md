# Pista de teste do Axel — referência técnica da etapa 6

Objetivo: provar, numa cópia local, o mesmo fluxo de construção e carregamento de pistas que o Motor Rock usa. Esta é uma referência de teste, não uma pista definitiva, e não aprova licenças para redistribuição.

- Build Windows de QA aprovada do RIF-001: o catálogo `bin/Release/tournamet.xml` referencia os arquivos `.r3dMap` e o número de voltas por corrida. A pasta `bin/Release/Data/Map` contém 95 mapas; o catálogo referencia seis mundos.
- Referência inicial: `Data/Map/World1/map1.r3dMap` (91.063 bytes; SHA-256 `41B8FDBBB59C2C5C802762D327EAD6576688B6501CF09D8665D273CABD5321E4`). No catálogo: `scIntaria`, `wtWorld1`, quatro voltas. Não é a pista definitiva de Voltaris.
- O editor nativo está em `src/MapEditor`; `MapEditorDoc.cpp` abre com `World::LoadLevel` e salva com `World::SaveLevel`. Antes de adaptar o traçado, abrir uma cópia, salvar com outro nome e confirmar que o jogo carrega a cópia com o mesmo cenário, largada, colisões, adversários, checkpoints e contagem de voltas. O editor ainda não foi executado nesta rodada.
- O banco local da build contém os IDs `axel` e `marauder`. Eles são IDs de runtime disponíveis para referência e não definem automaticamente a compra ou recompensa da campanha. Não trocar o catálogo nem os saves aprovados.
- `PilotCatalog.cpp` contém os seguintes candidatos de origem visual: Axel Ryder (voltaris), Neon Kira (nyra-7), Brok Thorn (thorgar), Leonard Lyon (kaelith), Rox Z-7 (solkar), Vyra Noctis (noctis-prime), Dagger Raven (eclipsis), Cyber Dragon (drakoryn) e Drax Maré (tidaris). A associação definitiva de todos os carros e circuitos ainda precisa ser demonstrada, não inferida dos arquivos de prévia.
- Não redistribuir assets sem procedência comprovada. Não mexer na física, IA, regras, versão aprovada do Windows, nem criar tela nova.


## Integração das pistas no pacote da etapa 6

O catálogo apresenta os nove pilotos e suas origens, mas a estreia jogável atual só está ligada ao Axel. A Fundição do Axel é prova de implantação do traçado, não comprovação dos outros oito circuitos. Uma textura de planeta ou uma prévia de carro não deve habilitar largada ou distribuição.

1. Reusar o mesmo fluxo de Planetas. Dar à estreia um registro por piloto com origem, pista local, voltas e identificador do carro exclusivo. Só oferecer “Iniciar estreia” quando a configuração do piloto e seus assets estiverem disponíveis. Não adivinhar IDs a partir do nome de uma pasta de prévia.
2. Usar a fundição já conhecida como especificação do formato, não clonar o mapa final para oito origens. Para cada circuito, registrar traçado próprio, pontos de partida, checkpoints em ordem, pista de retorno e referência das peças utilizadas. Preservar a física, regras e condições de recompensa atuais.
3. Preservar saves existentes. O carregamento atual tem campos de estreia específicos do Axel; a primeira expansão deve manter a leitura desses campos e não aplicar progresso de outro piloto ao Axel. Registrar mudança de formato explicitamente antes de alterar qualquer save.
4. Separar as dependências: primeiro preparar o contrato e os dados de estreia, depois criar/conectar as pistas que o usam. Uma tarefa seguinte não exige aceite do QA de outra tarefa da etapa. Se faltar material autorizado ou liberação de execução independente no quadro, manter só esse bloqueio registrado.
5. Preparar a entrega integrada com todos os resultados do Desenvolvimento. Uma eventual checagem estática ou de importação durante a autoria não abre QA no Scrum. O QA da etapa, depois de pronta, valida tudo numa única candidata; não promover antes desse aceite.


### Viabilidade da autoria do zero

O editor nativo oferece documento novo: a ação limpa tanto o cenário quanto o traçado. O mesmo editor salva o formato .r3dMap usado pelo jogo e carrega o resultado depois. Há um executável já existente do editor, separado da candidata; não é necessário recompilar o jogo para desenhar a primeira pista. Uma tela vazia, por si só, ainda não é circuito: precisamos adicionar peças de cenário autorizadas, traçado fechado, pontos de partida e os elementos que o motor exige para contar voltas.

Corte de implementação: primeiro preparar um traçado próprio em área isolada do runtime, com pontos de partida e rota; em paralelo, separar o vínculo piloto/planeta/pista do código que salva o progresso do Axel. Só conectar o botão de estreia de outro piloto quando os dados e a pista dele existirem. Evitar que o menu mostre uma pista como jogável só porque a prévia visual está disponível.

O primeiro cartão de pista está liberado para Desenvolvimento. O segundo é dependente do Desenvolvimento do primeiro; não precisa de QA intermediário. A validação geral continua única para a etapa 6, quando todas as tarefas estiverem prontas.


### Rascunho autoral Voltaris E6 v01

Primeiro arquivo nativo criado na área isolada da candidata: editor-axel/Voltaris-Tracado-Autoral-E6-v01.r3dMap (SHA-256 F0D22C9276BE4B262B3387C2CA4FE528B1EBB8903ABE92C27F91A4DAE408B50E). Traçado em L, seis curvas, 22 módulos de pista e 36 waypoints; fechamento verificado na estrutura do XML. A linha central plana tem cerca de 577,4 unidades do editor, sem cruzamentos encontrados no cálculo 2D. Duas referências conhecidas de módulos de estrada foram reaproveitadas, com novos posicionamentos; nenhum objeto de cenário, bônus ou arma foi copiado.

Ainda é rascunho de Desenvolvimento: validar geometria real e encaixe dos módulos no editor isolado; adicionar cenário e pontos/elementos exigidos pelo motor antes de ligar a rota na campanha. O XML foi conferido estruturalmente, mas não rodou no editor nem no jogo. A Fundição atualmente ligada ao Axel não mudou. Nenhuma build nem QA foi aberta.
