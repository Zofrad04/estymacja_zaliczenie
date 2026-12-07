Komenda wstawiana do termianala, w katalogu w którym znaleźć się ma repozytorium:
git clone [link do repozytorium online]

Komendy konfiguracyjne, potrzebne do zbudowania projektu:
cmake -B estymacja_build -S estymacja -G "MinGW Makefile"
cmake --build estymacja_build 
.\estymacja_build\estymacja.exe
