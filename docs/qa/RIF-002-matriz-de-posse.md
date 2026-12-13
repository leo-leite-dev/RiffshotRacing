# RIF-002 — Matriz de posse da Loja

Revisão Develop consultada: 7e8c8da4cea0dbae4c14813780e1fcd1bde3f0fb. Candidata anterior: DLL 9FE29EEB286A5D589F21D58A1DE82041B2B312462A87B021AA078210FD20EAC0. Isto é um roteiro de QA, não uma aprovação.

- Em Race.cpp, Garage::BuyCar retorna sem chamar BuyItem quando o veículo já é o equipado. Isso não corrige o botão, nem demonstra posse de outros veículos.
- Na candidata, a vitória do Axel usa garage.InsertItem(reward). RaceMenu2.cpp consulta a coleção com FindItem para disponibilidade de compra. Disponível, desbloqueado ou preço zero não significa possuído.
- Race::SnProfile::SavePlayer grava o carro equipado, saldo e pontos, mas não o inventário. A persistência do prêmio é uma pendência separada da Etapa 6.

| Caso | Resultado esperado |
| --- | --- |
| Marauder comprado e equipado | Preço riscado em vermelho, Comprar desativado, nenhum débito. |
| Carro anteriormente comprado e agora não equipado | Com posse comprovada na candidata, mesmo tratamento do equipado; não inferir posse pelo catálogo. |
| Carro comum disponível e ainda não comprado | Preço normal; Comprar funciona com saldo suficiente e debita exatamente uma vez. |
| Exclusivo antes do prêmio ou de outro piloto | Visível na loja, nunca comprável; sem débito. |
| Exclusivo Axel entregue após vencer, sem clicar em Comprar | Tratado como prêmio possuído, não como compra de valor zero. Não duplicar o prêmio nem debitar; persistência após reabrir deve ser testada quando implementada. |
| Save legado sem inventário | Não presumir posse dos carros que só estão disponíveis. Tratar o equipado como única posse demonstrável desse save. |

Executar em 1080p e abaixo, com saldo fictício e somente na candidata de QA. Se a candidata ainda não possuir inventário persistente, registre os testes correspondentes como bloqueados. Não altere a build aprovada.
