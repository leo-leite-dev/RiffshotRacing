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
