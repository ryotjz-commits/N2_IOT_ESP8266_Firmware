# Build fix — Arduino sketch path

GitHub Actions reached the compile step, but Arduino CLI looked for
`N2_IOT_ESP8266_Firmware.ino` at the repository root. The sketch in this source
package is `N2_IOT.ino` inside the `N2_IOT_ESP8266/` directory.

The workflow now detects either supported repository layout:
- repository root contains `N2_IOT_ESP8266/N2_IOT.ino`, or
- repository root itself contains `N2_IOT.ino`.

It then compiles the detected sketch directory. This fixes sketch discovery
only; a successful firmware build still depends on the next GitHub Actions run.
