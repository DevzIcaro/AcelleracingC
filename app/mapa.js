// Desenha o circuito num canvas. O circuito já vem suavizado do núcleo; o trajeto
// do piloto são pontos reais do GPS, e as curvas dele são só no desenho (T13).

const METROS_POR_GRAU = 111195;
const MARGEM = 22;
// Sem isto, o tremor do GPS com o carro parado apareceria gigante na tela.
const TAMANHO_MINIMO_METROS = 60;

// Lugar de cada ponto na tela, com o norte pra cima e o circuito centralizado.
function criarProjecao(pontos, largura, altura) {
  const lat0 = pontos[0].latitude;
  const lon0 = pontos[0].longitude;
  const metrosPorGrauDeLongitude = METROS_POR_GRAU * Math.cos((lat0 * Math.PI) / 180);
  const emMetros = (p) => [
    (p.longitude - lon0) * metrosPorGrauDeLongitude,
    (p.latitude - lat0) * METROS_POR_GRAU,
  ];

  let [minX, minY, maxX, maxY] = [Infinity, Infinity, -Infinity, -Infinity];
  for (const ponto of pontos) {
    const [x, y] = emMetros(ponto);
    minX = Math.min(minX, x);
    maxX = Math.max(maxX, x);
    minY = Math.min(minY, y);
    maxY = Math.max(maxY, y);
  }
  const escala = Math.min(
    (largura - 2 * MARGEM) / Math.max(maxX - minX, TAMANHO_MINIMO_METROS),
    (altura - 2 * MARGEM) / Math.max(maxY - minY, TAMANHO_MINIMO_METROS));

  return (ponto) => {
    const [x, y] = emMetros(ponto);
    return [
      largura / 2 + (x - (minX + maxX) / 2) * escala,
      altura / 2 - (y - (minY + maxY) / 2) * escala,
    ];
  };
}

function riscar(tela, lugares, fechado) {
  if (lugares.length < 2) return;
  const meio = (a, b) => [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2];
  tela.beginPath();
  if (fechado) {
    const total = lugares.length;
    tela.moveTo(...meio(lugares[total - 1], lugares[0]));
    lugares.forEach((lugar, i) => {
      tela.quadraticCurveTo(...lugar, ...meio(lugar, lugares[(i + 1) % total]));
    });
    tela.closePath();
  } else {
    tela.moveTo(...lugares[0]);
    for (let i = 1; i < lugares.length - 1; i++) {
      tela.quadraticCurveTo(...lugares[i], ...meio(lugares[i], lugares[i + 1]));
    }
    tela.lineTo(...lugares[lugares.length - 1]);
  }
  tela.stroke();
}

// circuito: contorno suavizado (vazio enquanto a primeira volta não fecha)
// trajeto:  por onde o piloto passou nesta volta
// largada:  { latitude, longitude, rumo } ou null
export function desenharMapa(canvas, { circuito, trajeto, largada }) {
  const { clientWidth: largura, clientHeight: altura } = canvas;
  if (largura === 0 || altura === 0) return;

  const densidade = window.devicePixelRatio || 1;
  canvas.width = Math.round(largura * densidade);
  canvas.height = Math.round(altura * densidade);
  const tela = canvas.getContext('2d');
  tela.scale(densidade, densidade);

  const referencia = circuito.length > 0 ? circuito : trajeto;
  if (referencia.length === 0) return;

  const cores = getComputedStyle(canvas);
  const cor = (nome) => cores.getPropertyValue(nome).trim();
  const projetar = criarProjecao(referencia, largura, altura);
  tela.lineCap = 'round';
  tela.lineJoin = 'round';

  tela.strokeStyle = cor('--pista');
  tela.lineWidth = 13;
  riscar(tela, circuito.map(projetar), true);

  const caminho = trajeto.map(projetar);
  tela.strokeStyle = cor('--traco');
  tela.lineWidth = 4;
  riscar(tela, caminho, false);

  if (largada) desenharLargada(tela, projetar(largada), largada.rumo, cor('--texto'));

  if (caminho.length > 0) {
    tela.beginPath();
    tela.arc(...caminho[caminho.length - 1], 9, 0, 2 * Math.PI);
    tela.fillStyle = cor('--traco');
    tela.fill();
    tela.lineWidth = 3;
    tela.strokeStyle = cor('--fundo');
    tela.stroke();
  }
}

// Risco atravessado na pista, com uma seta mostrando o sentido.
function desenharLargada(tela, [x, y], rumo, cor) {
  tela.save();
  tela.translate(x, y);
  tela.rotate((rumo * Math.PI) / 180); // daqui em diante, "pra cima" é o sentido da pista
  tela.strokeStyle = cor;
  tela.fillStyle = cor;
  tela.lineWidth = 4;
  tela.beginPath();
  tela.moveTo(-14, 0);
  tela.lineTo(14, 0);
  tela.stroke();
  tela.beginPath();
  tela.moveTo(14, -15);
  tela.lineTo(20, -5);
  tela.lineTo(8, -5);
  tela.fill();
  tela.restore();
}
