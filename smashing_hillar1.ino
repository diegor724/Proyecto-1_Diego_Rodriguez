// Pines de hardware
const int PIN_TEMP   = A0; // Sensor TMP36
const int PIN_PIR    = 2;  // Sensor de movimiento PIR
const int PIN_LAMPARA = 4; // Control de lámpara (12V simulada)
const int PIN_MOTOR  = 9;  // Pin PWM (~) para velocidad del motor DC

// Umbrales de temperatura (°C) y valores PWM
const float TEMP_MINIMA = 15.0;
const float TEMP_MEDIA  = 30.0;
const float TEMP_MAXIMA = 50.0;

const int PWM_MINIMO = 50;
const int PWM_MEDIO  = 150;
const int PWM_MAXIMO = 255;

float leerTemperaturaC() {
  int lecturaADC = analogRead(PIN_TEMP);
  float voltaje = lecturaADC * (5.0 / 1023.0);
  // TMP36: 0.5V a 0°C y 10 mV/°C (0.01V por grado)
  return (voltaje - 0.5) * 100.0;
}

int calcularVelocidadPWM(float tempC, bool hayPersona) {
  // Emergencia por alta temperatura: máxima velocidad sin importar presencia
  if (tempC >= TEMP_MAXIMA) {
    return PWM_MAXIMO;
  }

  // Por debajo de 50°C, sin persona presente: ventilador apagado
  if (!hayPersona) {
    return 0;
  }

  // Hay persona y temperatura < 50°C: velocidad proporcional por tramos
  if (tempC <= TEMP_MINIMA) {
    return PWM_MINIMO;
  } else if (tempC <= TEMP_MEDIA) {
    // Interpolación lineal entre 15°C (PWM 50) y 30°C (PWM 150)
    float ratio = (tempC - TEMP_MINIMA) / (TEMP_MEDIA - TEMP_MINIMA);
    return (int)round(PWM_MINIMO + ratio * (PWM_MEDIO - PWM_MINIMO));
  } else {
    // Interpolación lineal entre 30°C (PWM 150) y <50°C (hacia PWM 255)
    float ratio = (tempC - TEMP_MEDIA) / (TEMP_MAXIMA - TEMP_MEDIA);
    int pwm = (int)round(PWM_MEDIO + ratio * (PWM_MAXIMO - PWM_MEDIO));
    return constrain(pwm, PWM_MEDIO, PWM_MAXIMO);
  }
}

void setup() {
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_LAMPARA, OUTPUT);
  pinMode(PIN_MOTOR, OUTPUT);

  digitalWrite(PIN_LAMPARA, LOW);
  analogWrite(PIN_MOTOR, 0);

  Serial.begin(9600);
}

void loop() {
  float tempC = leerTemperaturaC();
  bool hayPersona = (digitalRead(PIN_PIR) == HIGH);

  // Lámpara encendida solo cuando hay persona
  digitalWrite(PIN_LAMPARA, hayPersona ? HIGH : LOW);

  // Velocidad del ventilador según temperatura y presencia
  int velocidadPWM = calcularVelocidadPWM(tempC, hayPersona);
  analogWrite(PIN_MOTOR, velocidadPWM);

  // Monitoreo en Serial Monitor de Tinkercad
  Serial.print("Temp: ");
  Serial.print(tempC, 1);
  Serial.print(" C | Persona: ");
  Serial.print(hayPersona ? "SI" : "NO");
  Serial.print(" | Lampara: ");
  Serial.print(hayPersona ? "ON" : "OFF");
  Serial.print(" | Motor PWM: ");
  Serial.println(velocidadPWM);

  delay(250);
}