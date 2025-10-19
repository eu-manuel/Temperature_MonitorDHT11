// CONFIGURAÇÕES
const TOPIC = "emanuel/esp";
const BROKER = "wss://broker.hivemq.com:8884/mqtt"; // WebSocket seguro do HiveMQ
const clientId = "webclient-" + Math.random().toString(16).slice(2,10);
const ESP_IP = "192.168.15.102"; // IP do ESP32 na rede local

// ELEMENTOS
const statusEl = document.getElementById("mqtt-status");
const tempEl = document.getElementById("temp");
const umidEl = document.getElementById("umid");
const lastMsgEl = document.getElementById("last-msg");
const debugEl = document.getElementById("debug");

// DADOS PARA GRÁFICOS
const maxPoints = 20;
const labels = [];
const tempData = [];
const umidData = [];

// CONFIGURA CHART.JS
const ctxT = document.getElementById("chartTemp").getContext("2d");
const chartTemp = new Chart(ctxT, {
  type: "line",
  data: {
    labels: labels,
    datasets: [{
      label: "Temperatura (°C)",
      data: tempData,
      borderWidth: 2,
      tension: 0.25,
      pointRadius: 2,
      borderColor: "#ff6b35",
      backgroundColor: "rgba(255,107,53,0.08)",
      fill: true
    }]
  },
  options: {
    responsive:true,
    maintainAspectRatio:false,
    scales:{ x: { display:true }, y: { beginAtZero:false } }
  }
});

const ctxH = document.getElementById("chartUmid").getContext("2d");
const chartUmid = new Chart(ctxH, {
  type: "line",
  data: {
    labels: labels,
    datasets: [{
      label: "Umidade (%)",
      data: umidData,
      borderWidth: 2,
      tension: 0.25,
      pointRadius: 2,
      borderColor: "#1e90ff",
      backgroundColor: "rgba(30,144,255,0.06)",
      fill: true
    }]
  },
  options: {
    responsive:true,
    maintainAspectRatio:false,
    scales:{ x: { display:true }, y: { beginAtZero:true } }
  }
});

// CONEXÃO MQTT (mqtt.js)
const client = mqtt.connect(BROKER, {
  clientId,
  keepalive: 60,
  reconnectPeriod: 2000,
  connectTimeout: 30_000
});

client.on('connect', () => {
  statusEl.textContent = "Online";
  statusEl.classList.remove("disconnected");
  statusEl.classList.add("connected");
  console.log("MQTT conectado, subscrevendo:", TOPIC);
  client.subscribe(TOPIC, err => {
    if (err) console.error("Erro subscribe:", err);
  });
});

client.on('reconnect', () => {
  statusEl.textContent = "Reconectando...";
  statusEl.classList.remove("connected");
  statusEl.classList.add("disconnected");
});

client.on('error', (err) => {
  console.error("MQTT erro:", err);
  statusEl.textContent = "Erro";
  statusEl.classList.remove("connected");
  statusEl.classList.add("disconnected");
});

client.on('offline', () => {
  statusEl.textContent = "Offline";
  statusEl.classList.remove("connected");
  statusEl.classList.add("disconnected");
});

client.on('message', (topic, message) => {
  // mensagem chega como Buffer
  try {
    const payload = message.toString();
    // debug opcional: mostrar raw
    // debugEl.style.display = "block";
    // debugEl.textContent = payload;

    const obj = JSON.parse(payload);

    // aceita formatos levemente diferentes; faz parsing seguro
    const dataHora = obj.data_hora || obj.datetime || obj.time || "--";
    const temperatura = parseFloat(obj.temperatura ?? obj.temp ?? obj.temperature);
    const umidade = parseFloat(obj.umidade ?? obj.hum ?? obj.humidity);

    // atualiza exibição
    if (!Number.isNaN(temperatura)) tempEl.textContent = `${temperatura.toFixed(1)} °C`;
    if (!Number.isNaN(umidade)) umidEl.textContent = `${umidade.toFixed(1)} %`;
    lastMsgEl.textContent = `Última atualização: ${dataHora}`;

    // atualiza arrays do gráfico
    const label = dataHora.includes(' ') ? dataHora.split(' ')[1] : dataHora; // mostra apenas hora
    labels.push(label);
    tempData.push(temperatura);
    umidData.push(umidade);

    // limita pontos
    while (labels.length > maxPoints) { labels.shift(); tempData.shift(); umidData.shift(); }

    chartTemp.update();
    chartUmid.update();

  } catch (e) {
    console.error("Falha ao parsear payload MQTT:", e, message.toString());
    // se quiser ver raw em tela:
    // debugEl.style.display = "block";
    // debugEl.textContent = message.toString();
  }
});




// Botão de download
document.getElementById("btnDownload").addEventListener("click", () => {
  const url = `http://${ESP_IP}/download`;
  // cria link temporário para forçar download
  const a = document.createElement("a");
  a.href = url;
  a.download = "leituras.csv";
  document.body.appendChild(a);
  a.click();
  a.remove();
});

// Botão de deletar
document.getElementById("btnDelete").addEventListener("click", async () => {
  if (!confirm("Deseja realmente excluir o arquivo CSV do ESP?")) return;

  try {
    const res = await fetch(`http://${ESP_IP}/delete`);
    const text = await res.text();
    alert(text); // mostra resposta do ESP
  } catch (err) {
    console.error(err);
    alert("Falha ao conectar com o ESP para deletar o CSV");
  }
});