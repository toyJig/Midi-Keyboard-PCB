# Midi-Keyboard-PCB
A simple small MIDI Keyboard PCB designed for Half Life Hack Club with buttons, sliders, potentiometer and mcu.

## Bill of materials

Selected product pages and fixed planning prices, in USD. The estimate assumes JLCPCB's five-board fabrication minimum and two-board SMT assembly minimum.

| Qty/board | Qty/order | Ref. | Part or service | Unit / fee estimate | Order cost | Source / JLCPCB status |
| ---: | ---: | --- | --- | ---: | ---: | --- |
| 1 | 5 PCBs; 2 assembled | PCB, D2, J2 | 2-layer FR-4, 1.6 mm, 98.5 × 75.5 mm; ENIG; J2 touch copper; SMT assembly of D2 on two boards | $3.60 / PCB + $11.01 / order | $29.01 | [JLCPCB fabrication](https://cart.jlcpcb.com/quote) and [PCBA](https://jlcpcb.com/capabilities/pcb-capabilities) |
| 1 | 1 | U1 | Waveshare ESP32-S3-Zero (4 MB Flash / 2 MB PSRAM, no headers) | $5.49 / module | $5.49 | [Waveshare SKU 25081](https://www.waveshare.com/esp32-s3-zero.htm?sku=25081) |
| 1 | 1 | D2 | OPSCO SK6805-EC15, LCSC C2890035 | $0.05 / LED | $0.05 | [LCSC part](https://www.lcsc.com/product-detail/C2890035.html); JLCPCB Extended |
| 3 | 1 10-pack | SW1–SW3 | Kailh Choc V1 Red (PG1350), 10 per pack | $4.50 / pack | $4.50 | [Choc V1 product](https://chosfox.com/products/kailh-chocs); through-hole, hand-solder |
| 1 | 1 | SW5 | Alps Alpine EC11E15204A3 rotary encoder | $4.41 / encoder | $4.41 | [DigiKey part](https://www.digikey.com/en/products/detail/alps-alpine/EC11E15204A3/21721644); through-hole, hand-solder |
| 2 | 2 | RV1–RV2 | Bourns PTA1543-2015CPB103, 10 kΩ linear | $1.58 / potentiometer | $3.16 | [DigiKey part](https://www.digikey.com/en/products/detail/bourns-inc/PTA1543-2015CPB103/PTA1543-2015CPB103-ND/3781165); through-hole, hand-solder |
|  |  |  | **TOTAL (5 PCBs, JLC assembly minimum 2)** |  | **$46.62** | **Shipping/tax/duties excluded** |


## Firmware starter

Starter firmware is in [firmware/MidiTouchpad/MidiTouchpad.ino](./firmware/MidiTouchpad/MidiTouchpad.ino). It scans the seven touch inputs, three switches, two sliders, rotary encoder, and NeoPixel, and sends USB MIDI notes and control changes.

The schematic connects seven touch electrodes (`TOUCH1`–`TOUCH7`, GPIO7–GPIO13), and the sketch uses all seven. The default notes are C4 through F#4 (four white keys and three black keys); edit `KEY_NOTES` near the top of the sketch to change the pitches.

View the PCB Here!:

[![View PCB on KiCanvas](https://hack.club/pcb-badge)](https://kicanvas.org/?repo=https%3A%2F%2Fgithub.com%2FtoyJig%2FMidi-Keyboard-PCB)

Schematic:<br>
<img width="412" height="347" alt="Schematic" src="https://github.com/user-attachments/assets/f3ec321f-9f47-43b3-9be0-8522f3799a9e" />


PCB layout:<br>
<img width="458" height="325" alt="PCB layout" src="https://github.com/user-attachments/assets/ca70b413-17e8-40e0-a3a5-c9913e0d6aae" />


3D Preview:<br>
<img width="430" height="316" alt="3D Preview" src="https://github.com/user-attachments/assets/15c0095d-612d-4ed9-9511-3a7df8108b13" />
