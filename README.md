# Estymacja płaszczyzny i transformacji izometrycznej

Aplikacja konsolowa w języku C++ służąca do wyznaczania parametrów geometrycznych na podstawie chmur punktów 3D przy użyciu biblioteki Eigen. Program wczytuje dane z plików tekstowych, przeprowadza estymację metodą wybraną przez użytkownika, oblicza dokładności dopasowania oraz generuje plik wynikowy.

## Funkcjonalności

- **Estymacja płaszczyzny:** wyznaczanie 4 parametrów równania ogólnego płaszczyzny ($Ax + By + Cz + D = 0$) na podstawie pojedynczej chmury punktów 3D.
- **Estymacja transformacji izometrycznej:** wyznaczanie 6 parametrów przekształcenia sztywnego (3 składowe translacji oraz 3 kąty obrotu) pomiędzy dwoma równolicznymi zbiorami odpowiadających sobie punktów (`source` oraz `target`).

## Instalacja i budowanie

1. Sklonuj repozytorium w docelowym katalogu i przejdź do folderu projektu:
   ```bash
   git clone https://github.com/Zofrad04/estymacja_zaliczenie
   cd estymacja_zaliczenie
   ```

2. Skonfiguruj, zbuduj i uruchom program:
   ```bash
   cmake -B estymacja_build -S estymacja -G "MinGW Makefiles"
   cmake --build estymacja_build
   .\estymacja_build\estymacja.exe
   ```

## Autorki

- Zofia Radecka
- Weronika Orłowska
