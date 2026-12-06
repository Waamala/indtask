#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// Реализация ДКА M^D из пункта (v)
// ============================================================
// Язык L: слово w принадлежит L, если:
//   - при наличии подстроки "000" длина |w| чётна,
//   - при наличии подстроки "11" длина |w| нечётна.
// ============================================================

// Число состояний ДКА
const int NUM_STATES = 20;

// Таблица переходов ДКА: delta[state][symbol]
// symbol: 0 -> индекс 0, 1 -> индекс 1
int delta[NUM_STATES][2] = {
    { 1,  2 },   // q'0  (начальное, допускающее)
    { 3,  2 },   // q'1  (допускающее)
    { 4,  5 },   // q'2  (допускающее)
    { 6,  2 },   // q'3  (допускающее)
    { 7,  8 },   // q'4  (допускающее)
    { 9, 10 },   // q'5
    { 11, 12 },   // q'6
    { 11, 13 },   // q'7  (допускающее)
    { 14,  5 },   // q'8  (допускающее)
    { 18,  5 },   // q'9  (допускающее)
    { 19,  5 },   // q'10 (допускающее)
    { 6, 15 },   // q'11 (допускающее)
    { 11, 16 },   // q'12 (допускающее)
    { 4,  5 },   // q'13 (допускающее)
    { 17,  2 },   // q'14 (допускающее)
    { 6, 16 },   // q'15
    { 16, 16 },   // q'16 (тупик)
    { 6,  8 },   // q'17 (допускающее)
    { 16, 10 },   // q'18
    { 16, 10 }    // q'19
};

// Множество допускающих состояний F
bool isFinal[NUM_STATES] = {
    true,   // q'0
    true,   // q'1
    true,   // q'2
    true,   // q'3
    true,   // q'4
    false,  // q'5
    false,  // q'6
    true,   // q'7
    true,   // q'8
    true,   // q'9
    true,   // q'10
    true,   // q'11
    true,   // q'12
    true,   // q'13
    true,   // q'14
    false,  // q'15
    false,  // q'16
    true,   // q'17
    false,  // q'18
    false   // q'19
};

// Начальное состояние
const int START_STATE = 0;

// Функция проверки принадлежности слова языку L
bool recognize(const string& word) {
    int state = START_STATE;

    cout << "Трассировка ДКА:" << endl;
    cout << "  Начальное состояние: q'" << state << endl;

    for (size_t i = 0; i < word.size(); ++i) {
        int symbol = word[i] - '0';   // 0 или 1
        int nextState = delta[state][symbol];
        cout << "  Символ '" << word[i]
            << "' : q'" << state
            << " -> q'" << nextState << endl;
        state = nextState;
    }

    cout << "  Финальное состояние: q'" << state
        << (isFinal[state] ? " (допускающее)" : " (не допускающее)")
        << endl;

    return isFinal[state];
}

int main() {
    setlocale(LC_ALL, "RUSSIAN");
    
    string word;

    cout << "========================================" << endl;
    cout << "  Распознаватель языка L (Вариант 10)" << endl;
    cout << "========================================" << endl;
    cout << "Условия языка:" << endl;
    cout << "  - если есть \"000\", то |w| чётна;" << endl;
    cout << "  - если есть \"11\", то |w| нечётна." << endl;
    cout << "========================================" << endl;
    cout << endl;

    while (true) {
        cout << "Введите слово над алфавитом {0, 1} (или 'q' для выхода): ";
        cin >> word;

        if (word == "q" || word == "Q") {
            cout << "Выход из программы." << endl;
            break;
        }

        // Проверка корректности алфавита
        bool valid = true;
        for (char c : word) {
            if (c != '0' && c != '1') {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Ошибка: слово содержит символы вне алфавита {0, 1}." << endl;
            cout << endl;
            continue;
        }

        cout << endl;
        cout << "Слово: \"" << word << "\", длина = " << word.size() << endl;

        if (recognize(word)) {
            cout << "=> Слово ПРИНАДЛЕЖИТ языку L." << endl;
        }
        else {
            cout << "=> Слово НЕ принадлежит языку L." << endl;
        }

        cout << endl;
    }

    return 0;
}