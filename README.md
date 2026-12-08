[![CI](https://github.com/Crazys304/VIA_lekc_izstrade/actions/workflows/ci.yml/badge.svg)](https://github.com/Crazys304/VIA_lekc_izstrade/actions/workflows/ci.yml)

# VIA_lekc_izstrade

Repo priekš "Programmatūras izstrādes un uzturēšanas dzīves cikls" kursa

## Apraksts

Konsoles programma C++ valodā, kas ievada un salīdzina F1 braucēju rezultātus.
Lietotājs ievada braucēju vārdus un punktus, programma izvada:
- visu braucēju sarakstu ar punktiem
- braucēju ar visvairāk punktiem (līderis)
- braucēju ar vismazāk punktiem (pēdējais)
- vidējo punktu skaitu

## Funkcijas

- `printAll` — izvada visus braucējus ar punktiem
- `findMaxIndex` — atrod braucēju ar visvairāk punktiem
- `findMinIndex` — atrod braucēju ar vismazāk punktiem
- `average` — aprēķina vidējo punktu skaitu
- `isNameTaken` — pārbauda, vai vārds jau ir izmantots
- `isValidName` — pārbauda, vai vārdā ir tikai burti

## Datubāze un konfigurācija

- Iestatījumi tiek nolasīti no `config.txt` (pilotu skaits un DB faila nosaukums).
- Programma izmanto **SQLite** datubāzi un startā automātiski izpilda 2 shēmas migrācijas (`drivers` tabulas izveide un `team` kolonnas pievienošana).

## Kā palaist testus

1. CLion augšējā izvēlnē izvēlies mērķi `tests` un spied **Run** (vai komandrindā `ctest`).

## Kā palaist

1. Atver projektu ar CLion
2. Spied zaļo "Run" pogu main.cpp failā
3. Ievadi 4 braucēju vārdus un punktus, kad programma prasa

## Autors

Ričards Ā, VIA IT3