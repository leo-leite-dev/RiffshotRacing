# Vídeos das habilidades

Coloque cada vídeo diretamente nesta pasta usando o ID canônico do piloto como
nome e `.mp4` como extensão:

```text
skill-videos/
  axel-ryder.mp4
  neon-kira.mp4
  brok-thorn.mp4
  leonard-lyon.mp4
  rox-z7.mp4
  vyra-noctis.mp4
  dagger-raven.mp4
  cyber-dragon.mp4
  drax-mare.mp4
```

O ID precisa corresponder ao catálogo em `PilotCatalog.cpp`; não use o nome
localizado/exibido do personagem. O jogo procura o arquivo ao inicializar o
catálogo e associa o caminho ao `PilotProfile` correto. Adições e remoções
passam a valer após reiniciar o jogo.

Esta etapa reconhece e associa o caminho do arquivo. A reprodução no modal e a
validação do codec ainda não estão implementadas; não há vídeos de demonstração
incluídos nesta pasta.
