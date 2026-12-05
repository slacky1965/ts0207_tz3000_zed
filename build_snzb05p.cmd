@echo off
setlocal
rem Build script for Zbeacon/SONOFF SNZB-05P (EWN-8258FAT1BA, TLSR8258, 1M flash)
rem button PC1, LED PC4, leak PB6, battery ADC PC5

set TC32_BIN=C:\TelinkSDK\opt\tc32\bin
rem TC32 toolchain includes its own Cygwin make, sh, cp, rm, mkdir and python3 wrapper
set PATH=%TC32_BIN%;%PATH%
cd /d "%~dp0"

set PROJ=snzb_05p_0x1a_zed
rem Verified hardware: battery ADC PB4, leak PB6 active-high, LED PC4, button PC1
set DEF=-DBOARD=BOARD_SNZB_05P -DLEAK_ACTIVE_HIGH -DVBAT_INTERNAL -DBATTERY_ON_BUTTON

make clean PROJECT_NAME=%PROJ% PROJECT_DEF="%DEF%" VERSION_RELEASE=V1.0 VERSION_BUILD=05
if errorlevel 1 goto :fail
make all PROJECT_NAME=%PROJ% PROJECT_DEF="%DEF%" VERSION_RELEASE=V1.0 VERSION_BUILD=05
if errorlevel 1 goto :fail

echo.
echo Build finished. Output files:
echo   out\%PROJ%.bin
echo   bin\%PROJ%_V1.0.05.bin
echo   bin\6565-021a-10053001-%PROJ%.zigbee     (OTA for custom firmware)
echo   bin\1286-0202-1111114b-%PROJ%.zigbee     (OTA from stock Sonoff/Tuya firmware)
exit /b 0

:fail
echo BUILD FAILED
exit /b 1
