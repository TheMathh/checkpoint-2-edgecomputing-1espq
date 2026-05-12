// -----------------------------------------------
// FIAP — Edge Computing & Computer Systems
// Checkpoint 2 — Vinheria Agnello
// Prof. Lucas Demetrius Augusto
//
// Integrantes:
//   Mateus Alves Borges        RM 571424
//   Arthur de Sá               RM 569526
//   Anthony Leal Monteiro      RM 569616
// -----------------------------------------------

#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ── Pinos ───────────────────────────────────────
#define PIN_DHT     6
#define PIN_LDR     A0
#define PIN_LED_G   8    // verde
#define PIN_LED_Y   9    // amarelo
#define PIN_LED_R   10   // vermelho
#define PIN_BUZZER  7

#define DHT_TYPE DHT22
DHT dht(PIN_DHT, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── Limites de temperatura (°C) ─────────────────
#define TEMP_OK_MIN   10.0
#define TEMP_OK_MAX   15.0
#define TEMP_ALT_MIN   8.0
#define TEMP_ALT_MAX  18.0

// ── Limites de umidade (%) ──────────────────────
#define HUM_OK_MIN   50.0
#define HUM_OK_MAX   70.0
#define HUM_ALT_MIN  40.0
#define HUM_ALT_MAX  80.0

// ── Limites de luminosidade (%) ─────────────────
#define LUZ_OK_MAX   30.0
#define LUZ_ALT_MAX  70.0

// ── Buzzer não-bloqueante ───────────────────────
bool buzzerLigado      = false;
unsigned long buzzerInicio = 0;
const unsigned long BUZZER_MS = 3000;

// ── Número de amostras LDR ──────────────────────
const int N_AMOSTRAS = 5;

// ── Protótipos ───────────────────────────────────
int  avaliaStatus(float val, float okMin, float okMax, float altMin, float altMax);
void atualizaLEDs(int status);
void exibeBloco(const char* linha0, float valor, const char* unidade, const char* rotulo);

// ================================================
void setup() {
  pinMode(PIN_LED_G,  OUTPUT);
  pinMode(PIN_LED_Y,  OUTPUT);
  pinMode(PIN_LED_R,  OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LDR,    INPUT);

  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Vinheria Agnello");
  lcd.setCursor(0, 1);
  lcd.print("  Iniciando...  ");
  delay(2000);
  lcd.clear();
}

// ================================================
void loop() {
  // ── Leitura do LDR (média) ──────────────────
  long soma = 0;
  for (int i = 0; i < N_AMOSTRAS; i++) {
    soma += analogRead(PIN_LDR);
    delay(100);
  }
  float ldrMedio = soma / (float)N_AMOSTRAS;
  float luz = map((long)ldrMedio, 1023, 0, 0, 100);

  // ── Leitura do DHT22 ────────────────────────
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Erro no sensor");
    lcd.setCursor(0, 1);
    lcd.print("Verifique DHT22");
    delay(4000);
    return;
  }

  // ── Avalia status ────────────────────────────
  int stTemp  = avaliaStatus(temp, TEMP_OK_MIN, TEMP_OK_MAX, TEMP_ALT_MIN, TEMP_ALT_MAX);
  int stHum   = avaliaStatus(hum,  HUM_OK_MIN,  HUM_OK_MAX,  HUM_ALT_MIN,  HUM_ALT_MAX);
  int stLuz   = (luz <= LUZ_OK_MAX) ? 0 : (luz <= LUZ_ALT_MAX) ? 1 : 2;
  int stGeral = max(stTemp, max(stHum, stLuz));

  // ── LEDs ─────────────────────────────────────
  atualizaLEDs(stGeral);

  // ── Buzzer (só quando crítico) ───────────────
  if (stGeral == 2 && !buzzerLigado) {
    buzzerLigado = true;
    buzzerInicio = millis();
    digitalWrite(PIN_BUZZER, HIGH);
  }
  if (buzzerLigado && millis() - buzzerInicio >= BUZZER_MS) {
    buzzerLigado = false;
    digitalWrite(PIN_BUZZER, LOW);
  }

  // ── Exibe temperatura ────────────────────────
  const char* msgTemp = (stTemp == 0) ? "Temp: OK" :
                        (temp > TEMP_OK_MAX) ? "Temp: ALTA" : "Temp: BAIXA";
  exibeBloco(msgTemp, temp, "C", "Temp.");
  delay(4000);

  // ── Exibe umidade ────────────────────────────
  const char* msgHum = (stHum == 0) ? "Umidade: OK" :
                       (hum > HUM_OK_MAX) ? "Umidade: ALTA" : "Umidade: BAIXA";
  exibeBloco(msgHum, hum, "%", "Umid.");
  delay(4000);

  // ── Exibe luminosidade ───────────────────────
  const char* msgLuz = (stLuz == 0) ? "Luz: OK" :
                       (stLuz == 1) ? "Meia Luz" : "Luz: ALTA";
  exibeBloco(msgLuz, luz, "%", "Luz");
  delay(4000);

  // ── Serial ───────────────────────────────────
  Serial.print("Temp="); Serial.print(temp);
  Serial.print("C  Hum="); Serial.print(hum);
  Serial.print("%  Luz="); Serial.print(luz);
  Serial.print("%  Status="); Serial.println(stGeral);
}

// ================================================
int avaliaStatus(float val, float okMin, float okMax, float altMin, float altMax) {
  if (val >= okMin  && val <= okMax)  return 0;
  if (val >= altMin && val <= altMax) return 1;
  return 2;
}

void atualizaLEDs(int status) {
  digitalWrite(PIN_LED_G, status == 0 ? HIGH : LOW);
  digitalWrite(PIN_LED_Y, status == 1 ? HIGH : LOW);
  digitalWrite(PIN_LED_R, status == 2 ? HIGH : LOW);
}

void exibeBloco(const char* linha0, float valor, const char* unidade, const char* rotulo) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(linha0);
  lcd.setCursor(0, 1);
  lcd.print(rotulo);
  lcd.print(": ");
  lcd.print(valor, 1);
  lcd.print(unidade);
}

2