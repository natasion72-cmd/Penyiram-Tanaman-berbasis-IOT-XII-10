// Program Kontrol Penyiram Otomatis (Lidah Mertua)
// Sensor Logika: Nilai TINGGI = KERING (0-1023)
// Aksi: Pompa NYALA jika KERING (Logic LOW pada Relay D7)

// --- PENGATURAN PIN ---
const int relayPin = 7; 		// Pin Digital untuk kontrol Relay (Active LOW)
const int soilSensorPin = A0; 	// Pin Analog untuk Sensor Kelembaban Tanah

// --- PENGATURAN AMBANG BATAS & DURASI ---
// Lidah Mertua memerlukan tanah yang sangat kering.
const int AMBANG_SIRAM_NYALA = 700; // Jika nilai >= 700 (Sangat Kering), pompa NYALA.
const long DURASI_SIRAM_MS = 5000;  // 5 detik durasi penyiraman (Sesuaikan volume air Anda)

// Variabel Status dan Pembacaan
int soilValue = 0;
bool isWatering = false; 		// Status: true jika pompa sedang berjalan dalam durasi 5s.
unsigned long lastWateredTime = 0; // Waktu (millis()) saat penyiraman dimulai.

void setup() {
	Serial.begin(9600);
	Serial.println("=========================================");
	Serial.println("Sistem Penyiram Otomatis Lidah Mertua Aktif.");
	Serial.println("Sensor Logika: Tinggi = KERING. Non-Blocking Control.");
	Serial.println("=========================================");

	pinMode(relayPin, OUTPUT);
	digitalWrite(relayPin, HIGH); // Pastikan kondisi awal OFF (Active LOW -> HIGH = OFF)
}

// Fungsi Penyiraman Non-Blocking
void siramTanamanTerbatas() {
    
	// Bagian 1: Memulai penyiraman jika kondisi kering terpenuhi
    if (!isWatering) {
        Serial.println(">>> MEMULAI PENYIRAMAN TERBATAS...");
        digitalWrite(relayPin, LOW); // Pompa NYALA
        isWatering = true;
        lastWateredTime = millis();
    }

	// Bagian 2: Mematikan penyiraman setelah durasi terpenuhi
	// Cek apakah mode penyiraman aktif DAN durasi sudah tercapai
    if (isWatering && (millis() - lastWateredTime >= DURASI_SIRAM_MS)) {
        digitalWrite(relayPin, HIGH); // Pompa MATI
        isWatering = false; // Reset status
        Serial.println(">>> PENYIRAMAN SELESAI.");
    }
}

void loop() {
    // 1. Baca Nilai Sensor Kelembaban
    soilValue = analogRead(soilSensorPin);
    
    String kondisiTanah = "";

    // A. Cek Status Penyiraman yang Sedang Berjalan
    if (isWatering) {
        siramTanamanTerbatas(); // Lanjutkan proses penghitungan waktu siram
        kondisiTanah = "SIRAM AKTIF";
    
    // B. Cek Kondisi untuk MEMULAI Penyiraman
    } else if (soilValue >= AMBANG_SIRAM_NYALA) {
        
        // KONDISI: SANGAT KERING (Mulai Siram)
        siramTanamanTerbatas(); // Panggil fungsi untuk memulai penyiraman
        kondisiTanah = "SANGAT KERING";
        
    // C. Kondisi Normal (Cukup Air, Pompa Mati)
    } else {
        
        digitalWrite(relayPin, HIGH); // Pastikan Pompa MATI
        
        // Tentukan label kondisi tanah
        if (soilValue >= 500) { // Nilai 500-699 (Tinggi = Kering)
            kondisiTanah = "CUKUP KERING";
        } else { // Nilai 0-499 (Rendah = Basah)
            kondisiTanah = "BASAH/LEMBAB";
        }
    }

    // Tampilkan Indikator Kelembaban di Serial Monitor
    Serial.print("Nilai: ");
    Serial.print(soilValue);
    Serial.print(" | Kondisi: ");
    Serial.print(kondisiTanah);
    Serial.print(" | Pump: ");
    
    if (digitalRead(relayPin) == LOW) { 
        Serial.println("NYALA");
    } else {
        Serial.println("MATI");
    }

    // Jeda 1 detik agar output serial tidak terlalu cepat
    delay(1000); 
}