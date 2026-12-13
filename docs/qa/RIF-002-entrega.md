# RIF-002 — entrega local para a Infinity

**Candidata jogável:** `build/rif002-candidata/bin/Release/RRR3d.exe`, iniciada com essa pasta como diretório de trabalho. SHA-256 da `Rock3dGame.dll` sem sonda: `36909cbffc9193796932b27aff9a4e6d74948f46733974b6b3b511643525c61a`. Perfil inicial vazio, recompensa da candidata habilitada, sem atalho de inicialização. A DLL aprovada não foi substituída.

## Diagnóstico e decisão

A Loja habilitava Comprar para qualquer seleção desbloqueada. O comando nativo já tratava a repetição do carro equipado como sucesso sem débito. Nenhuma dessas verificações reconhecia um carro adquirido que já não estivesse equipado.

A posse fica com o jogador durante a campanha em execução. A compra registra os IDs após a autorização do débito; na primeira troca, conserva também o carro equipado, inclusive o recuperado de um save legado. O comando de concessão registra a posse sem comprar nem equipar o prêmio. Reiniciar/carregar o perfil descarta o histórico em memória: o equipado é a única posse demonstrável pelo formato legado. A persistência do prêmio continua no cartão da estreia.

O produtor do prêmio existe na candidata da etapa 6, não no `develop` de referência (`7e8c8da4`). Na cópia de QA, `tools/qa/fixtures/RIF-002-candidata-recompensa.patch` liga a reserva do Axel ao marcador local existente e substitui a inserção genérica na vitória por `Garage::GrantRewardCar`. Essa ligação é necessária ao integrar o produtor. O preço zero e a presença no catálogo não concedem posse. Não há associação definitiva de veículo a piloto no código comum desta entrega.

## Evidências e repetição

- Antes: a sonda encontrou `Comprar enabled for purchased Marauder after returning to shop` a 1280×720.
- Depois: `build/rif002-candidata/probe-1280x720.log` e `probe-1920x1080.log` registram `PASS` da sonda nativa. Ela cobre saldo insuficiente, compra comum, repetição com carro equipado e não equipado, carro comum apenas liberado, exclusivo antes e depois da concessão, concessão repetida e leitura do save legado em memória. O teste aciona o mesmo método de concessão da vitória; não disputa a corrida.
- `build/rif002-candidata/Marauder-1280x720.png` e `Marauder-1920x1080.png` mostram a janela renderizada. O traço acompanha a largura medida do valor. A build final sem sonda abriu a Loja em 1920×1080.
- Para o teste manual independente, seguir `docs/qa/RIF-002-matriz-de-posse.md` com a candidata jogável. A campanha deve começar com o piloto, não com o atalho para a Loja. A repetição da vitória pelo fluxo de corrida e o aceite visual ficam com a Infinity.

Para repetir a sonda, usar **outra cópia descartável** da fonte da candidata já integrada, com `Data`, assets e XML de QA, `Profile` vazio e cache CMake novo. Copiar `tools/qa/fixtures/RIF-002-shop-probe.inl` para junto de `RaceMenu2.cpp`. No início do corpo de `GarageFrame::OnProgress`, incluir:

```cpp
#define RIF002_CHECK_OWNERSHIP
#include "RIF-002-shop-probe.inl"
```

Usar MSVC x86 e o preset `msvc-x86-physx283-release`, alvo `RRR3d`. Somente nessa cópia, criar `quick-vehicle-shop.local` em `bin/Release`, manter `RRR3D_HUD_TEST=0`, selecionar a resolução em `user.xml` e iniciar o executável nessa pasta. A sonda usa saldo fictício, registra o resultado em `appLog.txt` e encerra. Para reproduzir apenas a falha original na fonte anterior, omitir o `#define`.

**Reversão:** para deixar de usar a candidata, fechar seu processo e voltar ao runtime aprovado. Nenhuma migração de save é necessária. Se a alteração de fonte for retirada, retirar apenas os trechos do RIF-002: `RaceMenu2.cpp` também contém trabalho paralelo no Race Hub.
