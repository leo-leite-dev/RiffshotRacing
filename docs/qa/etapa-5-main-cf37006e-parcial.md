# Etapa 5 — evidência parcial na main local

**Estado: PARCIAL.** Este registro não altera o encerramento histórico do checklist e não constitui aceite formal no Hail.

- Revisão local: `cf37006ec9169879b5b9555bc5af5936e1219e8b`.
- EXE SHA-256: `F846ECC2942F43E04BC689D7C8AEBF06D384A35C4C08829936700AD3B9686BFE`.
- DLL SHA-256: `527428E5C4B00FE4513C31A0A0ED0670D8689869F8DBCC255FF94AA6D931B49E`.
- Build em `bin/Release`; recibo de compilação `build/msvc-x86-physx283-release/qa-main-cf37006e-build.log`. O Hail Conectar abriu este executável. O teste foi feito antes da promoção com a mesma DLL e recursos conferidos.
- Procedimento isolado documentado em `tools/qa/README.md`. Conciliação confirmada na revisão citada, sem copiar o protótipo da estreia.
- QA funcional em 1080p: Novo Jogo abriu a seleção de piloto; Race Hub carregou a HUD da Divisão B; o Marauder custou 18.000 de um saldo de 20.000; nova tentativa ficou bloqueada, sem débito. Após rodada com um evento concluído e outro abandonado, Continuar restaurou 3/8, saldo 4.000 e Marauder equipado no perfil de teste.
- **Ainda sem aceite nesta revisão**: uma execução integral do percurso em sequência, com pódio e concessão única da recompensa normal da etapa 5, seguida de reabertura. Não usar o carro exclusivo do Axel como critério da etapa 5: ele pertence à etapa 6 e o protótipo não entrou nesta build.
- O relatório anterior da etapa 5 e as capturas históricas valem para suas respectivas revisões. Não combinar resultados de builds distintas para liberar o cartão do editor.

