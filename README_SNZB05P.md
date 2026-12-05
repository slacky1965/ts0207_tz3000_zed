# SNZB-05P (Zbeacon / EWN-8258FAT1BA) — кастомная прошивка

Вариант прошивки `slacky1965/ts0207_tz3000_zed` (v1.0.05) для датчика протечки
SNZB-05P на модуле EWN-8258FAT1BA (TLSR8258, 1 MB flash).

## Проверенная конфигурация (на реальном датчике)

| Сигнал | Пин | Логика | Комментарий |
|---|---|---|---|
| Кнопка | PC1 | active low, pull-up 1M | pin 3 модуля |
| LED | PC4 | active low | pin 7 модуля |
| Датчик протечки | PB6 | **active high**, pull-down 100K | pin 8; в норме 0, при протечке + |
| Батарея | внутренний VBAT ADC | множитель 275% | внешнего делителя на плате нет; GPIO к батарее не подключён |

По кнопке выполняется пере чтение ADC и отправка отчёта батареи (`BATTERY_ON_BUTTON`).
Долгое нажатие 5 с уводит в factory reset / pairing; добавлен workaround для MAC-адреса,
иначе после reset возникал `SYS_EXCEPTTION_COMMON_PARAM_ERROR`.

## Что изменено

- `src/common/board_snzb_05p.h` — новый board-файл (BOARD_SNZB_05P = 0x1A).
- `src/include/version_cfg.h`, `src/include/app_cfg.h` — регистрация платы.
- `src/app_leak.c`, `src/app_pm.c` — полярность датчика и wakeup-уровень.
- `makefile` — цель `snzb_05p_0x1a_zed`, OTA с `mfg=0x1286, image=0x0202`
  (взято из дампа `ff_512k_original.bin`) и обычный OTA `0x6565 / 0x021A`.
- `project.mk` — создаётся каталог `out/src/zcl` (иначе сборка с нуля падала).
- `build_snzb05p.cmd` — скрипт сборки с настроенным окружением TC32.

## Готовые файлы (`firmware/`)

- `snzb_05p_0x1a_zed_V1.0.05.bin` — прошивка для программатора (SWire, запись с 0x0).
- `1286-0202-1111114b-snzb_05p_0x1a_zed.zigbee` — OTA с **оригинальной** прошивки
  (overflow-версия `0x1111114b` гарантирует принятие обновления).
- `6565-021a-10053001-snzb_05p_0x1a_zed.zigbee` — OTA для обновления уже кастомной прошивки.

Размер прошивки 151636 байт;flash-map остаётся 512K (как у автора проекта),
верхняя половина 1M-флеша не используется. Bootloader не используется, старт с 0x0.

## Прошивка через zigbee2mqtt (OTA)

1. Положите `1286-0202-1111114b-snzb_05p_0x1a_zed.zigbee` в `zigbee2mqtt/images/`.
2. В `configuration.yaml`:
   ```yaml
   ota:
     zigbee_ota_override_index_location: local_ota_index/0x1a/local_ota_index.json
   ```
   (положите `zigbee2mqtt/local_ota_index/0x1a/local_ota_index.json` в каталог z2m).
3. Перезапустите z2m, разбудите датчик кнопкой и запустите проверку OTA.
4. После обновления удалите устройство из z2m, перезапустите z2m, включите
   сопряжение и зажмите кнопку ~5 сек до мигания LED.
5. Положите `zigbee2mqtt/snzb_05p_slacky.js` в `external_converters` — новое
   устройство определится как `Slacky-DIY / SNZB-05P-z-SlD` с `water_leak`.

## Внимание

Полярности выбраны «наиболее вероятно» и не проверены на железе. Перед OTA
желательно сохранить дамп оригинальной прошивки через SWD/SWire (у вас уже есть
`ff_512k_original.bin`). При неверной полярности датчик может беспрерывно
просыпаться или не видеть протечку — прошивку можно пересобрать за одну команду.
