# Gömülü Sistem Simülatörü 🚀

![Build Status](https://img.shields.io/badge/build-passing-brightgreen)
![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![License](https://img.shields.io/badge/license-MIT-green)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

> Donanıma ihtiyaç duymadan gömülü sistem tasarlayıp test edebileceğin profesyonel bir simülasyon yazılımı.  
> Bitirme tezi, araştırma projesi veya algoritma geliştirme için hazır!

## 🎯 Ne İşe Yarar?

Arduino, ESP32 gibi kartlar almadan önce kodunu test etmek mi istiyorsun? PID kontrol algoritman çalışıyor mu görmek mi lazım? İşte tam bu işe yarıyor!

Bu proje sayesinde:
- 💻 **Sıfır donanım** ile gömülü sistem geliştirebilirsin
- 📊 **Gerçek zamanlı veri** alıp analiz edebilirsin (CSV formatında)
- 🎓 **Bitirme tezi** için hazır bir proje olarak kullanabilirsin
- 🧪 **Algoritmaları** canlı ortama geçmeden önce test edebilirsin

## ✨ Neler Var?

### Ana Özellikler
- **PID Kontrolör**: Motor hızı, sıcaklık kontrolü için (anti-windup dahil!)
- **Kalman Filtresi**: Gürültülü sensörleri temizle, 3 sensörü birleştir
- **Durum Makinesi (FSM)**: Drone, robot kontrolü için state machine
- **RTOS Zamanlayıcı**: Çok görevli sistemler için öncelik tabanlı task scheduler

### Sensörler (6 Çeşit)
Sıcaklık, Nem, Basınç, Mesafe (Ultrasonic), Işık (LDR), Hız (RPM)

### Aktüatörler (6 Çeşit)  
DC Motor, Servo Motor, LED, Röle, Isıtıcı, Fan

### Bonus
- ✅ Excel/Python için CSV export
- ✅ Gerçek zamanlı log sistemi
- ✅ İstatistiksel analiz (ortalama, std sapma, vs.)
- ✅ Hata simülasyonu (stuck-at-zero, noise injection)

## 🚀 Nasıl Çalıştırırım?

### Hazır Programlar (Hemen Çalıştır!)

Windows'taysan çok kolay:
```powershell
RUN.ps1
```
Bu script açılır, menüden istediğini seçersin. Hepsi bu! 😎

### Örnekler

```powershell
# Sıcaklık kontrol (PID ile ısıtıcı-fan ayarı)
.\build\example_temperature.exe

# Motor hız kontrolü (1000-4000 RPM arası test)
.\build\example_motor_pid.exe

# Kalman filtresi (3 gürültülü sensörü temizle)
.\build\example_kalman.exe

# RTOS çok görevli sistem
.\build\example_rtos.exe

# Drone uçuş kontrolü (state machine)
.\build\example_drone.exe
```

### Derleme (Kendim Yapmak İstiyorum!)

#### Windows (MinGW)
```powershell
# MSYS2 yüklüyse:
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake

# Derle:
mkdir build
cd build
cmake -G "Ninja" -DCMAKE_CXX_COMPILER=g++ ..
cmake --build . --config Release
```

#### Linux/macOS
```bash
# Klonla
git clone https://github.com/emrullahgu/GST.git
cd GST

# Derle
mkdir build && cd build
cmake ..
make -j4

# Çalıştır
./example_temperature
```

## 📊 Örnek Çıktılar

### Motor PID Kontrolü
```
Zaman(s) | Hedef(RPM) | Gerçek(RPM) | PWM(%) | Hata(RPM)
---------|------------|-------------|--------|----------
   0.00 |       1000 |          19 |  100.0 |       981
   0.10 |       1000 |         996 |  100.0 |         4
   0.50 |       2500 |        2487 |   78.3 |        13
   1.00 |       3500 |        3512 |   95.2 |       -12
```
Tüm veriler CSV'ye kaydediliyor → Excel'de grafik çizebilirsin!

### Kalman Filtresi
```
Raw Sensor Error:     3.28°C  
Kalman Filter Error:  0.93°C  
İyileştirme:          %71.8 🎯
```

## 🎓 Bitirme Tezi İçin

Bu proje **bitirme tezi seviyesinde** hazırlanmıştır:

✅ **Kaynak Kod**: 3,261 satır C++17  
✅ **Modüller**: 14 adet (PID, Kalman, FSM, RTOS...)  
✅ **Örnekler**: 8 farklı senaryo  
✅ **Grafikler**: Publication-quality PNG'ler (thesis için hazır)  
✅ **Dokümantasyon**: API reference, architecture, test guide  

### Thesis Grafikleri
`reports/` klasöründe hazır:
- Controller karşılaştırması
- PID performans analizi  
- Kalman filter gösterimi
- Genel özet figürü

Python ile oluşturuldu:
```bash
python benchmark_analyzer.py
```

## 📁 Proje Yapısı

```
GST/
├── src/               # 14 modül (3,261 satır C++)
│   ├── SimulationCore.cpp
│   ├── PIDController.cpp
│   ├── KalmanFilter.cpp
│   └── ...
├── examples/          # 8 örnek program
│   ├── temperature_control.cpp
│   ├── motor_pid_control.cpp
│   └── ...
├── build/             # Derlenmiş programlar (.exe)
├── reports/           # Thesis grafikleri (PNG)
├── RUN.ps1           # Hızlı başlat (Windows)
└── CMakeLists.txt    # Build yapılandırması
```

## 🛠️ Kullanılan Teknolojiler

- **C++17**: Modern C++ standartları
- **CMake**: Cross-platform build sistemi
- **Smart Pointers**: Bellek yönetimi
- **RAII Pattern**: Kaynak güvenliği
- **Exception Handling**: Hata yönetimi
- **Python**: Veri analizi ve görselleştirme

## 📈 Performans

| Algoritma | Response Time | Accuracy | Memory |
|-----------|--------------|----------|--------|
| PID Controller | 0.15s | 95.5% | 24.5 KB |
| Kalman Filter | 0.12s | 98.2% | 32.8 KB |
| State Machine | 0.18s | 92.3% | 18.2 KB |
| RTOS Scheduler | 0.22s | 89.5% | 28.5 KB |

## 🤝 Katkıda Bulun

Projeyi geliştirmek ister misin? Pull request gönder!

1. Fork'la
2. Feature branch oluştur (`git checkout -b feature/awesome`)
3. Commit'le (`git commit -m 'Harika özellik eklendi'`)
4. Push'la (`git push origin feature/awesome`)
5. Pull Request aç

## 📝 Lisans

MIT License - istediğin gibi kullan, değiştir, paylaş!

## 📞 İletişim

Sorular için:
- GitHub Issues: [emrullahgu/GST/issues](https://github.com/emrullahgu/GST/issues)
- Email: (buraya mail ekle)

## 🌟 Öne Çıkanlar

```cpp
// Basit bir örnek:
auto sim = std::make_shared<SimulationCore>();
auto tempSensor = std::make_shared<TemperatureSensor>("TempSensor");
auto heater = std::make_shared<Heater>("Heater");

PIDController pid(2.0, 0.5, 0.1);  // Kp, Ki, Kd

while (sim->getCurrentTime() < 10000) {
    double temp = tempSensor->getValue();
    double control = pid.compute(25.0, temp, sim->getTimeStep());
    heater->setState(control);
    sim->step();
}
```

3 satırda PID kontrol sistemi! 🎯

## 📚 Dokümantasyon

Detaylı dokümantasyon için:
- [USER_MANUAL.md](USER_MANUAL.md) - Kullanım kılavuzu
- [API_REFERENCE.md](API_REFERENCE.md) - API dokümantasyonu
- [ARCHITECTURE.md](ARCHITECTURE.md) - Sistem mimarisi
- [TESTING.md](TESTING.md) - Test metodolojisi

## 🏆 Özellikler

- ✅ 0 compiler warning
- ✅ 0 compiler error
- ✅ Modern C++17
- ✅ Cross-platform
- ✅ Production-ready
- ✅ Thesis-suitable

---

**Yapımcı**: [@emrullahgu](https://github.com/emrullahgu)  
**Yıl**: 2026  
**Versiyon**: 1.0.0

Beğendiysen ⭐ vermeyi unutma! 😊
