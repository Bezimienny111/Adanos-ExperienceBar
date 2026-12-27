# Adanos ExperienceBar 0.1.3

[Polski](#polski) · [English](#english)

## Polski

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

[**🐞 Zgłoś błąd na Discordzie**](https://discord.gg/hP2g4MQS5T) · Podaj nazwę wtyczki i numery wersji gry, Core oraz wtyczki. Opisz, jak odtworzyć problem.

W **F6** kliknij **Auto**, **PL** lub **EN** w nagłówku dowolnej zakładki. Core 0.1.21 od razu zmieni język wtyczek i zapisze wybór w `AdanosCore.ini`. Tryb Auto korzysta z języka tekstów gry.

Fioletowy pasek nad szybkim dostępem pokazuje postęp w bieżącym poziomie. Nad nim widać poziom bohatera, dostępne punkty nauki i XP. W **F6 → XP → Tryb licznika XP** wybierz sposób wyświetlania liczb. Wypełnienie paska jest takie samo w obu trybach.

| Tryb | Po zdobyciu 500 XP | Po zdobyciu 750 XP | Wpis w sekcji `[Main]` |
|---|---|---|---|
| Łącznie (domyślnie) | 500 / 1 500 | 750 / 1 500 | `PerLevel=0` |
| Od awansu | 0 / 1 000 | 250 / 1 000 | `PerLevel=1` |

Tryb „Od awansu” odejmuje próg bieżącego poziomu od obu liczb. Nadwyżka po awansie przechodzi na nowy poziom. Ustawienie widoczności licznika działa niezależnie.

## Instalacja i ustawienia

1. Zamknij grę. Do wyboru trybu XP wymagany jest Adanos 1.3.1 (1e5bb572) x64, Adanos Core 0.1.6 ze zgodnym ReShade i Microsoft Visual C++ 2015–2022 x64. Jeśli masz już zgodny ReShade, wystarczy zwykły pakiet Core.
2. Rozpakuj paczkę do folderu z `adanos.exe`. Sprawdź obecność `AdanosPlugins/ExperienceBar.dll`. Indeks świata, VobLocator i pozostałe DLL są opcjonalne.
3. Po wczytaniu świata otwórz **F6 → XP**. Kliknij wybraną opcję albo użyj klawiszy [ i ] do wyboru oraz – i = do zmiany wartości. Tab zmienia zakładkę. Esc zamyka menu. Kółko myszy nad wierszem również zmienia wartość.
4. Możesz osobno ukryć pasek, poziom, PN i XP. Zmiana X lub Y włącza własną pozycję. Zakres 0–100% pozwala dosunąć cały zestaw do krawędzi. Wybierz **Przywróć pozycję**, żeby wrócić nad skróty. Automatyczne położenie opiera się na rozmiarze okna. Przy innej skali HUD może wymagać korekty.
5. Ustawienia zapisują się w `ExperienceBar.ini` przy EXE. Plik `.ini.example` jest tylko wzorem. Aby wyłączyć moduł poza grą, przy zamkniętym Adanosie dopisz `.off` do nazwy DLL.

W **F6 → XP → Długość paska** użyj kółka myszy albo przycisków − i +. Zakres wynosi 25–200% co 5 punktów procentowych. Domyślne 100% odpowiada szerokości z wersji 0.1.0. Zmiana dotyczy samego paska. Tekst zachowuje rozmiar, a szerokość ogranicza okno gry. Przywrócenie pozycji zachowuje długość. W INI odpowiada za nią `LengthPercent=100` w sekcji `[Main]`. Przy braku wpisu obowiązuje 100%.

Po wyłączeniu wszystkich pól Core pomija odczyt XP. Przy aktywnej wtyczce próbkuje stan co 125 ms podczas gry. F6, mapa, nieaktywny ekran gry, nieprawidłowe dane i wykryta pauza ukrywają pasek. Wyłączenie Locatora klawiszem Y nie wyłącza XP.

## Weryfikacja

W `AdanosPlugins.log` szukaj wpisu `ExperienceBar | OK API 1`. Informuje on o załadowaniu DLL. Porównaj stan z kartą postaci, zdobądź XP, sprawdź awans, wydanie PN i powrót do wcześniejszego zapisu. Dane sprawdzono statycznie i na sztucznym stanie gry. Odczyt w rozgrywce wymaga potwierdzenia.

## Budowanie

Wymagany MSVC 2022 x64, Windows SDK i SDK z Core 0.1.21. Uruchom `.\build.ps1` albo `.\release.ps1` w PowerShell. Domyślna ścieżka SDK to `..\Adanos-Core\sdk`. Można ją zmienić przez `-Sdk` ze ścieżką bezwzględną. Testy sprawdzają progi, ustawienia, rozdzielczości i kolory w buforze GDI+. Podgląd przykładowego stanu powstaje w `build/ExperienceBar.png`.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

## English

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

[**🐞 Report a bug on Discord**](https://discord.gg/hP2g4MQS5T) · Include your Adanos and Core versions, the plugin name and version, and steps to reproduce the issue.

Close the game. Install [Adanos Core 0.1.23](https://github.com/Bezimienny111/Adanos-Core) with compatible ReShade on Adanos 1.3.1 (1e5bb572), Windows x64. Keep any existing ReShade files. Place `AdanosPlugins/ExperienceBar.dll` in the folder containing `adanos.exe` and start the game normally. F6 saves changes to `ExperienceBar.ini` beside the executable.

In **F6**, click **Auto**, **PL** or **EN** at the top of any tab. Core switches the plugin language immediately and saves your choice in `AdanosCore.ini`. Auto follows the game text language.

Open **F6 → XP** to show or hide the experience bar, hero level, learning points (LP) and XP numbers independently. **This level** shows XP earned since the last level and the amount needed for this level. **Total** shows cumulative XP against the next threshold. Both use the same progress bar.

Adjust **Bar length** from 25% to 200% in steps of 5%. Changing X or Y enables custom positioning. **Reset position** puts the bar above the hotbar and keeps its length. The display hides while paused and in the map and settings panels.

To disable the plugin, close the game and append `.off` to the DLL name. For a source build, place the Adanos-Core repository beside this project and run `.\build.ps1` with Visual Studio 2022 x64 C++ tools and the Windows SDK installed.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

## Licencja / License

Własny kod projektu udostępniamy na [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-ExperienceBar/blob/main/LICENSE). [Kod źródłowy](https://github.com/Bezimienny111/Adanos-ExperienceBar) jest dostępny na GitHubie. Wybierz tag zgodny z numerem wydania.

Original project code is licensed under the [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-ExperienceBar/blob/main/LICENSE). Get the [source code](https://github.com/Bezimienny111/Adanos-ExperienceBar) from the tag matching your release.
