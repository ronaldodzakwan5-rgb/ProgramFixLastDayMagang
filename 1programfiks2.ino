// Pin Driver Motor L298N 
#define ENA 14 // Enable motor kiri (PWM) (untuk mengatur kecepatan roda kiri)
#define IN1 18 // Arah motor kiri 1
#define IN2 19 // Arah motor kiri 2
#define ENB 4  // Enable motor kanan (PWM) (untuk mengatur kecepatan roda kanan)
#define IN3 27 // Arah motor kanan 1
#define IN4 26 // Arah motor kanan 2

// Pin Sensor Ultrasonik HC-SR04 
#define TRIG1 13 // depan
#define ECHO1 12
#define TRIG2 25 // kiri
#define ECHO2 33
#define TRIG3 32 // kanan
#define ECHO3 35 

// Konfigurasi umum robot 
#define JARAK_AMAN 25 // batas jarak aman (cm)
#define KECEPATAN 80 // kecepatan normal (PWM) (0-255)
#define KECEPATAN_BELOK 20 // kecepatan saat belok (PWM) 

// PWM properties
const int freq = 1000; // PWM frequency
const int pwmChannelA = 0; // PWM channel for motor A
const int pwmChannelB = 1; // PWM channel for motor B
const int resolution = 8; // 8-bit resolution (0-255)

// Channel PWM untuk ESP32 
#define CH_A 0 // channel PWM motor kiri
#define CH_B 1 // channel PWM motor kanan

int jarakDepan, jarakKiri, jarakKanan; // Menyimpan hasil bacaan dari ketiga sensor ultrasonik untuk setiap loop

// Fungsi membaca jarak dari sensor ultrasonic
int bacaJarak(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000); // untuk mengukur seberapa lama gelombang yang dipantulakn ke echo
  int jarak = durasi * 0.034 / 2; // kecepatan suara dibagi 2 karena gelombang bolak balik
  if (jarak == 0 || jarak > 400) jarak = 400;
  return jarak;
}

// Perintah yang bisa dipakai robot
void berhenti() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  ledcWrite(CH_A, 0);
  ledcWrite(CH_B, 0);
}

void maju() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(CH_A, KECEPATAN);
  ledcWrite(CH_B, KECEPATAN);
}

void mundur() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(CH_A, KECEPATAN);
  ledcWrite(CH_B, KECEPATAN);
}

void belok_kiri() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  ledcWrite(CH_A, KECEPATAN_BELOK);
  ledcWrite(CH_B, KECEPATAN_BELOK);
}

void belok_kanan() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  ledcWrite(CH_A, KECEPATAN_BELOK);
  ledcWrite(CH_B, KECEPATAN_BELOK);
}

// Setup awal 
void setup() {
  Serial.begin(115200);

  // ESP32 mengirim sinyal ke driver motor jadi pakai output semua
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Sensor Ultrasonic depan, kiri, kanan
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);
  pinMode(TRIG3, OUTPUT);
  pinMode(ECHO3, INPUT);

  //  buat ngatur kecepatan motor
  ledcSetup(CH_A, 1000, 8);  // ch
  ledcSetup(CH_B, 1000, 8);
  ledcAttachPin(ENA, CH_A);
  ledcAttachPin(ENB, CH_B);
  
  // Dsuruh berhenti dulu biar gak lansung jalan
  berhenti();
  Serial.println("Robot siap dijalankan...");
  delay(1000);
}

// Loop utama 
void loop() {
  // Baca semua sensor
  jarakDepan = bacaJarak(TRIG1, ECHO1);
  jarakKiri  = bacaJarak(TRIG2, ECHO2);
  jarakKanan = bacaJarak(TRIG3, ECHO3);

  // Tampilkan di Serial Monitor
  Serial.printf("Kiri: %d cm | Depan: %d cm | Kanan: %d cm\n", jarakKiri, jarakDepan, jarakKanan);

  // Logika utama robot
  if (jarakDepan > JARAK_AMAN) {
    if (jarakKiri < JARAK_AMAN) {
      Serial.println("Halangan kiri, belok kanan halus");
      belokKanan();
      delay(150);
    } else if (jarakKanan < JARAK_AMAN) {
      Serial.println("Halangan kanan, belok kiri halus");
      belokKiri();
      delay(150);
    } else {
      Serial.println("Lurus aman, maju");
      maju();
    }
  } 
  else {
    // Jika depan terhalang
    berhenti();
    delay(200);
    if (jarakKiri > jarakKanan) {
      Serial.println("Depan tertutup, belok kiri");
      belokKiri();
      delay(400);
    } else {
      Serial.println("Depan tertutup, belok kanan");
      belokKanan();
      delay(400);
    }
  }

  delay(1000);
}