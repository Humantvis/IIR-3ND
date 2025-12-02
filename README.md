# IIR-3ND

Šiame projekte naudojamas **Arduino** ir keletas elektroninių komponentų, sujungtų ant **breadboard** plokštės. Projektas skirtas testuoti jungimus, sensorius ir kitus modulio elementus.

## Naudojami komponentai
- Arduino
- Breadboard
- Relė
- Transistoris
- Diodas
- Potenciometras
- LM35 Temperatūros jutiklis
- Fotoresistoriuus
- 74HC59 Shiftreigstras
- laidai

## Kaip veikia
8-bit display nadojant swithch registrą yra užkoduota, kad skaiciuotu nuo 0 iki 16 hex kodu.
Prorama skaito reiksmes gautas is photoresistoriaus - pagal tai nustatomas ryskumas LEDų.
Kai temperatųros jutiklis pasiekia paagl potenciometra nustatyta reiksme - isijungia dar vienas LEDas.

## Kaip paleisti
1. Atidaryk `.ino` failą **Arduino IDE**
2. Pasirink Arduino plokštę (Tools → Board)
3. Pasirink tinkamą **COM portą**
4. Paspausk **Upload**
