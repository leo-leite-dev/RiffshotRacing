# Assets da seleção de pilotos

Esta pasta contém os recursos usados pelo runtime nativo da seleção de pilotos.
O jogo carrega os arquivos daqui. `References/` contém atualmente o pacote de
especificação do modal; ele é fonte de trabalho e não é carregado pelo runtime.

## Organização

| Caminho | Conteúdo |
| --- | --- |
| Raiz | Fundo, placas, arte de confirmação, atlas de animação e molduras compartilhadas, incluindo `skill-modal-frame.png`. |
| `portraits/` | Retratos associados ao ID canônico de cada piloto. |
| `backgrounds/` | Fundos individuais dos retratos, pelo ID canônico. |
| `skill-icons/` | Ícones de habilidade preparados para o runtime, pelo ID canônico. |
| `planets/` | PNGs 2D de planetas mantidos na pasta; não encontrei carregamento deles na seleção atual. |
| `planets3d/<pilot-id>/` | Manifesto `.planet`, geometria e texturas convertidas para o renderizador nativo. |
| `skill-videos/` | Vídeos opcionais `<pilot-id>.mp4`, associados automaticamente pelo ID canônico. |

Os IDs dos nomes de arquivo devem corresponder aos IDs de `PilotCatalog`.
Exceções de nomes dos arquivos-fonte dos ícones:

| `References/Icons` | Arquivo de runtime |
| --- | --- |
| `axel-rider.png` | `skill-icons/axel-ryder.png` |
| `blade-raven.png` | `skill-icons/dagger-raven.png` |
| `drak-mare.png` | `skill-icons/drax-mare.png` |
| `leonardo-lyon.png` | `skill-icons/leonard-lyon.png` |

Os outros cinco ícones usam o mesmo nome-base e estão em `skill-icons/`. As
nove cópias de runtime foram mantidas após a remoção autorizada das fontes
anteriores de `References/Icons`.

## Proveniência dos recursos

- `pilot-arrow-left-atlas.png` e `pilot-arrow-right-atlas.png` são cópias
  byte a byte dos spritesheets do pacote local de referências
  `riffshot-navigation-arrows`.
- `select-hero-animation.png` é cópia byte a byte do spritesheet do pacote
  local de referências `riffshot-select-hero`.
- Os atlas são usados pelo runtime. A temporização e os recortes usados pelo
  código estão em `RaceMenu2.cpp`.
- Os oito planetas individuais com manifesto em `planets3d/` são conversões de
  GLBs de origem. O processo e os créditos estão em `planets3d/README.md`.
- Os pacotes anteriores de origem, incluindo GLBs, frames, GIFs, previews,
  recortes de referência e JSONs, foram removidos de `References` a pedido do
  proprietário em 02/12/2026. A cópia runtime permanece, mas **regerar as
  conversões dos planetas exige restaurar os GLBs de origem**.
- `various_planets.glb` não é usado pela seleção. Rox Z-7 não tem pasta de
  planeta 3D individual nesta conversão, e a prévia 3D atual é ocultada para
  esse piloto.
- Os PNGs em `planets/` não aparecem nos carregamentos da seleção atual em
  `ResourceManager.cpp`; foram mantidos intactos, sem remoção ou realocação.
- `skill-card-background.png`, `skill-icon-glow-atlas.png` e `skill-info.png`
  são recursos de UI específicos desta tela, não cópias dos pacotes acima.
- `skill-modal-frame.png` é a moldura vazia do pacote
  `RIFFSHOT_RACING_skill_modal_real_data`; título e descrição são vinculados ao
  catálogo canônico em `PilotCatalog.cpp`.
- `skill-videos/<pilot-id>.mp4` é a convenção de associação dos vídeos de
  ultimate. O catálogo verifica a existência do arquivo ao ser inicializado e
  preenche `PilotProfile::skillVideoPath` para o piloto de mesmo ID. O caminho
  é relativo ao executável em `bin/Release`; reinicie o jogo após adicionar ou
  remover arquivos para atualizar essa detecção.
- A detecção apenas associa o caminho: não valida o codec nem reproduz o vídeo.
  A reprodução dentro do modal ainda depende de uma implementação própria para
  o viewport. Até lá, o espaço de vídeo continua vazio, sem placeholder.

Não carregue arquivos diretamente de `References/` em tempo de execução.
