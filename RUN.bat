@echo off
chcp 65001 >nul 2>&1
cd /d "%~dp0build"

echo ========================================
echo   GOMULU SISTEM SIMULASYON PROGRAMLARI
echo ========================================
echo.
echo 1. Sicaklik Kontrol
echo 2. Motor PID Kontrol
echo 3. Kalman Filter Demo
echo 4. RTOS Multitask
echo 5. Otonom Arac
echo 6. Drone State Machine
echo 7. LED Blink
echo 8. Ana Program
echo 9. Cikis
echo.
choice /C 123456789 /N /M "Secim (1-9): "

if errorlevel 9 goto end
if errorlevel 8 goto main
if errorlevel 7 goto led
if errorlevel 6 goto drone
if errorlevel 5 goto auto
if errorlevel 4 goto rtos
if errorlevel 3 goto kalman
if errorlevel 2 goto motor
if errorlevel 1 goto temp

:temp
example_temperature.exe
pause
goto end

:motor
example_motor_pid.exe
pause
goto end

:kalman
example_kalman.exe
pause
goto end

:rtos
example_rtos.exe
pause
goto end

:auto
example_autonomous.exe
pause
goto end

:drone
example_drone.exe
pause
goto end

:led
example_led.exe
pause
goto end

:main
embedded_sim.exe
pause
goto end

:end
