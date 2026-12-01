# RIFFSHOT RACING V2

Projeto nativo `rrr3d` de corrida arcade, derivado do código do Motor Rock. Nesta etapa,
o gameplay original do Motor Rock permanece como baseline; o RIFFSHOT RACING V1
é referência visual para etapas futuras, não uma fonte de regras de corrida.

## Arquitetura atual

- `src/RRR3d`: executável e ponto de entrada da aplicação.
- `src/Rock3dGame`: lógica do jogo e integração de áudio, vídeo, rede e jogo.
- `src/Rock3dEngine`: engine, renderização Direct3D 9 e integração com PhysX.
- `src/NetLib`, `src/MathLib`, `src/LexStd` e `src/TinyXml`: bibliotecas de
  rede, matemática, utilitários comuns e leitura XML.
- `extern/`: SDKs e bibliotecas de terceiros necessários à compilação. O preset
  Windows documentado abaixo seleciona PhysX 2.8.3 e arquitetura x86.
- `bin/Release`: diretório de execução e saída do preset Release. O jogo resolve
  recursos e arquivos XML relativamente a esse diretório.

O projeto é configurado por CMake e Ninja. O preset `msvc-x86-physx283-release`
usa MSVC x86 e o SDK PhysX 2.8.3. O alvo `RRR3d` também constrói suas
dependências de engine e jogo; o MapEditor não é necessário para compilar esse
alvo.

## Compilação no Windows

Pré-requisitos: CMake 3.21 ou posterior, Ninja, Visual Studio com toolchain
MSVC x86 disponível no ambiente, e dependências locais em `extern/` (incluindo
PhysX 2.8.3, DirectX, Ogg e Vorbis). Abra um Developer PowerShell/Prompt do
Visual Studio configurado para x86 e confirme que `cmake`, `ninja` e `cl`
estão acessíveis antes de iniciar.

Na raiz do repositório, execute em PowerShell:

```powershell
Set-Location 'D:\Projetos\Games\RIFFSHOT-RACING-V2'
cmake --preset msvc-x86-physx283-release
if ($LASTEXITCODE -ne 0) { throw 'Falha na configuracao CMake' }
cmake --build --preset msvc-x86-physx283-release --target RRR3d --parallel 4
if ($LASTEXITCODE -ne 0) { throw 'Falha na compilacao' }
```

O build grava o executável e DLLs em `bin/Release`, que também contém os
binários locais copiados anteriormente. Preserve uma cópia recuperável desses
binários antes de compilar caso seja necessário manter a baseline copiada.
Não misture DLLs antigas com as bibliotecas recém-compiladas.

### Evidência da etapa 2

Em 28/11/2026, o proprietário relatou que o preset
`msvc-x86-physx283-release` compilou com sucesso os 134 passos do alvo `RRR3d`
usando CMake 4.4.4, Ninja 1.13.2 e MSVC x86, e confirmou que o novo executável
abriu corretamente. Esta é uma validação manual relatada pelo proprietário; a
Normandy não repetiu a compilação nem a abertura do executável.

## Execução no Windows

O runtime PhysX compatível (2.8.3) precisa estar disponível no Windows e no
`PATH` do processo. Execute com diretório de trabalho `bin/Release`, pois os
XML e recursos são carregados relativamente ao executável:

```powershell
Set-Location 'D:\Projetos\Games\RIFFSHOT-RACING-V2\bin\Release'
.\RRR3d.exe
```

O log da aplicação, quando gerado, é `bin/Release/appLog.txt`. Use um perfil de
teste isolado para verificações que possam gravar progresso; não use saves reais
para smoke tests.

### Execução simultânea por worktree

O executável não contém bloqueio de instância única: as duas entradas nativas
(`RRR3d.cpp` e `sdl_shell.cpp`) inicializam diretamente o jogo. O bloqueio
operacional relevante é o compartilhamento do runtime: no arranque, o jogo muda
o diretório atual para a pasta do executável, limpa `appLog.txt` e lê/grava XML,
perfis e progresso por caminhos relativos. Não execute duas instâncias usando o
mesmo `bin/Release`. Não há automação de QA/runner no repositório que imponha fila
ou bloqueie processos. O teste do launcher foi executado com
`powershell.exe -NoProfile -ExecutionPolicy Bypass -File ...`; o Bypass valeu
somente para o processo filho e não alterou a política global do Windows.

Cada worktree deve ter seu próprio `bin/Release` completo, incluindo executável,
DLLs e recursos/XML; os arquivos graváveis ficam então separados por diretório.
O script `tools/run-worktree.ps1` inicia o executável da worktree indicada e
retorna raiz, runtime, PID, HWND, título da janela e log. Recusa iniciar outra
instância apontada ao mesmo `RRR3d.exe` em execução. Não encerra nem sinaliza
processos existentes. Em máquinas cuja política bloqueia scripts, invoque cada
worktree em processo PowerShell com Bypass limitado a esse processo:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File `
  'D:\Projetos\Games\RIFFSHOT-RACING-V2\tools\run-worktree.ps1' `
  -Worktree 'D:\Projetos\Games\RIFFSHOT-RACING-V2'
powershell.exe -NoProfile -ExecutionPolicy Bypass -File `
  'D:\Projetos\Games\RIFFSHOT-RACING-V2\tools\run-worktree.ps1' `
  -Worktree 'D:\Projetos\Games\RIFFSHOT-RACING-V2-CarSelection'
```

Para capturar cada janela sem ativá-la, use o PID e HWND retornados pelo
launcher. `tools/capture-worktree-window.ps1` valida que o HWND pertence ao PID
e usa `PrintWindow(PW_RENDERFULLCONTENT)`, salvando PNGs separados nomeados por
PID/HWND. A captura não chama `SetForegroundWindow`, não injeta input nem encerra
processos. A validação visual final capturou duas instâncias simultâneas das
worktrees principal e `PilotSelection`: ambas chegaram ao menu RIFFSHOT, com
capturas reais 1936×1119 e logs registrando `game start`. Os PNGs de evidência
foram mantidos fora do repositório em `%TEMP%\opencode\riffshot-worktree-phase1-phase2`.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File `
  'D:\Projetos\Games\RIFFSHOT-RACING-V2\tools\capture-worktree-window.ps1' `
  -Worktree 'D:\Projetos\Games\RIFFSHOT-RACING-V2' `
  -ProcessId 1234 -WindowHandle 0x123456 -OutputPath `
  'C:\Users\Sille\AppData\Local\Temp\opencode\capture-pid-1234-hwnd-123456.png'
```

No build Win32 atual, eventos de teclado chegam à janela com foco; leituras de
teclas via `GetAsyncKeyState` também consultam o estado global do sistema. O
mouse/cursor físico é igualmente compartilhado. Portanto, capturas por HWND são
independentes, mas controlar simultaneamente duas instâncias com um único
teclado/mouse sem trocar foco ou adicionar uma camada de input independente não
é suportado nem foi implementado. A captura não disputa foco.

O build CMake já grava em
`<raiz da worktree>\bin\Release`; portanto, não aponte duas worktrees para a
mesma pasta de runtime nem compartilhe saves/configurações por links. Use cópias
de perfil descartáveis para testes que alterem progresso. Cada instância mantém
as configurações e o comportamento de jogo atuais. Grave capturas e evidências
fora da worktree (por exemplo, em `%TEMP%\opencode`) para não misturar saídas
entre branches. Não há fila de execução.

## Licenças e conteúdo

O arquivo `LICENSE` contém a GNU GPL versão 3 para o código coberto por essa
licença. Isso não estabelece, por si só, os direitos de redistribuição dos
assets do jogo ou das bibliotecas e SDKs externos. Consulte os avisos de cada
componente e confirme a procedência/licença dos recursos antes de distribuir
qualquer build. A presença local de arquivos em `Data`, `extern` ou `bin` não é
uma autorização de redistribuição.

## Upstream project

- Original base: Motor Rock
- Source: https://github.com/q4a/rrr3d
- Base commit: 13785ecf3651736acf765e64d0ed7c81c5044348
- Modified project: RIFFSHOT RACING V2
- License: GNU GPL v3 for covered source code.
- Third-party assets and dependencies retain their respective licenses.
