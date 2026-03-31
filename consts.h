const char *ssid = "Homunculus";
const char *password = "123456789";

static const char index_html[] PROGMEM = R"rawliteral(
<!doctype html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Telemetria ESP-32</title>

  <style>
  body {font-family: Arial; text-align: center; background:#121212; color:white; }
  #telemetry { font-size:60px; margin:30px; color:#00ffcc; }
  button { padding:15px 25px; font-size:18px; margin:10px; border:none; border-radius:8px; }
  </style>
</head>

<body>

<h1>Servidor de telemetria http EPS-32</h1>

<p>Altura no barômetro</p>
<div id="telemetry">---</div>
<!-- Os caracteres "---" serão substituidos pelo valor medido -->

<!-- Associa funções em JS para os botões -->
<button onclick="fetchValue()">Recarregar valor</button>
<button onclick="toggleLED()">Mudar estado do LED</button>

<!-- Esses códigos são executados no navegador web: -->
<script>
// requisita o recurso "/value" no servidor
async function fetchValue() {
  try {
    let res = await fetch('/value');
    let txt = await res.text();
    document.getElementById('telemetry').innerText = txt;
  } catch {
    document.getElementById('telemetry').innerText = '???';
  }
}

// requsita o recurso "/toggle" no servidor
async function toggleLED() {
    await fetch('/toggle');
}

// atualização do valor pedida periodicamente pelo navegador
setInterval(fetchValue, 1000);

// atualiza o valor assim que a página é carregada
window.onload = fetchValue;
</script>
</body>
</html>
)rawliteral";
