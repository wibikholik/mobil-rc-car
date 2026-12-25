#include <WiFi.h>
#include <WebServer.h>

// Definisi Pin ESP32 ke L298N
const int IN1 = 27; // Motor Kiri
const int IN2 = 26; // Motor Kiri
const int IN3 = 25; // Motor Kanan
const int IN4 = 33; // Motor Kanan

// Pengaturan Wi-Fi Access Point
const char* ssid = "ESP32-CAR";
const char* password = "12345678";

WebServer server(80);
unsigned long perintahTerakhir = 0;

// Halaman Web Kontroler (buka 192.168.4.1 di HP)
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>ESP32 RC Controller</title>
  <style>
    body { background: #12121e; color: white; font-family: sans-serif; text-align: center; margin-top: 40px; }
    .grid { display: grid; grid-template-columns: repeat(3, 80px); gap: 12px; justify-content: center; margin-top: 30px; }
    button {
      width: 80px; height: 80px; font-size: 24px; border: none; border-radius: 12px;
      background: #1e293b; color: white; user-select: none; -webkit-user-select: none;
    }
    button:active { background: #3b82f6; }
    .stop { background: #ef4444; }
    .stop:active { background: #b91c1c; }
  </style>
</head>
<body>
  <h2>ESP32 RC CONTROLLER</h2>
  <div class="grid">
    <div></div>
    <button onmousedown="mulai('maju')" onmouseup="berhenti()" onmouseleave="berhenti()"
            ontouchstart="mulai('maju')" ontouchend="berhenti()">▲</button>
    <div></div>

    <button onmousedown="mulai('kiri')" onmouseup="berhenti()" onmouseleave="berhenti()"
            ontouchstart="mulai('kiri')" ontouchend="berhenti()">◀</button>
    <button class="stop" onclick="berhenti()">■</button>
    <button onmousedown="mulai('kanan')" onmouseup="berhenti()" onmouseleave="berhenti()"
            ontouchstart="mulai('kanan')" ontouchend="berhenti()">▶</button>

    <div></div>
    <button onmousedown="mulai('mundur')" onmouseup="berhenti()" onmouseleave="berhenti()"
            ontouchstart="mulai('mundur')" ontouchend="berhenti()">▼</button>
    <div></div>
  </div>

  <script>
    let timer;
    function kirim(cmd) {
      fetch('/' + cmd).catch(() => {});
    }
    function mulai(cmd) {
      clearInterval(timer);
      kirim(cmd);
      // Kirim ulang perintah tiap 200ms selama tombol ditekan (agar tidak kena timeout 500ms)
      timer = setInterval(() => kirim(cmd), 200);
    }
    function berhenti() {
      clearInterval(timer);
      kirim('stop');
    }
  </script>
</body>
</html>
)rawliteral";

// Fungsi dasar pengatur motor
void setMotor(int a, int b, int c, int d) {
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}

void maju()       { setMotor(HIGH, LOW, HIGH, LOW); }
void mundur()     { setMotor(LOW, HIGH, LOW, HIGH); }
void belokKiri()  { setMotor(LOW, HIGH, HIGH, LOW); }
void belokKanan() { setMotor(HIGH, LOW, LOW, HIGH); }
void berhenti()   { setMotor(LOW, LOW, LOW, LOW); }

void handlePerintah(void (*aksi)()) {
  aksi();
  perintahTerakhir = millis();
  server.send(200, "text/plain", "OK");
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  berhenti();

  // Membuat jaringan Wi-Fi sendiri (AP Mode)
  WiFi.softAP(ssid, password);

  // Routing URL kontroler
  server.on("/", []() { server.send(200, "text/html", htmlPage); });
  server.on("/maju",   []() { handlePerintah(maju); });
  server.on("/mundur", []() { handlePerintah(mundur); });
  server.on("/kiri",   []() { handlePerintah(belokKiri); });
  server.on("/kanan",  []() { handlePerintah(belokKanan); });
  server.on("/stop",   []() { handlePerintah(berhenti); });

  server.begin();
}

void loop() {
  server.handleClient();

  // Pengaman otomatis: berhenti jika tidak ada perintah selama > 500 ms
  if (millis() - perintahTerakhir > 500) {
    berhenti();
  }
}
