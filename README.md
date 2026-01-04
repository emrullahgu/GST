# Gömülü Sistem Simülatörü

Donanıma ihtiyaç duymadan gömülü sistemleri test edebileceğin bir simülasyon yazılımı.

## Ne İşe Yarar?

Arduino, Raspberry Pi gibi kartlara kod yazmadan önce, bilgisayarında sistemini test edebilirsin. Sensörler, motorlar, PID kontrol, Kalman filtresi gibi algoritmalar hazır.

## Neler Var?

### 🎮 Hazır Örnekler
- **Sıcaklık Kontrolü**: Oda ısıtma/soğutma simülasyonu
- **Motor Kontrolü**: PID ile motor hız kontrolü
- **Kalman Filter**: Gürültülü sensör verilerini temizleme
- **RTOS Sistemi**: Çoklu görev yönetimi
- **Otonom Araç**: Basit sürüş simülasyonu
- **Drone Kontrolü**: State machine ile uçuş kontrolü

### 🧰 Kullanabileceğin Modüller
- PID Controller (P, I, D ayarlanabilir)
- Kalman Filter (sensör füzyonu)
- State Machine (FSM)
- Task Scheduler (RTOS benzeri)
- 12 çeşit sensör (sıcaklık, mesafe, gyro...)
- 12 çeşit aktüatör (motor, servo, LED...)

### 📊 Veri Analizi
- CSV'ye aktarma (Excel/MATLAB için)
- Grafikler ve karşılaştırmalar
- İstatistiksel analiz
- GUI ile görselleştirme

## Nasıl Kullanılır?

### Windows'ta Hızlı Başlangıç

1. **Programları Çalıştır**:
```powershell
RUN.ps1
```
Menüden istediğin örneği seç, çalıştır.

2. **Kendi Kodunu Yaz**:
```cpp
#include "SimulationCore.h"
#include "Sensor.h"
#include "PIDController.h"

int main() {
    SimulationCore sim;
    
    // Sıcaklık sensörü ekle
    auto sensor = std::make_shared<TemperatureSensor>("temp1");
    sim.addComponent(sensor);
    
    // PID kontrolör ayarla
    PIDController pid(2.0, 0.5, 0.1);  // Kp, Ki, Kd
    
    // Simülasyonu başlat
    sim.run(1000);  // 1000ms çalıştır
    
    return 0;
}
```

3. **Derle ve Çalıştır**:
```powershell
cd build
cmake --build . --config Release
.\senin_program.exe
```

## Kurulum

### Gereksinimler
- Windows 10/11
- C++ derleyici (MinGW veya Visual Studio)
- Python 3.x (grafik araçları için)

### Adım Adım
1. **MinGW Kur** (MSYS2 ile):
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake
```

2. **Projeyi Derle**:
```powershell
mkdir build
cd build
cmake -G "Ninja" -DCMAKE_CXX_COMPILER=g++ ..
cmake --build . --config Release
```

3. **Python Araçları** (opsiyonel):
```powershell
pip install pandas matplotlib numpy seaborn
python benchmark_analyzer.py
```

## Örnek Çıktılar

### Motor PID Kontrolü
```
Zaman(s) | Hedef(RPM) | Gerçek(RPM) | PWM(%) | Hata(RPM)
---------|------------|-------------|--------|----------
   0.00 |       1000 |          19 |  100.0 |       981
   0.50 |       1000 |        1054 |    0.0 |       -54
   0.99 |       1000 |        1016 |    0.0 |       -16
```

### Kalman Filter
```
=== Performance Comparison ===
Raw Sensor Error:
  Mean: 3.28°C
  Std Dev: 2.24°C

Kalman Filter Error:
  Mean: 0.93°C
  Improvement: 71.8%
```

## Proje Yapısı

```
GST/
├── build/              # Derlenmiş programlar (.exe)
├── src/                # Kaynak kodlar (14 modül)
├── include/            # Header dosyaları
├── examples/           # Örnek programlar (8 adet)
├── reports/            # Grafik ve analizler
├── docs/               # Detaylı dokümantasyon
├── RUN.ps1             # Hızlı başlat scripti
└── CMakeLists.txt      # Build ayarları
```

## Performans

- **Hız**: Gerçek zamanlı simülasyon
- **Bellek**: Modül başına 18-33 KB
- **Hassasiyet**: %90+ doğruluk
- **CPU**: %0.5-5 kullanım

## Thesis/Proje Olarak Kullanım

Bu yazılım lisans/yüksek lisans bitirme projesi için kullanılabilir:

✅ 3,261 satır profesyonel C++ kodu  
✅ 14 modül, 8 hazır örnek  
✅ Publication-quality grafikler  
✅ Kapsamlı dokümantasyon  
✅ Test sonuçları ve benchmarklar  

## Katkıda Bulunma

1. Fork'la
2. Branch oluştur (`git checkout -b yeni-ozellik`)
3. Commit'le (`git commit -am 'Yeni özellik eklendi'`)
4. Push'la (`git push origin yeni-ozellik`)
5. Pull Request aç

## Lisans

MIT License - İstediğin gibi kullanabilirsin.

## İletişim

Sorularını GitHub Issues'da sorabilirsin.

## Teşekkürler

Bu proje modern C++17, PID kontrol teorisi, Kalman filtresi ve gerçek zamanlı sistemler üzerine kurulu. Embedded sistemler öğrenmek isteyenler için ideal bir başlangıç noktası.

---

**Not**: Programları çalıştırmadan önce `RUN.ps1` scriptini kullan, daha kolay!
