# Midi-Keyboard-PCB
A simple small MIDI Keyboard PCB designed for Half Life Hack Club with buttons, sliders, potentiometer and mcu.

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


