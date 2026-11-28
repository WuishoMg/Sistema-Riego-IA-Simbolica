// Arduino Uno: inicio manual por pulsador D3-GND.
// Prueba con bomba desconectada hasta validar rele y flotador.
// Arrancar con tierra seca: referencia relativa, no porcentaje de humedad.
const byte SENSOR = A0;
const byte FLOTADOR = 2;
const byte BOTON = 3;
const byte RELE = 7;
const byte ZUMBADOR = 8;
const byte LED_ROJO = 9;
const byte LED_VERDE = 10;
const byte RELE_ACTIVO = LOW;  // Verificar en el modulo real.
const byte RELE_INACTIVO = HIGH;
const unsigned long ANTIRREBOTE_MS = 40;
const unsigned long NIVEL_ESTABLE_MS = 500;
const unsigned long TIEMPO_MAXIMO = 10000UL;
const int CAMBIO_HUMEDO = 100;
const int CAMBIO_SECO = 50;

enum Estado { ESPERA, REGANDO, FIN_HUMEDO, FALLO_TIEMPO, FALLO_AGUA };
Estado estado = ESPERA;
bool botonAnterior = HIGH;
bool botonEstable = HIGH;
bool cierrePendiente = false;
bool hayAgua = false;
unsigned long ultimoCambioBoton = 0;
unsigned long desdeCierre = 0;
unsigned long inicioRiego = 0;
unsigned long ultimaImpresion = 0;
int referenciaSeca = 0;
int humedad = 0;
int cambio = 0;

int leerSensor() {
  long suma = 0;
  for (byte i = 0; i < 16; i++) suma += analogRead(SENSOR);
  return suma / 16;
}

bool nuevaPulsacion(unsigned long ahora) {
  bool lectura = digitalRead(BOTON);
  if (lectura != botonAnterior) {
    botonAnterior = lectura;
    ultimoCambioBoton = ahora;
  }
  if (ahora - ultimoCambioBoton >= ANTIRREBOTE_MS &&
      lectura != botonEstable) {
    botonEstable = lectura;
    return botonEstable == LOW;
  }
  return false;
}

void actualizarTanque(unsigned long ahora) {
  // Abierto/desconectado: bloqueo inmediato. Cerrado: confirmar 500 ms.
  if (digitalRead(FLOTADOR) == HIGH) {
    cierrePendiente = false;
    hayAgua = false;
    digitalWrite(RELE, RELE_INACTIVO);
  } else {
    if (!cierrePendiente) {
      cierrePendiente = true;
      desdeCierre = ahora;
    }
    hayAgua = ahora - desdeCierre >= NIVEL_ESTABLE_MS;
  }
}

void mostrarEstado() {
  Serial.print(F("TANQUE: "));
  if (hayAgua) Serial.print(F("AGUA DISPONIBLE"));
  else if (cierrePendiente) Serial.print(F("CONFIRMANDO NIVEL"));
  else Serial.print(F("NIVEL BAJO / CONTACTO ABIERTO"));

  Serial.print(F(" | HUMEDAD ADC: "));
  Serial.print(humedad);
  Serial.print(F(" | CAMBIO: "));
  Serial.print(cambio);
  if (cambio <= CAMBIO_SECO) Serial.print(F(" (SECO)"));
  else if (cambio >= CAMBIO_HUMEDO) Serial.print(F(" (HUMEDO)"));
  else Serial.print(F(" (INTERMEDIO)"));

  Serial.print(F(" | ESTADO: "));
  switch (estado) {
    case ESPERA: Serial.print(F("ESPERANDO PULSADOR")); break;
    case REGANDO: Serial.print(F("REGANDO")); break;
    case FIN_HUMEDO: Serial.print(F("FINALIZADO POR HUMEDAD")); break;
    case FALLO_TIEMPO: Serial.print(F("ALARMA: LIMITE DE 10 S")); break;
    case FALLO_AGUA: Serial.print(F("ALARMA: NIVEL BAJO DURANTE RIEGO")); break;
  }
  if (estado != REGANDO) {
    if (!hayAgua) Serial.print(F(" | INICIO BLOQUEADO: NIVEL"));
    else if (cambio > CAMBIO_SECO) Serial.print(F(" | SIN SOLICITUD: SUELO NO SECO"));
    else Serial.print(F(" | LISTO: PRESIONA EL PULSADOR"));
  }
  Serial.println();
}

void setup() {
  digitalWrite(RELE, RELE_INACTIVO);
  pinMode(RELE, OUTPUT);
  pinMode(FLOTADOR, INPUT_PULLUP);
  pinMode(BOTON, INPUT_PULLUP);
  pinMode(ZUMBADOR, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  digitalWrite(ZUMBADOR, LOW);
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_VERDE, LOW);
  Serial.begin(9600);
  Serial.println(F("INICIO MANUAL. Rele apagado. Prueba SIN bomba."));
  Serial.println(F("Mantener sensor en tierra seca durante 3 segundos."));
  delay(1000);
  long suma = 0;
  for (byte i = 0; i < 40; i++) {
    suma += leerSensor();
    actualizarTanque(millis());
    delay(50);
  }
  referenciaSeca = suma / 40;
  humedad = leerSensor();
  cambio = abs(humedad - referenciaSeca);
  actualizarTanque(millis());
  // Si arranca con boton presionado, exigir soltar y volver a presionar.
  botonAnterior = botonEstable = digitalRead(BOTON);
  ultimoCambioBoton = millis();
  ultimaImpresion = millis();
  Serial.print(F("Referencia seca ADC: "));
  Serial.println(referenciaSeca);
  Serial.println(F("Flotador: cerrado=agua. Lecturas relativas, NO porcentajes."));
  Serial.println(F("Cada ciclo requiere pulsacion nueva. RESET recalibra en seco."));
  mostrarEstado();
}

void loop() {
  unsigned long ahora = millis();
  actualizarTanque(ahora);
  humedad = leerSensor();
  cambio = abs(humedad - referenciaSeca);
  bool pulsacion = nuevaPulsacion(ahora);
  Estado anterior = estado;

  if (estado == REGANDO) {
    // Una pulsacion durante el riego no prolonga ni reinicia el temporizador.
    if (!hayAgua) estado = FALLO_AGUA;
    else if (cambio >= CAMBIO_HUMEDO) estado = FIN_HUMEDO;
    else if (ahora - inicioRiego >= TIEMPO_MAXIMO) estado = FALLO_TIEMPO;
  } else if (pulsacion) {
    if (!hayAgua) {
      Serial.println(F("INICIO RECHAZADO: falta agua o nivel sin confirmar."));
    } else if (cambio > CAMBIO_SECO) {
      Serial.println(F("INICIO RECHAZADO: suelo no seco."));
    } else {
      estado = REGANDO;
      inicioRiego = ahora;
    }
  }

  bool regando = estado == REGANDO;
  digitalWrite(RELE, regando ? RELE_ACTIVO : RELE_INACTIVO);
  digitalWrite(LED_VERDE, regando ? HIGH : LOW);
  bool alarma = estado == FALLO_TIEMPO || estado == FALLO_AGUA;
  bool pulso = alarma && ((ahora / 500UL) % 2 == 0);
  // Nivel bajo en espera: rojo fijo y sin zumbador. Fallo de riego: pulsos.
  digitalWrite(LED_ROJO, (alarma ? pulso : !hayAgua) ? HIGH : LOW);
  digitalWrite(ZUMBADOR, pulso ? HIGH : LOW);

  if (estado != anterior || ahora - ultimaImpresion >= 10000UL) {
    ultimaImpresion = ahora;
    mostrarEstado();
  }
}
