---
tags: [decisao, painel, status/aprovado]
---
# T7 - Travamento do programa

**Decisão:** Duas camadas. 1) Supervisor no programa: cada tarefa avisa que está viva; se uma parar, reinicia só ela, enquanto tela, GPS e CAN seguem rodando e os dados acumulam na fila. 2) Watchdog da placa com 5 segundos, só como último recurso: o estado da sessão (arquivo aberto, volta atual e melhor volta) fica numa memória que sobrevive ao reinício, e a placa volta na mesma sessão. O reinício total só acontece quando todas as partes vitais caem juntas; se uma cai sozinha, o supervisor reinicia só ela e o resto segue rodando. Partes vitais: GPS com o cálculo da volta, gravação no cartão e temperatura dos pneus. Se o próprio supervisor travar: o task watchdog do ESP32 fica configurado pra só avisar, e um timer simples recria só o supervisor, enquanto o resto continua rodando. O reinício da placa pelo watchdog de hardware fica só pra quando o chip inteiro congelar

**Motivo:** Manter a tela e a sessão vivas e continuar captando dados enquanto uma parte reinicia. 5 segundos evita reinício à toa. Melhor perder uns segundos e voltar a funcionar do que ficar sem nada.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
