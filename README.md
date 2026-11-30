# Gra Państwa-Miasta (Wersja sieciowa)

Wieloosobowa gra słowna oparta na architekturze klient-serwer, inspirowana klasyczną grą „Państwa-Miasta”. Gracze rywalizują ze sobą w czasie rzeczywistym, uzupełniając słowa z zdefiniowanych kategorii na wylosowaną przez serwer literę.

---

## 📋 Spis treści
1. [Opis ogólny i mechanika gry](#-opis-ogólny-i-mechanika-gry)
2. [Przebieg rundy](#-przebieg-rundy)
3. [System punktacji](#-system-punktacji)
4. [Zarządzanie graczami i pokojami](#-zarządzanie-graczami-i-pokojami)
5. [Zespół projektowy](#-zespół-projektowy)

---

## 🎮 Opis ogólny i mechanika gry

* **Rejestracja w systemie:** Po nawiązaniu połączenia z serwerem gracz wybiera swój unikalny pseudonim (nick). W przypadku, gdy nazwa jest już zajęta, serwer odrzuca ją i prosi o podanie innej.
* **Lobby:** Po pomyślnej autoryzacji użytkownik trafia do głównego lobby, w którym wyświetlana jest lista aktywnych pokoi wraz z informacją o liczbie obecnych graczy oraz zaplanowanej liczbie rund.
* **Zarządzanie pokojami:** Z poziomu lobby gracz może dołączyć do dowolnego istniejącego pokoju lub utworzyć własny, definiując przy tym limit rund. W dowolnym momencie rozgrywki możliwy jest powrót do lobby.
* **Dołączanie do rozgrywki:**
  * *Przed startem:* Gracz widzi listę uczestników w pokoju i oczekuje na rozpoczęcie. Grę może zainicjować dowolny uczestnik, pod warunkiem że w pokoju znajdują się minimum 2 osoby.
  * *W trakcie gry:* Nowy gracz może dołączyć do trwającej rozgrywki, jednak do rozpoczęcia kolejnej rundy pozostaje w trybie obserwatora (widzi aktualny stan pokoju i ranking, ale nie udziela odpowiedzi).

---

## ⏱️ Przebieg rundy

1. **Losowanie litery:** Na początku każdej rundy serwer losuje literę (z puli liter, dla których istnieją poprawne polskie słowa we wszystkich kategoriach) i rozsyła ją do graczy w pokoju. Kategorie są narzucone z góry przez serwer i nie podlegają modyfikacji.
2. **Czas na odpowiedzi:** Standardowy czas trwania rundy wynosi **2 minuty**.
3. **Wysyłanie formularza:** Gracz może przesłać swoje odpowiedzi tylko raz w danej rundzie (kolejne próby wysłania są odrzucane przez serwer jako konflikt).
4. **Skracanie czasu (reguła „Stop”):** Gdy pierwszy gracz prześle swoje odpowiedzi, a do końca rundy pozostało więcej niż 20 sekund, zegar zostaje jednorazowo skrócony do **20 sekund**, o czym informowani są pozostali uczestnicy.
5. **Zakończenie rundy:** Runda dobiega końca wraz z upływem czasu lub natychmiast po przesłaniu formularzy przez wszystkich aktywnych graczy w pokoju.
6. **Podsumowanie:** Serwer weryfikuje odpowiedzi (m.in. w oparciu o wbudowany słownik), oblicza punkty i rozsyła zestawienie wyników wraz ze zaktualizowanym rankingiem. Po krótkiej przerwie automatycznie startuje kolejna runda (do której dołączają również gracze oczekujący).

---

## 🏆 System punktacji

Po zakończeniu każdej rundy serwer sprawdza poprawność oraz unikalność zgłoszonych słów wśród wszystkich graczy w pokoju, przyznając punkty według następujących zasad:

| Liczba punktów | Warunek przyznania punktów |
| :---: | :--- |
| **15 pkt** | Odpowiedź poprawna i unikalna (żaden inny gracz nie wpisał poprawnego słowa w tej kategorii). |
| **10 pkt** | Odpowiedź poprawna i unikalna, ale co najmniej jeden inny gracz również podał poprawne (inne) słowo. |
| **5 pkt** | Odpowiedź poprawna, ale powtarzająca się (identyczne słowo podał inny gracz). |
| **0 pkt** | Brak odpowiedzi, słowo nieistniejące w słowniku serwera lub błędne (np. na złą literę). |

---

## ⚙️ Zarządzanie graczami i pokojami

* **Wykrywanie bezczynności (AFK):** Jeśli gracz nie prześle żadnych odpowiedzi przez **2 kolejne rundy** (wysłanie samych błędnych odpowiedzi traktowane jest na równi z brakiem aktywności), zostaje automatycznie usunięty z pokoju i przeniesiony do lobby.
* **Rozłączenia w trakcie gry:** W przypadku utraty połączenia lub wyrzucenia gracza za bezczynność, serwer natychmiast usuwa go z puli aktywnych uczestników danej rundy, aby nie blokować jej zakończenia.
* **Zakończenie rozgrywki:** Gra kończy się po rozegraniu wszystkich zaplanowanych rund – prezentowany jest wówczas ostateczny ranking i ogłaszany zwycięzca.
* **Przedwczesne zamknięcie pokoju:** 
  * Jeśli w trakcie trwania gry liczba aktywnych graczy spadnie poniżej 2, serwer ogłasza aktualny ranking, przerywa rozgrywkę i zamyka pokój.
  * Pusty pokój (0 graczy) jest automatycznie usuwany przez serwer bez możliwości ponownego dołączenia.

---

## 👥 Zespół projektowy

* **Jacek Szambelańczyk** (nr albumu: `164 124`)
* **Karol Napierała** (nr albumu: `164 163`)
