# Etapa 8/8: viabilidade web do Riffshot Racing V2

Auditoria de 05/12/2026. Base Windows de referência: `dd31f964`. A proposta da Normandy foi revisada pela Infinity. Escopo deste registro: inventário estático e decisão técnica preliminar, sem build web ou teste de corrida.

| Área | No projeto | Limite para navegador |
| --- | --- | --- |
| Renderização | `Rock3dEngine/source/graph/Engine.cpp` instancia D3D9; o caminho DXVK/Metal já documentado em `docs/port-stack.md` é nativo. | Não roda como está. Avaliar adaptador WebGPU com Emscripten e shaders/materiais equivalentes. |
| Física | PhysX 2.8.3 nativo no Windows; `src/PhysX28` separa a API e tem um caminho Bullet documentado em `docs/physics-backend-trial.md`. | Shim não provado em WASM. Comparar simulação, dirigibilidade, colisões e replay; não trocar física por estética. |
| Áudio | `Rock3dGame/source/snd/Audio.cpp` usa XAudio2 e decodificação Ogg; `src/XPlatform` tem adaptação de FAudio para rotas nativas. | Adapter web precisa startup por gesto e validar continuidade em corrida. |
| Input | Host Windows em `src/RRR3d/RRR3d.cpp`; caminho SDL em `src/RRR3d/sdl_shell.cpp`. | Testar teclado, gamepad, foco e pausa do navegador. |
| Arquivos e saves | `src/LexStd/header/lslResource.h` resolve caminhos relativos; runtime grava XMLs locais. | Separar assets de leitura e saves com persistência explícita no navegador. Nunca reutilizar automaticamente o perfil Windows. |
| Rede | `src/NetLib` usa Boost.Asio e transporte nativo. | Jogabilidade offline antes do multiplayer; WebSocket/relay seria uma decisão separada. |
| Dependências | Inventário em `docs/port-stack.md`: toolchain do motor, SDL3, PhysX/Bullet, DXVK/d9mt, FAudio, Boost, Ogg/Vorbis e shaders. | Confirmar quais componentes são redistribuíveis e quais assets têm licença clara antes de empacotar/publicar. |

## Decisão

Aprovar WASM/WebGPU como caminho para uma **prova técnica mínima**, não como promessa de paridade. Manter o EXE Windows oficial. Primeiro provar renderização de um trecho da pista com o carro e um material real. Só depois ligar entrada, simulação, áudio e persistência. Multiplayer fora desse primeiro teste.

## Critérios de QA para a corrida futura

- Mesma revisão, pista, carro, configuração e entradas gravadas, comparados com a base Windows. Comparar três corridas e validar largada, checkpoints, voltas, colisões e resultado.
- Registrar posição, velocidade, tempos de volta e divergências. As metas iniciais de 0,10 m RMS e 1% de tempo/velocidade são hipóteses de aceitação, a calibrar com a repetibilidade da base Windows; não são resultados medidos.
- Confirmar resolução interna, enquadramento e HUD; QHD nativo e 120 FPS são metas posteriores à prova, com frametime e sem FPS presumido a partir de janelas.
- Validar áudio, controle ao recuperar foco e saves só em perfil descartável. Medir paridade antes de sugerir substituir o Windows.
- Bloqueio: ainda não há build web jogável. Não marcar corrida concluída. O primeiro marco é um frame WebGPU com geometria/texturas reais; depois, uma corrida offline curta.

Referências oficiais: [WebGPU no Emscripten](https://emscripten.org/docs/porting/multimedia_and_graphics/WebGPU-support.html), [filesystem no navegador](https://emscripten.org/docs/api_reference/Filesystem-API.html) e [rede](https://emscripten.org/docs/porting/networking.html).
