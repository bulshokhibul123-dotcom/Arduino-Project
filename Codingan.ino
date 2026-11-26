#include <Servo.h>

Servo myservo;

// Konfigurasi pin sesuai rangkaian
const int trigPin = 6;
const int echoPin = 7;
const int servoPin = 9;

// Pengaturan tong sampah
const int sudutBuka = 90;
const int sudutTutup = 0;
const float batasJarak = 20.0;

unsigned long durasi;
float jarak;

unsigned long waktuDeteksi = 0;
const unsigned long waktuTunggu = 3000;

bool tutupTerbuka = false;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  digitalWrite(trigPin, LOW);

  myservo.attach(servoPin);
  myservo.write(sudutTutup);

  Serial.println("Tong Sampah Otomatis Siap");
}

void loop() {

  // Mengirim gelombang ultrasonik
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Membaca pantulan gelombang
  durasi = pulseIn(echoPin, HIGH, 30000UL);

  // Menghitung jarak dalam cm
  jarak = durasi * 0.0343 / 2.0;

  // Menampilkan jarak
  Serial.print("Jarak: ");

  if (durasi == 0) {
    Serial.println("Tidak terdeteksi");
  } else {
    Serial.print(jarak);
    Serial.println(" cm");
  }

  // Membuka tutup jika objek terdeteksi
  if (durasi > 0 && jarak >= 2 && jarak <= batasJarak) {

    waktuDeteksi = millis();

    if (!tutupTerbuka) {
      myservo.write(sudutBuka);
      tutupTerbuka = true;

      Serial.println("Tong sampah terbuka");
    }
  }

  // Menutup setelah objek menjauh
  else if (tutupTerbuka &&
           millis() - waktuDeteksi >= waktuTunggu) {

    myservo.write(sudutTutup);
    tutupTerbuka = false;

    Serial.println("Tong sampah tertutup");
  }

  delay(100);
}