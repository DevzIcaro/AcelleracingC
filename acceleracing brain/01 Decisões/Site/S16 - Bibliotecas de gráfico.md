---
tags: [decisao, site, status/aprovado]
---
# S16 - Bibliotecas de gráfico

**Decisão:** Recharts nos cards principais de cada aba (poucos pontos, bonito de fábrica, feito pro React). uPlot na telemetria da volta completa e na telemetria de temperatura dos pneus (muitas leituras)

**Motivo:** O Recharts desenha em SVG e engasga com muitos milhares de pontos; o uPlot desenha em canvas e aguenta grande volume com zoom rápido.

---
Parte de [[Site - Decisões técnicas]] · [[00 Estado atual]]
