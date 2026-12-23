---
tags: [decisao, painel, status/aprovado]
---
# T17 - ID do pneu e ID do canto

**Decisão:** Cada canto do kart tem um ID fixo (superior esquerdo, superior direito, inferior esquerdo, inferior direito), que é onde a telemetria acontece. Cada pneu tem um ID próprio, que não é fixo no chassi: um código escolhido pela equipe (ex.: número pintado no pneu ou o da etiqueta do fabricante), igual na placa e no site ([[S42 - Sincronização entre a placa e o site|S42]] do site). Na seleção antes da sessão, logo depois do tipo de pneu, o piloto abre a lista dos pneus cadastrados e informa qual pneu está em cada canto. Essa etapa é opcional e pode ser pulada, porque nem todo mundo vai ter esse controle; ela é pensada pro piloto que acompanha os pneus de verdade. Quando preenchida, o estado do pneu fica acoplado ao ID dele. O hardware não muda, porque os sensores já são por posição

**Motivo:** Com rodízio, o pneu muda de posição; o histórico precisa seguir o pneu, não o canto.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
