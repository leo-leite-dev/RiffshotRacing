# Critério da estreia — proposta para recompensa por piloto

**Status:** definição revisada para QA documental; ainda não implementada nem validada em runtime.

## Regra proposta

- A estreia é vencida quando o resultado oficial da corrida concluída registra o piloto humano em **1º lugar**.
- Segundo lugar ou abaixo, abandono, corrida interrompida ou resultado não confirmado não concede o veículo exclusivo. O jogador mantém o veículo provisório comprado e pode tentar novamente a mesma estreia.
- Na primeira vitória, conceder somente o veículo exclusivo mapeado para o `pilotId` escolhido por uma associação final aprovada. A concessão é única por piloto: reprocessar o resultado ou vencer novamente não pode criar uma segunda cópia, substituir outro veículo nem conceder prêmio de outro piloto. `axel` continua candidato, não ID aprovado.
- A recompensa altera a propriedade/desbloqueio do veículo; não concede dinheiro. Não definir troca automática do veículo selecionado nesta regra.
- O estado de recompensa deve ser persistido no save de campanha existente, associado ao piloto e ao ID nativo aprovado do veículo. Ao reabrir a mesma campanha, a propriedade deve permanecer e a recompensa não pode ser concedida novamente.
- O Marauder pode servir como veículo provisório no cenário de teste; esta regra não o torna obrigatório nem determina sua disponibilidade ou exclusividade no elenco.

## Cenários de QA em cópia descartável

Infinity informa que preparou `RIFFSHOT-RACING-V2-Local\QA\Etapa-6-Recompensa-Axel`, com `roteiro-recompensa.json` e `Profile` vazio. O save nativo fica em `Profile` ao lado do executável. Manter `RRR3D_HUD_TEST` desligado. Nenhum arquivo desse fixture foi lido ou alterado nesta entrega documental.

1. Iniciar campanha de QA com um `pilotId` e uma associação de veículo exclusivo aprovada; comprar um veículo provisório com saldo fictício.
2. Terminar a estreia em 2º lugar (e, em rodada separada, abandonar/interromper): não receber o exclusivo, conservar a compra e poder repetir a corrida.
3. Repetir e concluir em 1º lugar: receber apenas o exclusivo associado ao piloto; saldo não recebe recompensa monetária.
4. Salvar pelo fluxo nativo, sair normalmente e reabrir a mesma cópia: confirmar que o exclusivo consta como propriedade e que o estado do save não concede cópia adicional.
5. Reprocessar/repetir uma vitória para comprovar idempotência; verificar também que o exclusivo de outro piloto não foi concedido.

Usar somente perfil, saldo e progresso fictícios no sandbox. Não apagar, sobrescrever ou migrar saves reais. Não introduzir tela nova, alterar física ou modificar regras de corrida nativas fora do resultado oficial de vitória.

## Pendências para QA de runtime

- A matriz em `docs/campanha-por-piloto-matriz-proposta.md` ainda marca os veículos e associações como propostas; IDs definitivos por piloto precisam ser aprovados antes de implementar ou testar a concessão.
- O fixture informado está com `Profile` vazio. Só iniciar o teste de persistência depois da implementação e da associação final aprovada; usar exclusivamente a cópia descartável e dados fictícios.
- Esta definição não especifica formato/campo novo de save. Primeiro deve-se confirmar no código o caminho nativo de salvamento e reutilizar a estrutura compatível existente, sem alterar formato por suposição.
- A regra não foi implementada, compilada nem testada no jogo. O QA de reabertura do save permanece pendente da implementação e da associação final; não declarar persistência comprovada nesta etapa documental.
