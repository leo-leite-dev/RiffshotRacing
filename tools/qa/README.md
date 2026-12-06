# Suíte offline/runtime do Riffshot

`Invoke-RiffshotQa.ps1` é o ponto de entrada da suíte. O modo padrão é
**Offline**: executa testes com fixtures, revisa estaticamente os contratos de
resolução/perfil, opcionalmente valida o arquivo PresentMon e grava JSON/CSV.
Ele não inicia, restaura, foca nem envia entrada ao jogo.

## Um comando: validação offline

Na raiz desta worktree:

```powershell
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass `
  -File .\tools\qa\Invoke-RiffshotQa.ps1 -Mode Offline
```

Para incluir o PresentMon portátil já disponível no computador:

```powershell
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass `
  -File .\tools\qa\Invoke-RiffshotQa.ps1 -Mode Offline `
  -PresentMonPath 'C:\caminho\PresentMon-2.6.0-x64.exe'
```

Os relatórios ficam por padrão em
`%LOCALAPPDATA%\Temp\opencode\riffshot-qa\reports`. Use `-ReportDirectory` para
escolher outro destino. Não use uma pasta de runtime ou de saves como destino.

## Auditoria de dependências

O manifesto `runtime-dependencies.json` define arquivos de runtime, diretórios e
tipos de assets em `Data`, fontes do Windows e os assets externos de UI. Ao
fornecer `-RuntimeSource` explicitamente no modo Offline, a suíte valida essas
dependências sem iniciar o jogo e registra o resumo no relatório. Assets de
retratos, fundos e planetas dos pilotos são resolvidos pelos IDs/origens do
`PilotCatalog.cpp`; arquivos externos não declarados não são copiados.

O sandbox mantém o executável em `payload\stage\bin`. Como o runtime é iniciado
com esse diretório como `WorkingDirectory`, o caminho
`Data\..\..\..\assets\ui` resolve para `payload\assets\ui`; os assets externos
são staged nesse destino exato, sem apontar para outra worktree. `Data` e os
arquivos de runtime são copiados para essa árvore;
`Profile`, logs existentes e marcadores locais não são herdados. Arquivos
`*.duplicate1` em `Data` só são omitidos quando o original correspondente existe
e tem SHA-256 idêntico. Fontes como Arial e Verdana são verificadas como fontes
instaladas do Windows, não copiadas para o sandbox.

## Execução runtime (opt-in, não executada nesta validação)

Runtime só passa do gate quando o operador fornece `-Mode Runtime`,
`-AllowGameLaunch`, um plano de cenário calibrado e o caminho do PresentMon.
Isso é uma autorização explícita para a própria execução. Antes de usar esse
modo, combine uma janela em que trazer o jogo ao primeiro plano seja permitido:
o processo será iniciado e focado, receberá teclado e terá resolução alterada
**somente em uma cópia descartável**.

No Windows atual não há um caminho de início direto de corrida compilado:
`GameMode::AutoRace` e sua chamada estão sob `#ifndef _WIN32`. O preflight
registra essa limitação e usa o plano de navegação existente; não habilita o
atalho de debug, pois ele concede recursos e compra um veículo. Antes de enviar
teclas, a suíte aguarda uma HWND visível, não minimizada, com área de cliente
válida e estável, confirma que pertence ao PID/executável lançado e só então
tenta adquirir foco. Se o Windows negar o foco, nenhum input é enviado e o
erro inclui HWND/PID/título/classe da janela-alvo e da janela em foreground,
estado de visibilidade/minimização, dimensões e resultados/códigos das
tentativas de ativação.

O runtime cria diretórios exclusivos por execução/resolução, omite `Profile` e
`appLog.txt` da origem, edita o `user.xml` da cópia e executa um smoke test
obrigatório: confirma o asset de menu no caminho resolvido, o marcador de
inicialização, janela/viewport válidos e estabilidade antes de qualquer tecla ou
benchmark. Falha do smoke bloqueia navegação, amostras e persistência
dependentes; a resolução seguinte e verificações independentes continuam. O
harness verifica o PID/HWND antes de cada captura/entrada e encerra somente o
PID lançado da cópia. Sandboxes são removidos após encerramento seguro por padrão;
`-KeepSandbox` os preserva para diagnóstico. Artefatos e logs do benchmark
permanecem no diretório de relatórios.

Exemplo de invocação **somente depois de calibrar e autorizar**:

```powershell
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass `
  -File .\tools\qa\Invoke-RiffshotQa.ps1 -Mode Runtime -AllowGameLaunch `
  -ScenarioPlan .\tools\qa\scenario-plan.local.json `
  -PresentMonPath 'C:\caminho\PresentMon-2.6.0-x64.exe' `
  -DurationSeconds 60 -SamplesPerResolution 3
```

O plano é JSON específico do cenário/máquina. **Não há plano de corrida padrão
porque as sequências de menus, pista e veículo ainda precisam ser calibradas na
janela autorizada.** O plano contém:

```json
{
  "scenarioName": "nome da pista e veículo calibrados",
  "throttleKey": "UP",
  "windowTimeoutSeconds": 30,
  "maxStepSeconds": 30,
  "initializationSteps": [
    { "action": "wait", "seconds": 2 }
  ],
  "startRaceSteps": [
    { "action": "key", "key": "ENTER", "delayMs": 500 }
  ],
  "finishRaceSteps": [
    { "action": "keyHold", "key": "UP", "seconds": 10 }
  ],
  "completionLogPattern": "REGEX_OPCIONAL_DO_LOG",
  "completionTimeoutSeconds": 300,
  "exitMatchSteps": [
    { "action": "key", "key": "ESC" }
  ],
  "profileFile": "Profile\\skirmish.xml",
  "expectedDifficulty": "gdEasy"
}
```

As etapas aceitas são `wait`, `key`, `keyHold` e `waitLog`; as teclas
permitidas estão limitadas ao conjunto enumerado em `RiffshotQa.psm1`. O plano
acima é **ilustrativo e não está pronto para execução**: substitua as ações por
uma sequência comprovada, configure conclusão/log se disponível e garanta que
a corrida permaneça ativa durante todas as amostras. Não use coordenadas do
mouse. As resoluções FHD (1920x1080) e QHD (2560x1440) são executadas em cópias
separadas; a ordem é FHD e depois QHD.

## O que é medido e o que não é

- PresentMon é filtrado pelo PID do sandbox; o parser reporta FPS médio,
frametime médio, P50/P95/P99, 1% low e pior frame, além de frames descartados.
- Telemetria de processo amostra CPU e working set/RAM. Contadores GPU 3D e
memória dedicada/compartilhada/committed são opcionais no Windows; indisponibilidade
é registrada como amostra nula, não inventada.
- Capturas PNG são obtidas da área de cliente na tela enquanto a janela do PID
está em primeiro plano. Não são prova de backbuffer nem de qualidade da imagem.
- O modo Runtime compara medianas entre as amostras válidas FHD/QHD e mantém os
CSV/PNG/XML para auditoria. Um FPS maior/menor não implica por si só regressão
ou melhoria: verifique frame pacing, cenário e condições da máquina.
- A revisão offline confirma somente padrões estáticos no código atual. Não
confirma enumeração real de modos no driver, persistência real de resolução,
conclusão de corrida ou gravação real do perfil.
- O parser de perfil reconhece o nome legado `dfficulty`. Perfil ausente no
início é `EXPECTED-ABSENT`; após a etapa de salvamento, ausência é falha.

## Self-test e códigos de saída

```powershell
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass `
  -File .\tools\qa\Test-RiffshotQa.ps1
```

Os testes usam runtime/CSV/XML de fixture, exercitam auditoria e cópia isolada,
resolução de assets a partir do `WorkingDirectory` real do executável, smoke
log/gate de dependências, recusa de sobrescrita, edição de resolução só no
sandbox, cálculo PresentMon, diagnóstico de foco, estado de perfil, timeout de
um processo auxiliar próprio e criação do relatório. Nenhum self-test executa
`RRR3d.exe`.

- `0`: sem falhas nem etapas bloqueadas.
- `1`: uma ou mais falhas.
- `2`: sem falhas, mas existe etapa bloqueada (inclui Runtime sem o gate).

O JSON inclui status por etapa e metadados de máquina/build; o CSV é um resumo
tabular. Revise `Message` e `Data` no JSON antes de comparar execuções.

## Conferir os vínculos visuais do Axel

O build copia as malhas para Data/Car, mas não substitui o db.xml local.
Em um runtime de teste separado, rode:

    python tools/prepare-axel-runtime-db.py CAMINHO_DO_RUNTIME

Use --apply somente depois de confirmar o diretório e guardar a configuração
anterior. A migração aceita apenas os quatro vínculos legados no Axel ou os
quatro já atualizados. Não altera outros carros nem saves e não grava por padrão.

Para conferir também o cadastro das peças padrão do Axel:

    python tools/prepare-axel-workshop.py CAMINHO_DO_RUNTIME

O modo padrão não escreve. Com --apply o script instala as quatro entradas
aprovadas do Axel, se ausentes, e recusa um cadastro misto ou divergente.
A checagem e a aplicação são independentes para db.xml e workshop.xml.
