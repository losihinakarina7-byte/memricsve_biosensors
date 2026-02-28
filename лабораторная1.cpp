#include <iostream>
#include <clocale>
#include <limits>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <string>    // string
#include <cmath>
#include <algorithm>
#include <cctype>   
#include <climits>
#include <iomanip>


#ifdef _WIN32
#include <conio.h>  
#else
#endif


using namespace std;

void showMainMenu() {
    cout << "\n=== LABORATORY WORK 1 ===\n"; //=== ЛАБОРАТОРНАЯ РАБОТА 1 ===
    cout << "Task 1. Random Password Generator\n"; //Задача 1. Генератор случайных паролей
    cout << "Task 2. Number System Converter\n"; //Задача 2. Конвертер систем счисления
    cout << "Task 3. ATM Simulator\n"; //Задача 3. Симулятор банкомата
    cout << "Task 4. The game \"Rock, scissors, paper\"\n"; //Задача 4. Игра \"Камень, ножницы, бумага
    cout << "Task 5. Text analyzer\n"; //Задача 5. Анализатор текста
    cout << "Task 6: Countdown Timer with Notifications\n"; //Задача 6. Таймер обратного отсчета с уведомлениями
    cout << "0. Exit\n";
    cout << "------------------------------\n";
    cout << "Select a task: "; // Выберите задачу:
}

int getUserChoice() {
    int choice;
    cin >> choice;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка! Введите число: ";
        cin >> choice;
    }
    return choice;
}
void task1() { cout << "\nTask 1. Random Password Generator \n"; 
int length = 0; 
do {
    cout << "Dlina parolya (6-32): "; //Вводим желаемую длину пароля
    cin >> length;
    if (length < 6 || length > 32) 
        cout << "ERROR! Vvedite 6-32.\n";
} while (length < 6 || length > 32);

bool useDigits = false, useUpper = false, useLower = false, useSpec = false;
int choice; //Они нужны, чтобы хранить выбор пользователя: 
            //какие наборы символов использовать в пароле.

cout << "\nVyberite nabor simvolov:\n";
cout << "1. Cifry\n2. Propisnye bukvy\n3. Strochnye bukvy\n4. Specsimvoly\n";
cout << "Vvedite nomera cherez probel, zatem 0: ";

while (cin >> choice && choice != 0) { 
    switch (choice) {         //Обработка цифр, которые выбрал пользователь 
    case 1: useDigits = true; break;
    case 2: useUpper = true; break;
    case 3: useLower = true; break;
    case 4: useSpec = true; break;
    default: cout << "Nevernyy vybor, poprobuy snova.\n";
    }
}
cin.clear();
cin.ignore(1000, '\n');

if (!useDigits && !useUpper && !useLower && !useSpec) {
    cout << "Vy ne vybrali ni odin nabor. Ispolzuyu cifry + strochnye.\n";
    useDigits = true;
    useLower = true;
}

string chars = "";
if (useDigits) chars += "0123456789";
if (useUpper) chars += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
if (useLower) chars += "abcdefghijklmnopqrstuvwxyz";
if (useSpec) chars += "!@#$%^&*()_+-=[]{}|;:,.<>?";

srand(time(0));  // инициализация генератора случайных чисел
string password = "";
for (int i = 0; i < length; i++) {
    int index = rand() % chars.length();
    password += chars[index];
}

cout << "\nSgenerirovannyy parol: " << password << endl;
int strengthScore = 0;
if (length >= 12) strengthScore += 2;
else if (length >= 8) strengthScore += 1;

int typesCount = 0;
if (useDigits) typesCount++;
if (useUpper) typesCount++;
if (useLower) typesCount++;
if (useSpec) typesCount++;

if (typesCount >= 3) strengthScore += 2;
else if (typesCount >= 2) strengthScore += 1;

cout << "Nadezhnost: ";
if (strengthScore >= 4) cout << "SILNYY\n";
else if (strengthScore >= 2) cout << "SREDNIY\n";
else cout << "SLABYY\n";

cout << endl;

}


void task2() { cout << "\nTask 2. Number System Converter\n";

string numStr;
int sourceBase, targetBase;
bool valid;

do {
    valid = true;
    cout << "Vvedite chislo: ";
    cin >> numStr;
    cout << "Ishodnaya sistema (2-16): ";
    cin >> sourceBase;
    cout << "Tcelevaya sistema (2-16): ";
    cin >> targetBase;

    if (sourceBase < 2 || sourceBase > 16 || targetBase < 2 || targetBase > 16) {
        cout << "ERROR! Sistema dolzhna byt ot 2 do 16.\n";
        valid = false;
        continue;
    }
    for (char c : numStr) {
        int digitValue;
        if (c >= '0' && c <= '9')
            digitValue = c - '0';
        else if (c >= 'A' && c <= 'F')
            digitValue = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f')
            digitValue = 10 + (c - 'a');
        else {
            valid = false;
            break;
        }

        if (digitValue >= sourceBase) {
            valid = false;
            break;
        }
    }

    if (!valid)
        cout << "ERROR! Chislo ne sootvetstvuet sisteme " << sourceBase << ".\n";

} while (!valid);


unsigned long long decimalValue = 0;
int power = 0;
for (int i = numStr.length() - 1; i >= 0; i--) {
    char c = numStr[i];
    int digitValue;

    if (c >= '0' && c <= '9')
        digitValue = c - '0';
    else if (c >= 'A' && c <= 'F')
        digitValue = 10 + (c - 'A');
    else if (c >= 'a' && c <= 'f')
        digitValue = 10 + (c - 'a');

    decimalValue += digitValue * pow(sourceBase, power);
    power++;
}
if (targetBase == 10) {
    cout << "\nChislo " << numStr << " v sisteme " << sourceBase
        << " = " << decimalValue << " v sisteme 10\n";
    return;
}

string result = "";
unsigned long long temp = decimalValue;

if (temp == 0)
result = "0";
else {
    while (temp > 0) {
        int remainder = temp % targetBase;
        if (remainder < 10)
            result += char('0' + remainder);
        else
            result += char('A' + (remainder - 10));
        temp /= targetBase;
    }
    reverse(result.begin(), result.end());
}
cout << "\nChislo " << numStr << " v sisteme " << sourceBase
<< " = " << result << " v sisteme " << targetBase << endl;


}
void task3() {
    cout << "\nTask 3. ATM Simulator\n";

    double balance = 10000.0;        // дробный баланс
    int operations = 0;
    const int MAX_OPERATIONS = 20;    // увеличил лимит
    const double MAX_WITHDRAW = 100000.0; // можно снять до 100к за раз

    int choice;

    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Proverit balans\n";
        cout << "2. Snyat nalichnye\n";
        cout << "3. Popolnit schet\n";
        cout << "0. Vykhod\n";
        cout << "Vash vybor: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            // Проверка баланса
            cout << "\nBalans: " << balance << " rub.\n";
            operations++;
            break;
        }

        case 2: {
            // Снятие наличных
            if (operations >= MAX_OPERATIONS) {
                cout << "\nDostignut limit operatsiy! Rabota zavershena.\n";
                choice = 0;
                break;
            }

            double amount;
            cout << "Vvedite summu dlya snyatiya (max " << MAX_WITHDRAW << "): ";
            cin >> amount;

            if (amount <= 0) {
                cout << "ERROR! Summa dolzhna byt polozhitelnoy.\n";
            }
            else if (amount > MAX_WITHDRAW) {
                cout << "Oshibka! Nelzya snyat bolshe " << MAX_WITHDRAW << " rub. za raz.\n";
            }
            else if (amount > balance) {
                cout << "Oshibka! Nedostatochno sredstv. Balans: " << balance << " rub.\n";
            }
            else {
                balance -= amount;
                cout << "Operatsiya vypolnena. Snyato: " << amount << " rub.\n";
                cout << "Novyy balans: " << balance << " rub.\n";
                operations++;
            }
            break;
        }

        case 3: {
            // Пополнение счета
            if (operations >= MAX_OPERATIONS) {
                cout << "\nDostignut limit operatsiy! Rabota zavershena.\n";
                choice = 0;
                break;
            }

            double amount;
            cout << "Vvedite summu dlya popolneniya: ";
            cin >> amount;

            if (amount <= 0) {
                cout << "Oshibka! Summa dolzhna byt polozhitelnoy.\n";
            }
            else {
                balance += amount;
                cout << "Operatsiya vypolnena. Popolneno: " << amount << " rub.\n";
                cout << "Novyy balans: " << balance << " rub.\n";
                operations++;
            }
            break;
        }

        case 0:
            cout << "\nVykhod iz bankomata. Spasibo za ispolzovanie!\n";
            break;

        default:
            cout << "\nNevernyy vybor! Poprobuyte snova.\n";
        }

        // Проверка лимита операций после каждой операции (кроме выхода)
        if (choice != 0 && operations >= MAX_OPERATIONS) {
            cout << "\nDostignut maksimum operatsiy. Bankomat zavershaet rabotu.\n";
            choice = 0;
        }

    } while (choice != 0);
}

void task4() {
    cout << "\nTask 4. The game \"Rock, scissors, paper\" \n";

    srand(time(0));

    int player, computer;
    int wins = 0, losses = 0, draws = 0;
    int difficulty;
    bool play = true;

    // уровни сложности
    cout << "\nVyberite uroven slozhnosti:\n";
    cout << "1. Legkiy\n2. Sredniy\n3. Slozhnyy\nVash vybor: ";
    cin >> difficulty;

    // проверка, что сложность 1/2/3
    while (difficulty < 1 || difficulty > 3) {
        cout << "Oshibka! Vvedite 1, 2 ili 3: ";
        cin >> difficulty;
    }

    const int HISTORY_SIZE = 5;
    int lastMoves[HISTORY_SIZE] = { 0 };
    int moveIndex = 0;

    do {
        cout << "\n--- Vash hod ---\n";
        cout << "1. Kamen'\n2. Nozhnitsy\n3. Bumaga\nVash vybor: ";
        cin >> player;

        while (player < 1 || player > 3) {
            cout << "Oshibka! Vvedite 1, 2 ili 3: ";
            cin >> player;
        }

        switch (difficulty) {
        case 1:
            computer = rand() % 3 + 1;
            break;

        case 2: {
            int r = rand() % 10;
            if (r < 3)
                computer = (player % 3) + 1;
            else
                computer = rand() % 3 + 1;
            break;
        }

        case 3: {
            int count[4] = { 0 };
            for (int i = 0; i < HISTORY_SIZE; i++)
                count[lastMoves[i]]++;

            int mostFrequent = 1;
            for (int m = 2; m <= 3; m++)
                if (count[m] > count[mostFrequent])
                    mostFrequent = m;

            computer = (mostFrequent % 3) + 1;

            if (rand() % 5 == 0)
                computer = rand() % 3 + 1;
            break;
        }
        }

        lastMoves[moveIndex] = player;
        moveIndex = (moveIndex + 1) % HISTORY_SIZE;

        cout << "\nVy: ";
        switch (player) {
        case 1: cout << "Kamen'"; break;
        case 2: cout << "Nozhnitsy"; break;
        case 3: cout << "Bumaga"; break;
        }

        cout << "\nKompyuter: ";
        switch (computer) {
        case 1: cout << "Kamen'"; break;
        case 2: cout << "Nozhnitsy"; break;
        case 3: cout << "Bumaga"; break;
        }
        cout << endl;

        if (player == computer) {
            cout << "NICHYA!\n";
            draws++;
        }
        else if (
            (player == 1 && computer == 2) ||
            (player == 2 && computer == 3) ||
            (player == 3 && computer == 1)
            ) {
            cout << "VY VYIGRALI!\n";
            wins++;
        }
        else {
            cout << "KOMPYUTER VYIGRAL!\n";
            losses++;
        }

        cout << "\n--- SCHYOT ---\n";
        cout << "Pobed: " << wins << "  Porazheniy: " << losses << "  Nichih: " << draws << endl;

        char again;
        cout << "\nSygraty eshche? (y/n): ";
        cin >> again;
        play = (again == 'y' || again == 'Y');

    } while (play);

    cout << "\n=== ITOGOVAYa STATISTIKA ===\n";
    cout << "Pobed: " << wins << "\nPorazheniy: " << losses << "\nNichih: " << draws << endl;
    int total = wins + losses + draws;
    if (total > 0) {
        cout << "Protsent pobed: " << (wins * 100 / total) << "%\n";
    }
}
void task5() { 
    cout << "\nTask 5. Text analyzer \n";

    const int MAX_LENGTH = 1000;
    char text[MAX_LENGTH];
    int length = 0;

    // Очистка буфера перед вводом строки
    cin.clear();
    cin.ignore(1000, '\n');

    cout << "Vvedite tekst (do 1000 simvolov, Enter dlya zaversheniya):\n";
    cin.getline(text, MAX_LENGTH);

    // Считаем реальную длину
    while (text[length] != '\0') {
        length++;
    }

    if (length == 0) {
        cout << "Tekst pustoy. Vozvrat v menu.\n";
        return;
    }

    // 1. Подсчёт символов
    int charsWithSpaces = length;
    int charsWithoutSpaces = 0;
    int words = 0;
    int sentences = 0;
    bool inWord = false;

    // Для самого длинного/короткого слова
    int minWordLen = INT_MAX;
    int maxWordLen = 0;
    int currentWordLen = 0;

    // Частота букв (26 букв a-z)
    int letterCount[26] = { 0 };

    // Проходим по всем символам
    for (int i = 0; i < length; i++) {
        char c = text[i];

        // Символы без пробелов
        if (c != ' ') {
            charsWithoutSpaces++;
        }

        // Подсчёт букв (регистр не важен)
        if (isalpha(c)) {
            char lower = tolower(c);
            letterCount[lower - 'a']++;
        }

        // Подсчёт предложений (., !, ?)
        if (c == '.' || c == '!' || c == '?') {
            sentences++;
        }

        // Подсчёт слов и поиск длин
        if (isalpha(c)) {
            if (!inWord) {
                inWord = true;
                words++;
                currentWordLen = 1;
            }
            else {
                currentWordLen++;
            }


        }
        else {
            if (inWord) {
                inWord = false;
                // Обновляем минимум и максимум
                if (currentWordLen < minWordLen) {
                    minWordLen = currentWordLen;
                }
                if (currentWordLen > maxWordLen) {
                    maxWordLen = currentWordLen;
                }
            }
        }
    }

    // Проверяем, не закончился ли текст словом
    if (inWord) {
        if (currentWordLen < minWordLen) {
            minWordLen = currentWordLen;
        }
        if (currentWordLen > maxWordLen) {
            maxWordLen = currentWordLen;
        }
    }

    // Если слов нет — корректируем
    if (words == 0) {
        minWordLen = 0;
        maxWordLen = 0;
    }

    // 5. Проверка на палиндром
    bool isPalindrome = true;
    int left = 0;
    int right = length - 1;

    while (left < right) {
        // Пропускаем не-буквы слева
        while (left < right && !isalpha(text[left])) {
            left++;
        }
        // Пропускаем не-буквы справа
        while (left < right && !isalpha(text[right])) {
            right--;
        }

        if (left < right) {
            if (tolower(text[left]) != tolower(text[right])) {
                isPalindrome = false;
                break;
            }
            left++;
            right--;
        }
    }

    // ВЫВОД СТАТИСТИКИ
    cout << "\n========== STATISTIKA ==========\n";
    cout << "Simvolov (s probelami): " << charsWithSpaces << endl;
    cout << "Simvolov (bez probelov): " << charsWithoutSpaces << endl;
    cout << "Slov: " << words << endl;
    cout << "Predlozheniy: " << sentences << endl;

    if (words > 0) {
        cout << "Samoe dlinnoe slovo: " << maxWordLen << " simvolov\n";
        cout << "Samoe korotkoe slovo: " << minWordLen << " simvolov\n";
    }
    else {
        cout << "Net slov dlya analiza.\n";
    }

    cout << "\n--- Chastota bukv (A-Z) ---\n";
    for (int i = 0; i < 26; i++) {
        if (letterCount[i] > 0) {
            cout << char('A' + i) << ": " << letterCount[i] << " ";
            // Для красоты — 5 букв в строке
            if ((i + 1) % 5 == 0) cout << endl;
        }
    }
    cout << endl;

    cout << "\nPalindrom: ";
    if (isPalindrome && charsWithoutSpaces > 0) {
        cout << "DA (ignoriruya probely i registr)\n";
    }
    else {
        cout << "NET\n";
    }

    cout << "\nAnaliz zavershen. Vozvrat v menu.(enter)\n";

    // Очистка буфера после завершения
    cin.clear();
    cin.ignore(1000, '\n');


}
    

void task6() {
    cout << "\nTask 6: Countdown Timer with Notifications \n";

    double totalSeconds;
    int intervals;

    // Ввод времени с проверкой
    do {
        cout << "Vvedite vremya v sekundakh (10-3600): ";
        cin >> totalSeconds;
        if (totalSeconds < 10 || totalSeconds > 3600) {
            cout << "Oshibka! Vremya dolzhno byt ot 10 do 3600.\n";
        }
    } while (totalSeconds < 10 || totalSeconds > 3600);

    // Интервальный режим
    cout << "\nSkolko intervalov vypolnit? (1 - odin interval): ";
    cin >> intervals;
    if (intervals < 1) intervals = 1;

    cout << "\nNazhmite lyubuyu klavishu dlya pauzy. Dlya prodolzheniya nazhmite P.\n";
    cout << "Nazhmite Enter dlya starta...";
    cin.get();
    cin.get();

    for (int interval = 1; interval <= intervals; interval++) {
        cout << "\n=== INTERVAL " << interval << " ===\n";

        double remaining = totalSeconds;
        clock_t startTime = clock();
        int lastPercent = 100;
        bool paused = false;

        while (remaining > 0.05) {  
            
            if (_kbhit()) {
                char key = _getch();
                if (key == 'p' || key == 'P' || key == ' ') {
                    paused = !paused;
                    if (paused) {
                        cout << "\n*** PAUZA *** Nazhmite P dlya prodolzheniya...\n";
                        clock_t pauseStart = clock();
                        while (paused) {
                            if (_kbhit()) {
                                key = _getch();
                                if (key == 'p' || key == 'P' || key == ' ') {
                                    paused = false;
                                    cout << "*** PRODOLZHAEM ***\n";
                                    clock_t pauseEnd = clock();
                                    startTime += (pauseEnd - pauseStart);
                                }
                            }
                        }
                    }
                }
            }

            if (!paused) {
                clock_t now = clock();
                double elapsed = double(now - startTime) / CLOCKS_PER_SEC;
                remaining = totalSeconds - elapsed;
                if (remaining < 0) remaining = 0;

                // Вывод (один знак после запятой)
                cout << fixed << setprecision(1);
                cout << "\rOstalos: " << remaining << " s  ";
                cout.flush();

                // Проценты
                int percent = int((remaining / totalSeconds) * 100);
                if (percent <= 50 && lastPercent > 50) {
                    cout << "\n*** 50% vremeni proshlo! ***\n";
                }
                if (percent <= 25 && lastPercent > 25) {
                    cout << "\n*** 25% vremeni proshlo! ***\n";
                }
                if (percent <= 10 && lastPercent > 10) {
                    cout << "\n*** 10% vremeni ostalos! ***\n";
                }
                lastPercent = percent;
            }
        }

        
        cout << "\n\n*** VREMYA VYSHLO! ***\n";
        for (int i = 0; i < 5; i++) {
            cout << '\a';
            for (int j = 0; j < 30000000; j++);
        }
    }

    cout << "\nVse intervaly zaversheny. Vozvrat v menu.\n";
    cin.clear();
    cin.ignore(1000, '\n');
}


void handleTask(void (*task)()) {
    int subChoice;
    do {
        task();

        cout << "\nThe task is completed.\n"; //Задача завершена.
        cout << "1. Complete the task again\n"; //1. Выполнить задачу еще раз
        cout << "2. Go back to the main menu\n"; //2. Вернуться в главное меню
        cout << "Select an action: "; //Выберите действие:

        subChoice = getUserChoice();

        if (subChoice == 1) {
            cout << "\n--- Repeated execution ---\n"; //Повторное выполнение
        }
        else if (subChoice == 2) {
            cout << "\nReturn to the main menu\n"; //Возврат в главное меню
            return;
        }
        else {
            cout << "Wrong choice! Try again\n"; //Неверный выбор! Попробуйте снова
        }
    } while (subChoice != 2);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        showMainMenu();
        choice = getUserChoice();
        switch (choice) {
        case 1: handleTask(task1); break;
        case 2: handleTask(task2); break;
        case 3: handleTask(task3); break;
        case 4: handleTask(task4); break;
        case 5: handleTask(task5); break;
        case 6: handleTask(task6); break;
        case 0: cout << "Выход из программы. \n"; break;
        default: cout << "Неверный выбор.Пожалуйста, введите число от 0 до 6.\n";
        }
    } while (choice != 0);

    return 0;
}