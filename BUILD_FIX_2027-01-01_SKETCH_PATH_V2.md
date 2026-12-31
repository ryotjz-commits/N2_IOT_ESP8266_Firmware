# Build fix V2 — Arduino sketch folder name

The previous workflow selected the repository root when `N2_IOT.ino` was at the root. Arduino CLI requires the primary `.ino` filename to match the sketch directory name, so a repository root named `N2_IOT_ESP8266_Firmware` with `N2_IOT.ino` still fails.

The workflow now stages `N2_IOT.ino` and `src/` into `.arduino-build/N2_IOT/`, then compiles that directory. This fixes sketch discovery for either supported source layout. It does not prove that firmware source compilation or hardware operation succeeds; those require the next Actions run and device testing.
