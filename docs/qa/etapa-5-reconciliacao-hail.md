# Etapa 5 — reconciliação de aceite e vínculo no Hail

## Revisão final aprovada no encerramento
- PR #3 (integração): 9f93bdf4035a50403b3202e1417757be857a7052.
- Build de referência: DLL 1F2E12CEBA9D559C776540BEB57AB0B8A96D0956959F3BA96FA7DC85CD6154F9; EXE E52C2634353FE97E0EA28FE4C75808AF13FC345698DCE2A666FFBC510FFF28A9. Hashes conferidos em 08/12/2026.
- Aceite visual histórico: HUD 720p; em 1080p, piloto Axel, Marauder comprado, saldo 2.000 e Race Hub. Evidências preservadas na pasta de QA RIF-001-20261208-1F2E12CE, com manifesto de binários e capturas.
- O aceite do percurso completo, pódio, recompensa e reabertura registrado no CHECKLIST.md refere-se a uma rodada anterior. Não é comprovação automática para a revisão final.
- O appLog.txt dessa build confirma abertura do menu e carregamento de nível; não prova conclusão de corrida, prêmio ou recarga.

## Vínculo por item no Scrum
| Item | Estado da evidência |
| --- | --- |
| 588304154aa0782f — procedimento isolado | Documentado em tools/qa/README.md. |
| 94bae3fb6e97a02f — entrada e HUD | Aceite histórico com a revisão final, escopo visual/entrada. Rever os estados dos controles e valores que não aparecerem nas capturas. |
| 593a2c7c8239acad — conciliação | Histórico Git preservado; PR #3 é a revisão final da HUD, não prova isoladamente o percurso inteiro. |
| cb15d4c3b8b6f334 — percurso e reabertura | Validado numa rodada anterior; falta validar na build final. |
| 50462c9d2090e5b4 — bloqueio, recompensa única e perfil descartável | Confirmar a qual recompensa o aceite histórico se referia, antes de registrar QA formal. Não usar o carro exclusivo da estreia da etapa 6 como critério da build da etapa 5. |

Não aprovar os cinco por inferência nem editar o estado da fila diretamente. Após completar o teste faltante na build exata, registrar as evidências pelo Hail no destino Develop e confirmar a saída da prova do editor de mapas da etapa 6. Isto não reabre a conclusão histórica da etapa 5 nem aprova a candidata da etapa 6.

### Correção de escopo (08/12/2026)
O prêmio do Axel após vencer a estreia não integra a build aprovada da etapa 5. A lógica da prévia da etapa 6, "qa-axel-debut-reward.local" e "garage.InsertItem(reward)", foi conferida no código e não está na revisão aprovada. A ausência do Axel como prêmio na build principal não é bug nem refuta o aceite da etapa 5. A falha de persistência do prêmio permanece restrita à candidata da etapa 6. Na abertura atual da referência da etapa 5, o log comprova o menu, não corrida finalizada, prêmio ou reabertura da oficina.
