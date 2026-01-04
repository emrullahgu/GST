# Embedded System Simulator - Quick Run Script
# UTF-8 encoding için chcp 65001 kullanır

[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$env:Path = "C:\msys64\mingw64\bin;" + $env:Path

Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "  GÖMÜLÜ SİSTEM SİMÜLATÖRÜ" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "1. Sıcaklık Kontrol Simülasyonu" -ForegroundColor Yellow
Write-Host "2. Motor PID Kontrol" -ForegroundColor Yellow
Write-Host "3. Kalman Filter Demo" -ForegroundColor Yellow
Write-Host "4. RTOS Multitask Sistemi" -ForegroundColor Yellow
Write-Host "5. Otonom Araç Simülasyonu" -ForegroundColor Yellow
Write-Host "6. Drone State Machine" -ForegroundColor Yellow
Write-Host "7. LED Blink Örneği" -ForegroundColor Yellow
Write-Host "8. Ana Program (Menü)" -ForegroundColor Yellow
Write-Host "9. Tüm Programları Sırayla Çalıştır" -ForegroundColor Yellow
Write-Host "0. Çıkış" -ForegroundColor Red
Write-Host ""

$choice = Read-Host "Seçiminiz (0-9)"

Set-Location "c:\Users\emrul\OneDrive\Masaüstü\GST\build"

switch ($choice) {
    "1" { .\example_temperature.exe }
    "2" { .\example_motor_pid.exe }
    "3" { .\example_kalman.exe }
    "4" { .\example_rtos.exe }
    "5" { .\example_autonomous.exe }
    "6" { .\example_drone.exe }
    "7" { .\example_led.exe }
    "8" { .\embedded_sim.exe }
    "9" {
        Write-Host "`n=== TÜM ÖRNEKLER ÇALIŞTIRILIYOR ===" -ForegroundColor Green
        
        Write-Host "`n[1/7] Sıcaklık Kontrol..." -ForegroundColor Cyan
        .\example_temperature.exe
        
        Write-Host "`n[2/7] Motor PID..." -ForegroundColor Cyan
        .\example_motor_pid.exe
        
        Write-Host "`n[3/7] Kalman Filter..." -ForegroundColor Cyan
        .\example_kalman.exe
        
        Write-Host "`n[4/7] RTOS..." -ForegroundColor Cyan
        .\example_rtos.exe
        
        Write-Host "`n[5/7] Otonom Araç..." -ForegroundColor Cyan
        .\example_autonomous.exe
        
        Write-Host "`n[6/7] Drone..." -ForegroundColor Cyan
        .\example_drone.exe
        
        Write-Host "`n[7/7] LED Blink..." -ForegroundColor Cyan
        .\example_led.exe
        
        Write-Host "`n=== TÜM ÖRNEKLER TAMAMLANDI ===" -ForegroundColor Green
    }
    "0" { 
        Write-Host "Çıkılıyor..." -ForegroundColor Yellow
        exit 
    }
    default { 
        Write-Host "Geçersiz seçim!" -ForegroundColor Red 
    }
}

Write-Host ""
Write-Host "Programı kapatmak için bir tuşa basın..." -ForegroundColor Gray
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")
