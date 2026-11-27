#include <Servo.h>

// Pin Ultrasonik
#define TRIG_PIN D5
#define ECHO_PIN D6

// Pin Servo
#define SERVO_PIN D4

Servo servo;
long duration;
int distance;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servo.attach(SERVO_PIN);
  servo.write(0); // posisi awal servo
}

void loop() {
  // Kirim trigger 10 mikrodetik ke sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Hitung durasi pantulan echo
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Kalau jarak < 15 cm → buka tutup servo
  if (distance < 15) {
    servo.write(180);   // buka
    delay(500);        // tunggu 0,5 detik (lebih cepat)
    servo.write(0);    // tutup lagi
    delay(300);        // delay kecil biar servo stabil
  }

  delay(100); // loop lebih cepat (0,1 detik)
}
