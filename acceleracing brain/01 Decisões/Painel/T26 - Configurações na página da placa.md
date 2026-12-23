---
tags: [decisao, painel, status/aprovado]
---
# T26 - Configurações na página da placa

**Decisão:** A página da placa tem uma tela de configurações com: 1) a rede do celular que a placa usa pra mandar as sessões (nome e senha, salvar e testar conexão); 2) o espaço usado no cartão e quantas sessões estão salvas; 3) a versão do programa, que é também a versão do sistema; 4) o nome do painel, que o piloto escolhe e troca quando quiser, como o nome de usuário de um computador ([[S46 - Mais de um painel por conta|S46]] do site). A rede fica salva na memória interna do ESP32 (NVS), não no cartão

**Motivo:** Na memória interna, a placa lembra da rede mesmo se o cartão for trocado ou formatado, e a senha não fica num arquivo que qualquer um lê no computador.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
