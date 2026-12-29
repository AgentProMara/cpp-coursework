#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <limits>
#include <sstream>
#include <numeric>
#include <chrono>
#include <unordered_map>
#include <codecvt>

using namespace std;

// Вспомогательная функция для разделения строки
vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Функция для разбиения текста на несколько строк
vector<string> wrapText(const string& text, int width) {
    vector<string> lines;
    istringstream words(text);
    string word, currentLine;

    while (words >> word) {
        if (currentLine.length() + word.length() + 1 <= width) {
            if (!currentLine.empty()) currentLine += " ";
            currentLine += word;
        }
        else {
            lines.push_back(currentLine);
            currentLine = word;
        }
    }

    if (!currentLine.empty()) {
        lines.push_back(currentLine);
    }

    return lines;
}

vector<string> readFileLines(const string& filename) {
    vector<string> lines;
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            // Удаляем символы возврата каретки (для Windows)
            line.erase(remove(line.begin(), line.end(), '\r'), line.end());
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
        file.close();
    }
    return lines;
}

// Константы для цветов консоли
const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int PURPLE = 5;
const int YELLOW = 6;
const int WHITE = 7;
const int GRAY = 8;
const int LIGHT_BLUE = 9;
const int LIGHT_GREEN = 10;
const int LIGHT_CYAN = 11;
const int LIGHT_RED = 12;
const int LIGHT_PURPLE = 13;
const int LIGHT_YELLOW = 14;
const int BRIGHT_WHITE = 15;
const int HIGHLIGHT = BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

// Структура для пользователя
struct User {
    string login;
    string password;
    string role; // "admin", "doctor", "client"
    string name;
    string phone;
    string specialty;
};

// Структура для питомца
struct Pet {
    string name;
    string type;
    int age = 0;
    string ownerLogin;
};

struct Appointment {
    int id = 0;
    string doctorLogin;
    string clientLogin;
    string petName;
    string date;
    string time;
    string procedure;
    int price = 0;
    string diagnosis;
    string treatment;
    bool completed = false;
    bool isAvailableSlot = false;
};

// Глобальные переменные
vector<User> users;
vector<Pet> pets;
vector<Appointment> appointments;
User currentUser;
int nextAppointmentId = 1;
int consoleWidth = 120;

// Основные функции
void mainMenu();
void login();
void registerUser();
void adminPanel();
void doctorPanel();
void clientPanel();

// Функции работы с данными
void loadData();
void saveData();

// Вспомогательные функции
void setConsoleSize();
void setColor(int color);
void clearScreen();
void waitForEnter();
string getPassword();
void printHeader();
void printEnhancedHeader();
void printCentered(const string& text);
void printMenu(const vector<string>& options, int selected);
void printEnhancedMenu(const vector<string>& options, int selected);
void printTableHeader(const vector<string>& columns, const vector<int>& widths);
void printEnhancedTableHeader(const vector<string>& columns, const vector<int>& widths);
void printTableRow(const vector<string>& values, const vector<int>& widths);
void printTableFooter(const vector<int>& widths);
void showLoadingAnimation(const string& message);
int getValidNumberInput(const string& prompt, int minVal, int maxVal);

// Функции работы с пользователями
void addDoctor();
void deleteUser();
void viewUsers();
void viewUserDetails();

// Функции работы с питомцами
void addPet();
void viewPets();
void editPet();
void deletePet();

// Функции работы с записями
void addAppointment();
void viewAppointments();
void viewAllAppointments();
void completeAppointment();
void editAppointment();
void deleteAppointment();
void addDoctorSchedule();
void viewDoctorAppointments();

// Валидация и утилиты
string getCurrentDate();
bool validateDate(const string& date);
bool validateTime(const string& time);
bool isDateInPast(const string& date);
bool isTimeSlotAvailable(const string& doctorLogin, const string& date, const string& time);
string getDoctorName(const string& login);
string getClientName(const string& login);

// Новые функции
void manageUsers();
void viewAllAppointmentsWithFilter();
void viewUserDetailsAdmin();
void viewPatientHistory();
void viewUserDetailsAdmin();
void viewPrescribedTreatment();

int getValidNumberInput(const string& prompt, int minVal, int maxVal) {
    int input;
    while (true) {
        setColor(LIGHT_CYAN);
        printCentered(prompt);
        setColor(WHITE);

        string inputStr;
        cin >> inputStr;

        // Проверка на отмену (0)
        if (inputStr == "0") {
            cin.ignore();
            return 0; // Код отмены
        }

        try {
            input = stoi(inputStr);
            if (input >= minVal && input <= maxVal) {
                cin.ignore();
                return input;
            }
            throw out_of_range("Invalid range");
        }
        catch (...) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Введите число от " + to_string(minVal) +
                " до " + to_string(maxVal) + " (0 - отмена)");
            setColor(WHITE);
            cin.clear();
#undef max
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Установка размера консоли
void setConsoleSize() {
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 18;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void clearScreen() {
    system("cls");
}

void showLoadingAnimation(const string& message) {
    clearScreen();
    printEnhancedHeader();

    // Выводим сообщение один раз
    cout << string((consoleWidth - message.length()) / 2, ' ') << message;

    // Анимация точек с затиранием
    for (int i = 0; i < 3; ++i) {
        cout << ".";
        cout.flush();
        Sleep(300);
    }
    for (int i = 0; i < 3; ++i) {
        cout << "\b \b"; // Стираем точку
        cout.flush();
        Sleep(100);
    }
    for (int i = 0; i < 3; ++i) {
        cout << ".";
        cout.flush();
        Sleep(300);
    }

    cout << endl << endl;
}

void waitForEnter() {
    cout << endl;
    setColor(LIGHT_PURPLE);
    printCentered("Нажмите Enter для продолжения...");
    setColor(WHITE);
    cin.ignore();
    cin.get();
}

string getPassword() {
    string password;
    char ch;
    while ((ch = _getch()) != 13) {
        if (ch == 8) {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            cout << '*';
            password += ch;
        }
    }
    return password;
}

void printCentered(const string& text) {
    int padding = (consoleWidth - text.length()) / 2;
    if (padding < 0) padding = 0;
    cout << string(padding, ' ') << text << endl;
}

void printHeader() {
    setColor(WHITE);
    cout << string(consoleWidth, '=') << endl;

    printCentered(R"(   ________  _______  __ ___    ______________)");
    printCentered(R"(  / ____/  |/  / __ \/ //_/ |  / / ____/_  __/)");
    printCentered(R"( / /   / /|_/ / / / / ,<  | | / / __/   / /   )");
    printCentered(R"(/ /___/ /  / / /_/ / /| | | |/ / /___  / /    )");
    printCentered(R"(\____/_/  /_/\____/_/ |_| |___/_____/ /_/     )");
    printCentered(R"(                                              )");

    cout << string(consoleWidth, '=') << endl << endl;
}

void printEnhancedHeader() {
    setColor(LIGHT_BLUE);
    cout << string(consoleWidth, '=') << endl;

    setColor(LIGHT_CYAN);
    printCentered(R"(   ________  _______  __ ___    ______________)");
    printCentered(R"(  / ____/  |/  / __ \/ //_/ |  / / ____/_  __/)");
    printCentered(R"( / /   / /|_/ / / / / ,<  | | / / __/   / /   )");
    printCentered(R"(/ /___/ /  / / /_/ / /| | | |/ / /___  / /    )");
    printCentered(R"(\____/_/  /_/\____/_/ |_| |___/_____/ /_/     )");
    printCentered(R"(                                              )");

    setColor(LIGHT_BLUE);
    cout << string(consoleWidth, '=') << endl << endl;
    setColor(WHITE);
}

void printMenu(const vector<string>& options, int selected) {
    clearScreen();
    printHeader();

    for (int i = 0; i < options.size(); ++i) {
        string paddedOption = " " + options[i] + string(consoleWidth - options[i].length() - 2, ' ');
        if (i == selected) {
            setColor(HIGHLIGHT);
            printCentered(paddedOption);
            setColor(WHITE);
        }
        else {
            printCentered(options[i]);
        }
    }
}

void printEnhancedMenu(const vector<string>& options, int selected) {
    clearScreen();
    printEnhancedHeader();

    // Рассчитываем максимальную ширину меню
    int maxWidth = consoleWidth - 6; // 6 символов для отступов и декораторов

    for (int i = 0; i < options.size(); ++i) {
        // Создаем строку с выравниванием по центру
        string menuItem = "  " + options[i] + "  ";
        int padding = (maxWidth - menuItem.length()) / 2;
        if (padding < 0) padding = 0;

        if (i == selected) {
            // Подсветка всей строки для выбранного пункта
            setColor(HIGHLIGHT);
            cout << string(padding, ' ') << "> " << menuItem << " <" << string(padding, ' ') << endl;
            setColor(WHITE);
        }
        else {
            // Обычное отображение для остальных пунктов
            cout << string(padding, ' ') << "  " << menuItem << "  " << string(padding, ' ') << endl;
        }
    }

    // Подсказка с цветами
    cout << endl;
    setColor(LIGHT_PURPLE);
    printCentered("Используйте стрелки для выбора");
    setColor(LIGHT_GREEN);
    printCentered("Enter - подтверждение");
    setColor(WHITE);
}

void printTableHeader(const vector<string>& columns, const vector<int>& widths) {
    setColor(WHITE);

    // Вычисляем общую ширину таблицы
    int totalWidth = accumulate(widths.begin(), widths.end(), 0) + 3 * widths.size() + 1;

    // Верхняя граница таблицы
    string topLine = "+";
    for (size_t i = 0; i < widths.size(); ++i) {
        topLine += string(widths[i] + 2, '-') + "+";
    }
    cout << string((consoleWidth - totalWidth) / 2, ' ') << topLine << endl;

    // Заголовки столбцов
    ostringstream columnsLine;
    columnsLine << "|";
    for (size_t i = 0; i < columns.size(); ++i) {
        int realLength = 0;
        for (char c : columns[i]) {
            realLength += ((c & 0xC0) == 0x80) ? 1 : 1;
        }
        int padding = widths[i] - realLength;
        columnsLine << " " << columns[i] << string(padding, ' ') << " |";
    }
    cout << string((consoleWidth - totalWidth) / 2, ' ') << columnsLine.str() << endl;
    cout << string((consoleWidth - totalWidth) / 2, ' ') << topLine << endl;
}

void printTableRow(const vector<string>& values, const vector<int>& widths) {
    // Сначала подготовим все строки для каждой ячейки
    vector<vector<string>> cellLines;
    size_t maxLines = 1;

    for (size_t i = 0; i < values.size(); ++i) {
        vector<string> lines = wrapText(values[i], widths[i]);
        cellLines.push_back(lines);
        if (lines.size() > maxLines) maxLines = lines.size();
    }

    // Печатаем строки построчно
    for (size_t line = 0; line < maxLines; ++line) {
        ostringstream rowLine;
        rowLine << "|";

        for (size_t col = 0; col < values.size(); ++col) {
            string text = (line < cellLines[col].size()) ? cellLines[col][line] : "";
            rowLine << " " << setw(widths[col]) << left << text << " |";
        }

        printCentered(rowLine.str());
    }
}

void printTableFooter(const vector<int>& widths) {
    string bottomLine = "+";
    for (size_t i = 0; i < widths.size(); ++i) {
        bottomLine += string(widths[i] + 2, '-') + "+";
    }
    printCentered(bottomLine);
}

void printEnhancedTableHeader(const vector<string>& columns, const vector<int>& widths) {
    setColor(LIGHT_GREEN);

    // Верхняя граница таблицы
    string topLine = "+";
    for (size_t i = 0; i < widths.size(); ++i) {
        topLine += string(widths[i] + 2, '-') + "+";
    }
    printCentered(topLine);

    // Заголовки столбцов (с переносом)
    vector<vector<string>> headerLines;
    size_t maxHeaderLines = 1;

    for (size_t i = 0; i < columns.size(); ++i) {
        vector<string> lines = wrapText(columns[i], widths[i]);
        headerLines.push_back(lines);
        if (lines.size() > maxHeaderLines) maxHeaderLines = lines.size();
    }

    for (size_t line = 0; line < maxHeaderLines; ++line) {
        ostringstream headerStream;
        headerStream << "|";

        for (size_t col = 0; col < columns.size(); ++col) {
            string text = (line < headerLines[col].size()) ? headerLines[col][line] : "";
            headerStream << " " << setw(widths[col]) << left << text << " |";
        }

        printCentered(headerStream.str());
    }

    // Нижняя граница заголовка
    printCentered(topLine);
    setColor(WHITE);
}

string getCurrentDate() {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm ltm;
    localtime_s(&ltm, &now_time);

    stringstream ss;
    ss << setw(2) << setfill('0') << ltm.tm_mday << "."
        << setw(2) << setfill('0') << (1 + ltm.tm_mon) << "."
        << (1900 + ltm.tm_year);

    return ss.str();
}

bool validateDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;
    if (year < 2020 || year > 2100) return false;

    return true;
}

bool isTimeSlotAvailable(const string& doctorLogin, const string& date, const string& time) {
    for (const auto& app : appointments) {
        if (app.doctorLogin == doctorLogin &&
            app.date == date &&
            app.time == time &&
            !app.completed) {
            return false;
        }
    }
    return true;
}

bool isDateInPast(const string& date) {
    string currentDate = getCurrentDate();

    int currentDay = stoi(currentDate.substr(0, 2));
    int currentMonth = stoi(currentDate.substr(3, 2));
    int currentYear = stoi(currentDate.substr(6, 4));

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (year < currentYear) return true;
    if (year == currentYear && month < currentMonth) return true;
    if (year == currentYear && month == currentMonth && day < currentDay) return true;

    return false;
}

bool validateTime(const string& time) {
    if (time.length() != 5 || time[2] != ':') return false;

    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));

    return (hour >= 0 && hour < 24) &&
        (minute >= 0 && minute < 60);
}

string getDoctorName(const string& login) {
    for (const auto& user : users) {
        if (user.login == login && user.role == "doctor") {
            return user.name.empty() ? "Без имени" : user.name;
        }
    }
    return "Неизвестный врач";
}

string getClientName(const string& login) {
    for (const auto& user : users) {
        if (user.login == login && user.role == "client") {
            return user.name.empty() ? "Без имени" : user.name;
        }
    }
    return "Неизвестный клиент";
}

void saveData() {
    // Сохранение пользователей
    ofstream usersFile("users.dat", ios::out | ios::trunc);
    if (usersFile.is_open()) {
        for (const auto& user : users) {
            usersFile << user.login << "\t"
                << user.password << "\t"
                << user.role << "\t"
                << user.name << "\t"
                << user.phone << "\t"
                << user.specialty << "\n";
        }
        usersFile.close();
    }

    // Сохранение питомцев
    ofstream petsFile("pets.dat", ios::out | ios::trunc);
    if (petsFile.is_open()) {
        for (const auto& pet : pets) {
            petsFile << pet.name << "|"
                << pet.type << "|"
                << pet.age << "|"
                << pet.ownerLogin << "\n";
        }
        petsFile.close();
    }

    // Сохранение записей
    ofstream appsFile("appointments.dat");
    if (appsFile.is_open()) {
        for (const auto& app : appointments) {
            appsFile << app.id << "|"
                << app.doctorLogin << "|"
                << app.clientLogin << "|"
                << app.petName << "|"
                << app.date << "|"
                << app.time << "|"
                << app.procedure << "|"
                << app.price << "|"
                << app.diagnosis << "|"
                << app.treatment << "|"
                << (app.completed ? "1" : "0") << "|"
                << (app.isAvailableSlot ? "1" : "0") << "\n";
        }
        appsFile.close();
    }
}

void loadData() {
    users.clear();
    pets.clear();
    appointments.clear();
    nextAppointmentId = 1;

    // Загрузка пользователей
    ifstream usersFile("users.dat");
    if (usersFile.is_open()) {
        string line;
        while (getline(usersFile, line)) {
            try {
                line.erase(remove(line.begin(), line.end(), '\r'), line.end());
                vector<string> parts = split(line, '\t');
                if (parts.size() >= 6) {
                    User user;
                    user.login = parts[0];
                    user.password = parts[1];
                    user.role = parts[2];
                    user.name = parts[3];
                    user.phone = parts[4];
                    user.specialty = parts[5];

                    // Проверка обязательных полей
                    if (!user.login.empty() && !user.password.empty() && !user.role.empty()) {
                        users.push_back(user);
                    }
                }
            }
            catch (const exception& e) {
                cerr << "Ошибка загрузки пользователя: " << e.what() << endl;
                cerr << "Строка с ошибкой: " << line << endl;
                continue;
            }
        }
        usersFile.close();
    }
    else {
        // Если файл не открылся, попробуем создать его
        ofstream createFile("users.dat");
        createFile.close();
    }

    // Проверяем, есть ли хотя бы один пользователь (не создаем администратора по умолчанию автоматически)
    if (users.empty() && ifstream("users.dat").good()) {
        // Файл существует, но пустой - это нормальная ситуация
        cout << "База пользователей пуста." << endl;
    }

    // Загрузка питомцев
    ifstream petsFile("pets.dat");
    if (petsFile.is_open()) {
        string line;
        while (getline(petsFile, line)) {
            try {
                line.erase(remove(line.begin(), line.end(), '\r'), line.end());
                vector<string> parts = split(line, '|');
                if (parts.size() >= 4) {
                    Pet pet;
                    pet.name = parts[0];
                    pet.type = parts[1];
                    pet.age = stoi(parts[2]);
                    pet.ownerLogin = parts[3];
                    pets.push_back(pet);
                }
            }
            catch (const exception& e) {
                cerr << "Ошибка загрузки питомца: " << e.what() << endl;
                continue;
            }
        }
        petsFile.close();
    }

    // Загрузка записей
    ifstream appsFile("appointments.dat");
    if (appsFile.is_open()) {
        string line;
        while (getline(appsFile, line)) {
            try {
                line.erase(remove(line.begin(), line.end(), '\r'), line.end());
                vector<string> parts = split(line, '|');
                if (parts.size() >= 12) {
                    Appointment app;
                    app.id = stoi(parts[0]);
                    app.doctorLogin = parts[1];
                    app.clientLogin = parts[2];
                    app.petName = parts[3];
                    app.date = parts[4];
                    app.time = parts[5];
                    app.procedure = parts[6];
                    app.price = stoi(parts[7]);
                    app.diagnosis = parts[8];
                    app.treatment = parts[9];
                    app.completed = (parts[10] == "1");
                    app.isAvailableSlot = (parts[11] == "1");

                    appointments.push_back(app);
                    nextAppointmentId = max(nextAppointmentId, app.id + 1);
                }
            }
            catch (const exception& e) {
                cerr << "Ошибка загрузки записи: " << e.what() << endl;
                cerr << "Строка с ошибкой: " << line << endl;
                continue;
            }
        }
        appsFile.close();
    }
}

// Регистрация пользователя
void registerUser() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== РЕГИСТРАЦИЯ ===");
    cout << endl;

    User newUser;
    newUser.role = "client";
    newUser.specialty = "0"; // Явно устанавливаем пустую специальность для клиента

    // Логин
    setColor(LIGHT_CYAN);
    printCentered("Введите логин: ");
    setColor(WHITE);
    string login;
    cin >> login;

    // Проверка на существующий логин
    for (const auto& user : users) {
        if (user.login == login) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Пользователь с таким логином уже существует!");
            setColor(WHITE);
            waitForEnter();
            return;
        }
    }
    newUser.login = login;

    // Пароль
    setColor(LIGHT_CYAN);
    printCentered("Введите пароль: ");
    setColor(WHITE);
    newUser.password = getPassword();
    cout << endl;

    // Имя
    setColor(LIGHT_CYAN);
    printCentered("Введите ваше имя: ");
    setColor(WHITE);
    cin.ignore();
    getline(cin, newUser.name);

    // Телефон
    setColor(LIGHT_CYAN);
    printCentered("Введите ваш телефон: ");
    setColor(WHITE);
    getline(cin, newUser.phone);

    users.push_back(newUser);
    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Регистрация прошла успешно! Теперь вы можете войти в систему.");
    setColor(WHITE);
    waitForEnter();
}

// Вход в систему
void login() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ВХОД В СИСТЕМУ ===");

    string login, password;

    setColor(LIGHT_CYAN);
    printCentered("Введите логин: ");
    setColor(WHITE);
    cin >> login;

    setColor(LIGHT_CYAN);
    printCentered("Введите пароль: ");
    setColor(WHITE);
    password = getPassword();

    // Проверка администратора
    if (login == "admin" && password == "admin123") {
        currentUser.login = "admin";
        currentUser.role = "admin";
        currentUser.name = "Администратор";

        setColor(LIGHT_GREEN);
        printCentered("\nВход выполнен успешно! Добро пожаловать, Администратор!");
        setColor(WHITE);
        waitForEnter();

        adminPanel();
        return;
    }

    // Поиск пользователя
    for (const auto& user : users) {
        if (user.login == login && user.password == password) {
            currentUser = user;

            setColor(LIGHT_GREEN);
            printCentered("\nВход выполнен успешно! Добро пожаловать, " + user.name + "!");
            setColor(WHITE);
            waitForEnter();

            if (user.role == "doctor") {
                doctorPanel();
            }
            else if (user.role == "client") {
                clientPanel();
            }
            return;
        }
    }

    setColor(LIGHT_RED);
    printCentered("\nОшибка: Неверный логин или пароль!");
    setColor(WHITE);
    waitForEnter();
}

// Панель администратора
void adminPanel() {
    vector<string> options = {
        "1. Управление пользователями",
        "2. Просмотр всех записей",
        "3. Просмотр информации о пользователе",
        "4. Добавить врача",
        "5. Удалить пользователя",
        "6. Выход"
    };

    int selected = 0;
    char key;

    do {
        printEnhancedMenu(options, selected);
        key = _getch();

        if (key == 72 && selected > 0) selected--;       // Стрелка вверх
        else if (key == 80 && selected < options.size() - 1) selected++; // Стрелка вниз
        else if (key == 13) {                           // Enter
            switch (selected) {
            case 0: manageUsers(); break;               // Управление пользователями (с фильтрами)
            case 1: viewAllAppointmentsWithFilter(); break; // Просмотр записей (с фильтрами)
            case 2: viewUserDetailsAdmin(); break;      // Детальный просмотр пользователя
            case 3: addDoctor(); break;                 // Добавление врача
            case 4: deleteUser(); break;                // Удаление пользователя
            case 5: return;                             // Выход
            }
        }
    } while (true);
}

// Просмотр пользователей (админ)
void viewUsers() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== СПИСОК ПОЛЬЗОВАТЕЛЕЙ ===");

    if (users.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("Пользователи не найдены!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    vector<string> columns = { "Логин", "Роль", "Имя", "Телефон", "Специальность" };
    vector<int> widths = { 15, 10, 20, 15, 20 };

    printEnhancedTableHeader(columns, widths);

    for (const auto& user : users) {
        vector<string> row = {
            user.login,
            user.role,
            user.name,
            user.phone,
            user.specialty
        };
        printTableRow(row, widths);
    }

    printTableFooter(widths);
    waitForEnter();
}

// Добавление врача (админ)
void addDoctor() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ДОБАВЛЕНИЕ ВРАЧА ===");
    cout << endl;

    User newDoctor;
    newDoctor.role = "doctor";
    newDoctor.specialty = ""; // Инициализируем, но потом обязательно заполняем

    // Логин
    setColor(LIGHT_CYAN);
    printCentered("Введите логин врача: ");
    setColor(WHITE);
    string login;
    cin >> login;

    // Проверка на существующий логин
    for (const auto& user : users) {
        if (user.login == login) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Пользователь с таким логином уже существует!");
            setColor(WHITE);
            waitForEnter();
            return;
        }
    }
    newDoctor.login = login;

    // Пароль
    setColor(LIGHT_CYAN);
    printCentered("Введите пароль врача: ");
    setColor(WHITE);
    newDoctor.password = getPassword();
    cout << endl;

    // Имя
    setColor(LIGHT_CYAN);
    printCentered("Введите имя врача: ");
    setColor(WHITE);
    cin.ignore();
    getline(cin, newDoctor.name);

    // Телефон
    setColor(LIGHT_CYAN);
    printCentered("Введите телефон врача: ");
    setColor(WHITE);
    getline(cin, newDoctor.phone);

    // Специальность (убедитесь, что это поле заполняется)
    setColor(LIGHT_CYAN);
    printCentered("Введите специальность врача: ");
    setColor(WHITE);
    getline(cin, newDoctor.specialty);

    // Проверка, что специальность не пустая
    if (newDoctor.specialty.empty()) {
        setColor(LIGHT_RED);
        printCentered("Ошибка: Специальность не может быть пустой!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    users.push_back(newDoctor);
    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Врач успешно добавлен!");
    setColor(WHITE);
    waitForEnter();
}

// Просмотр врачей (админ)
void viewDoctors() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== СПИСОК ВРАЧЕЙ ===");

    vector<string> columns = { "Логин", "Имя", "Телефон", "Специальность" };
    vector<int> widths = { 15, 20, 15, 30 };

    printEnhancedTableHeader(columns, widths);

    bool found = false;
    for (const auto& user : users) {
        if (user.role == "doctor") {
            vector<string> row = {
                user.login,
                user.name,
                user.phone,
                user.specialty
            };
            printTableRow(row, widths);
            found = true;
        }
    }

    if (!found) {
        setColor(LIGHT_YELLOW);
        printCentered("Врачи не найдены!");
        setColor(WHITE);
    }

    printTableFooter(widths);
    waitForEnter();
}

// Удаление врача (админ)
void deleteDoctor() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== УДАЛЕНИЕ ВРАЧА ===");

    string login;

    setColor(LIGHT_CYAN);
    printCentered("Введите логин врача для удаления: ");
    setColor(WHITE);
    cin >> login;

    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->login == login && it->role == "doctor") {
            users.erase(it);
            saveData();

            setColor(LIGHT_GREEN);
            printCentered("Врач успешно удален!");
            setColor(WHITE);
            waitForEnter();
            return;
        }
    }

    setColor(LIGHT_RED);
    printCentered("Ошибка: Врач с таким логином не найден!");
    setColor(WHITE);
    waitForEnter();
}

// Удаление пользователя (админ)
void deleteUser() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== УДАЛЕНИЕ ПОЛЬЗОВАТЕЛЯ ===");

    // Выводим список пользователей
    vector<string> columns = { "ID", "Логин", "Роль", "Имя" };
    vector<int> widths = { 5, 15, 10, 20 };
    printEnhancedTableHeader(columns, widths);

    for (int i = 0; i < users.size(); i++) {
        printTableRow({
            to_string(i + 1),
            users[i].login,
            users[i].role,
            users[i].name
            }, widths);
    }
    printTableFooter(widths);

    // Выбор пользователя для удаления
    int choice = getValidNumberInput("Введите ID пользователя для удаления (0 - отмена):", 0, users.size());
    if (choice == 0) return;

    if (users[choice - 1].login == "admin") {
        setColor(LIGHT_RED);
        printCentered("Нельзя удалить администратора!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Подтверждение удаления
    setColor(LIGHT_RED);
    printCentered("Вы уверены, что хотите удалить пользователя " + users[choice - 1].name + "? (y/n)");
    setColor(WHITE);

    char confirm;
    cin >> confirm;
    cin.ignore();

    if (tolower(confirm) == 'y') {
        string deletedLogin = users[choice - 1].login;
        users.erase(users.begin() + choice - 1);

        // Удаляем связанные данные
        pets.erase(remove_if(pets.begin(), pets.end(),
            [deletedLogin](const Pet& p) { return p.ownerLogin == deletedLogin; }), pets.end());

        for (auto& app : appointments) {
            if (app.clientLogin == deletedLogin) {
                app.clientLogin = "";
                app.petName = "";
                app.isAvailableSlot = true;
            }
        }

        saveData();
        setColor(LIGHT_GREEN);
        printCentered("Пользователь успешно удален!");
        setColor(WHITE);
    }
    else {
        setColor(LIGHT_YELLOW);
        printCentered("Удаление отменено");
        setColor(WHITE);
    }
    waitForEnter();
}

// Панель врача
void doctorPanel() {
    vector<string> options = {
        "1. Мои записи и расписание",
        "2. Завершить прием",
        "3. История пациентов",
        "4. Добавить слоты для записи",
        "5. Выход"
    };

    int selected = 0;
    char key;

    do {
        printEnhancedMenu(options, selected);
        key = _getch();

        if (key == 72 && selected > 0) selected--;
        else if (key == 80 && selected < options.size() - 1) selected++;
        else if (key == 13) {
            switch (selected) {
            case 0: viewDoctorAppointments(); break;
            case 1: completeAppointment(); break;
            case 2: viewPatientHistory(); break;
            case 3: addDoctorSchedule(); break;
            case 4: return;
            }
        }
    } while (true);
}

// Завершение приема (врач)
void completeAppointment() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ЗАВЕРШЕНИЕ ПРИЕМА ===");

    // Показываем текущие активные записи врача
    vector<Appointment*> activeApps;
    for (auto& app : appointments) {
        if (app.doctorLogin == currentUser.login && !app.completed && !app.clientLogin.empty()) {
            activeApps.push_back(&app);
        }
    }

    if (activeApps.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("Нет активных записей для завершения!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Выводим список активных записей
    vector<string> columns = { "ID", "Дата", "Время", "Клиент", "Питомец", "Процедура" };
    vector<int> widths = { 5, 12, 8, 20, 15, 25 };
    printEnhancedTableHeader(columns, widths);

    for (size_t i = 0; i < activeApps.size(); ++i) {
        auto& app = *activeApps[i];
        printTableRow({
            to_string(app.id),
            app.date,
            app.time,
            getClientName(app.clientLogin),
            app.petName,
            app.procedure
            }, widths);
    }
    printTableFooter(widths);

    // Выбор записи для завершения
    int id = getValidNumberInput("Введите ID записи для завершения (0 - отмена):", 0, INT_MAX);
    if (id == 0) return;

    // Поиск выбранной записи
    auto it = find_if(activeApps.begin(), activeApps.end(),
        [id](Appointment* app) { return app->id == id; });

    if (it == activeApps.end()) {
        setColor(LIGHT_RED);
        printCentered("Ошибка: Запись с таким ID не найдена среди ваших активных записей!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    Appointment& selectedApp = **it;

    // Ввод обязательных данных
    do {
        setColor(LIGHT_CYAN);
        printCentered("Введите диагноз (не может быть пустым): ");
        setColor(WHITE);
        getline(cin, selectedApp.diagnosis);
    } while (selectedApp.diagnosis.empty());

    do {
        setColor(LIGHT_CYAN);
        printCentered("Введите назначенное лечение (не может быть пустым): ");
        setColor(WHITE);
        getline(cin, selectedApp.treatment);
    } while (selectedApp.treatment.empty());

    // Завершаем приём
    selectedApp.completed = true;
    selectedApp.isAvailableSlot = false;
    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Прием #" + to_string(selectedApp.id) + " успешно завершен!");
    setColor(WHITE);
    waitForEnter();
}

void viewAppointments() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== МОИ ЗАПИСИ НА ПРИЕМ ===");

    vector<Appointment> clientApps;
    for (const auto& app : appointments) {
        if (app.clientLogin == currentUser.login) {
            clientApps.push_back(app);
        }
    }

    if (clientApps.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет записей на прием.");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    vector<string> columns = { "ID", "Дата", "Время", "Врач", "Питомец", "Процедура", "Статус" };
    vector<int> widths = { 5, 12, 8, 20, 15, 25, 15 };

    printEnhancedTableHeader(columns, widths);

    for (const auto& app : clientApps) {
        vector<string> row = {
            to_string(app.id),
            app.date,
            app.time,
            getDoctorName(app.doctorLogin),
            app.petName,
            app.procedure,
            app.completed ? "Завершен" : "Запланирован"
        };
        printTableRow(row, widths);
    }

    printTableFooter(widths);

    // Добавляем возможность просмотра деталей завершенного приема
    setColor(LIGHT_CYAN);
    printCentered("Введите ID завершенного приема для просмотра деталей (0 - назад): ");
    setColor(WHITE);

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 0) {
        return;
    }

    // Поиск выбранной записи
    auto it = find_if(clientApps.begin(), clientApps.end(),
        [choice](const Appointment& app) {
            return app.id == choice && app.completed;
        });

    if (it != clientApps.end()) {
        clearScreen();
        printEnhancedHeader();
        printCentered("=== ДЕТАЛИ ПРИЕМА #" + to_string(it->id) + " ===");

        vector<string> detailsColumns = { "Параметр", "Значение" };
        vector<int> detailsWidths = { 20, 60 };

        printEnhancedTableHeader(detailsColumns, detailsWidths);

        vector<vector<string>> detailsRows = {
            { "Дата", it->date },
            { "Время", it->time },
            { "Врач", getDoctorName(it->doctorLogin) },
            { "Питомец", it->petName },
            { "Процедура", it->procedure },
            { "Диагноз", it->diagnosis.empty() ? "не указан" : it->diagnosis },
            { "Лечение", it->treatment.empty() ? "не указано" : it->treatment },
            { "Стоимость", to_string(it->price) + " руб." }
        };

        for (const auto& row : detailsRows) {
            printTableRow(row, detailsWidths);
        }

        printTableFooter(detailsWidths);
        waitForEnter();
    }
    else {
        setColor(LIGHT_RED);
        printCentered("Запись не найдена или прием еще не завершен!");
        setColor(WHITE);
        waitForEnter();
    }
}

// Добавление расписания врача
void addDoctorSchedule() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ДОБАВЛЕНИЕ СЛОТОВ ===");

    string date;
    do {
        setColor(LIGHT_CYAN);
        printCentered("Введите дату (ДД.ММ.ГГГГ): ");
        setColor(WHITE);
        cin >> date;
        if (!validateDate(date)) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Неверный формат даты!");
            setColor(WHITE);
        }
        else if (isDateInPast(date)) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Нельзя добавить слоты на прошедшую дату!");
            setColor(WHITE);
        }
        else {
            break;
        }
    } while (true);

    int count;
    do {
        setColor(LIGHT_CYAN);
        printCentered("Сколько слотов добавить (1-10)? ");
        setColor(WHITE);
        cin >> count;
        if (cin.fail() || count < 1 || count > 10) {
            cin.clear();
            cin.ignore();
            setColor(LIGHT_RED);
            printCentered("Ошибка: Введите число от 1 до 10!");
            setColor(WHITE);
        }
        else {
            break;
        }
    } while (true);

    for (int i = 0; i < count; ++i) {
        string time;
        do {
            setColor(LIGHT_CYAN);
            printCentered("Введите время " + to_string(i + 1) + " (ЧЧ:ММ): ");
            setColor(WHITE);
            cin >> time;
            if (!validateTime(time)) {
                setColor(LIGHT_RED);
                printCentered("Ошибка: Неверный формат времени!");
                setColor(WHITE);
            }
            else if (!isTimeSlotAvailable(currentUser.login, date, time)) {
                setColor(LIGHT_RED);
                printCentered("Ошибка: Это время уже занято!");
                setColor(WHITE);
            }
            else {
                break;
            }
        } while (true);

        string procedure;
        setColor(LIGHT_CYAN);
        printCentered("Введите название процедуры: ");
        setColor(WHITE);
        cin.ignore();
        getline(cin, procedure);

        int price;
        do {
            setColor(LIGHT_CYAN);
            printCentered("Введите стоимость процедуры: ");
            setColor(WHITE);
            cin >> price;
            if (cin.fail() || price < 0) {
                cin.clear();
                cin.ignore();
                setColor(LIGHT_RED);
                printCentered("Ошибка: Введите корректную стоимость!");
                setColor(WHITE);
            }
            else {
                break;
            }
        } while (true);

        Appointment newSlot;
        newSlot.id = nextAppointmentId++;
        newSlot.doctorLogin = currentUser.login;
        newSlot.date = date;
        newSlot.time = time;
        newSlot.procedure = procedure;
        newSlot.price = price;
        newSlot.isAvailableSlot = true;
        newSlot.completed = false;

        appointments.push_back(newSlot);
    }

    saveData();
    setColor(LIGHT_GREEN);
    printCentered("Слоты успешно добавлены!");
    setColor(WHITE);
    waitForEnter();
}

// Панель клиента
void clientPanel() {
    vector<string> options = {
        "1. Мои питомцы",
        "2. Добавить питомца",
        "3. Редактировать питомца",
        "4. Удалить питомца",
        "5. Записаться на прием",
        "6. Мои записи",
        "7. Просмотреть назначенное лечение", // Новая опция
        "8. Выход"
    };

    int selected = 0;
    char key;

    do {
        printEnhancedMenu(options, selected);
        key = _getch();

        if (key == 72 && selected > 0) { // Стрелка вверх
            selected--;
        }
        else if (key == 80 && selected < options.size() - 1) { // Стрелка вниз
            selected++;
        }
        else if (key == 13) { // Enter
            switch (selected) {
            case 0: viewPets(); break;
            case 1: addPet(); break;
            case 2: editPet(); break;
            case 3: deletePet(); break;
            case 4: addAppointment(); break;
            case 5: viewAppointments(); break;
            case 6: viewPrescribedTreatment(); break;
            case 7: return; // Выход
            }
        }
    } while (true);
}

// Добавление питомца (клиент)
void addPet() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ДОБАВЛЕНИЕ ПИТОМЦА ===");

    Pet newPet;
    newPet.ownerLogin = currentUser.login;

    // Ввод клички
    while (true) {
        setColor(LIGHT_CYAN);
        printCentered("Введите кличку питомца: ");
        setColor(WHITE);

        // Получаем всю строку, включая пробелы
        string input;
        getline(cin, input);

        // Удаляем лишние пробелы в начале и конце
        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);

        if (input.empty()) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Кличка не может быть пустой!");
            setColor(WHITE);
            continue;
        }

        newPet.name = input;
        break;
    }

    // Ввод вида питомца
    setColor(LIGHT_CYAN);
    printCentered("Введите вид питомца (например, кот, собака): ");
    setColor(WHITE);
    getline(cin, newPet.type);

    // Ввод возраста
    while (true) {
        setColor(LIGHT_CYAN);
        printCentered("Введите возраст питомца: ");
        setColor(WHITE);

        string ageInput;
        getline(cin, ageInput);

        try {
            newPet.age = stoi(ageInput);
            if (newPet.age <= 0) throw invalid_argument("Возраст должен быть положительным");
            break;
        }
        catch (...) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Введите корректный возраст (положительное число)!");
            setColor(WHITE);
        }
    }

    pets.push_back(newPet);
    saveData();

    setColor(LIGHT_GREEN);
    printCentered("\nПитомец успешно добавлен!");
    setColor(WHITE);
    waitForEnter();
}

// Просмотр питомцев
void viewPets() {
    clearScreen();
    printEnhancedHeader();

    if (currentUser.role == "doctor") {
        printCentered("=== ИНФОРМАЦИЯ О ПАЦИЕНТАХ ===");

        string clientLogin;
        setColor(LIGHT_CYAN);
        printCentered("Введите логин клиента: ");
        setColor(WHITE);
        cin >> clientLogin;

        vector<Pet> clientPets;
        for (const auto& pet : pets) {
            if (pet.ownerLogin == clientLogin) {
                clientPets.push_back(pet);
            }
        }

        if (clientPets.empty()) {
            setColor(LIGHT_YELLOW);
            printCentered("Питомцы не найдены или клиент не существует!");
            setColor(WHITE);
            waitForEnter();
            return;
        }

        vector<string> columns = { "Кличка", "Вид", "Возраст" };
        vector<int> widths = { 20, 20, 10 };

        printEnhancedTableHeader(columns, widths);

        for (const auto& pet : clientPets) {
            vector<string> row = {
                pet.name,
                pet.type,
                to_string(pet.age)
            };
            printTableRow(row, widths);
        }

        printTableFooter(widths);
    }
    else {
        printCentered("=== МОИ ПИТОМЦЫ ===");

        vector<Pet> myPets;
        for (const auto& pet : pets) {
            if (pet.ownerLogin == currentUser.login) {
                myPets.push_back(pet);
            }
        }

        if (myPets.empty()) {
            setColor(LIGHT_YELLOW);
            printCentered("У вас пока нет питомцев!");
            setColor(WHITE);
            waitForEnter();
            return;
        }

        vector<string> columns = { "Кличка", "Вид", "Возраст" };
        vector<int> widths = { 20, 20, 10 };

        printEnhancedTableHeader(columns, widths);

        for (const auto& pet : myPets) {
            vector<string> row = {
                pet.name,
                pet.type,
                to_string(pet.age)
            };
            printTableRow(row, widths);
        }

        printTableFooter(widths);
    }

    waitForEnter();
}

// Редактирование питомца (клиент)
void editPet() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== РЕДАКТИРОВАНИЕ ПИТОМЦА ===");

    // Получаем список питомцев текущего пользователя
    vector<Pet*> userPets;
    for (auto& pet : pets) {
        if (pet.ownerLogin == currentUser.login) {
            userPets.push_back(&pet);
        }
    }

    if (userPets.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет питомцев для редактирования!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Выводим таблицу с питомцами
    vector<string> columns = { "ID", "Кличка", "Вид", "Возраст" };
    vector<int> widths = { 5, 20, 20, 10 };

    printEnhancedTableHeader(columns, widths);

    for (int i = 0; i < userPets.size(); ++i) {
        vector<string> row = {
            to_string(i + 1),
            userPets[i]->name,
            userPets[i]->type,
            to_string(userPets[i]->age)
        };
        printTableRow(row, widths);
    }

    printTableFooter(widths);

    // Выбор питомца для редактирования
    int choice = getValidNumberInput(
        "Введите ID питомца для редактирования (0 - отмена):",
        1, userPets.size()
    );

    if (choice == 0) {
        return;
    }

    Pet& petToEdit = *userPets[choice - 1];

    // Ввод новых данных
    // Новое имя
    setColor(LIGHT_CYAN);
    printCentered("Текущая кличка: " + petToEdit.name);
    printCentered("Введите новую кличку (оставьте пустым, чтобы не менять): ");
    setColor(WHITE);
    string newName;
    getline(cin, newName);
    if (!newName.empty()) {
        petToEdit.name = newName;
    }

    // Новый вид
    setColor(LIGHT_CYAN);
    printCentered("Текущий вид: " + petToEdit.type);
    printCentered("Введите новый вид (оставьте пустым, чтобы не менять): ");
    setColor(WHITE);
    string newType;
    getline(cin, newType);
    if (!newType.empty()) {
        petToEdit.type = newType;
    }

    // Новый возраст
    while (true) {
        setColor(LIGHT_CYAN);
        printCentered("Текущий возраст: " + to_string(petToEdit.age));
        printCentered("Введите новый возраст (0 - не менять): ");
        setColor(WHITE);
        string ageInput;
        getline(cin, ageInput);

        if (ageInput == "0" || ageInput.empty()) {
            break;
        }

        try {
            int newAge = stoi(ageInput);
            if (newAge <= 0) {
                throw invalid_argument("Возраст должен быть положительным");
            }
            petToEdit.age = newAge;
            break;
        }
        catch (...) {
            setColor(LIGHT_RED);
            printCentered("Ошибка: Введите корректный возраст (положительное число)!");
            setColor(WHITE);
        }
    }

    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Информация о питомце успешно обновлена!");
    setColor(WHITE);
    waitForEnter();
}

// Удаление питомца (клиент)
void deletePet() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== УДАЛЕНИЕ ПИТОМЦА ===");

    vector<Pet*> userPets;
    for (auto& pet : pets) {
        if (pet.ownerLogin == currentUser.login) {
            userPets.push_back(&pet);
        }
    }

    if (userPets.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет питомцев для удаления!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Выводим таблицу с питомцами
    vector<string> columns = { "ID", "Кличка", "Вид", "Возраст" };
    vector<int> widths = { 5, 20, 20, 10 };

    printEnhancedTableHeader(columns, widths);

    for (int i = 0; i < userPets.size(); ++i) {
        vector<string> row = {
            to_string(i + 1),
            userPets[i]->name,
            userPets[i]->type,
            to_string(userPets[i]->age)
        };
        printTableRow(row, widths);
    }

    printTableFooter(widths);

    // Выбор питомца для удаления
    int choice = getValidNumberInput(
        "Введите ID питомца для удаления (0 - отмена):",
        1, userPets.size()
    );

    if (choice == 0) {
        return;
    }

    // Находим и удаляем питомца
    string petName = userPets[choice - 1]->name;
    pets.erase(remove_if(pets.begin(), pets.end(),
        [&](const Pet& p) {
            return p.ownerLogin == currentUser.login && p.name == petName;
        }), pets.end());

    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Питомец успешно удален!");
    setColor(WHITE);
    waitForEnter();
}

// Добавление записи на прием (клиент)
void addAppointment() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ЗАПИСЬ НА ПРИЕМ ===");

    // Проверка наличия питомцев
    vector<Pet*> clientPets;
    for (auto& pet : pets) {
        if (pet.ownerLogin == currentUser.login) {
            clientPets.push_back(&pet);
        }
    }

    if (clientPets.empty()) {
        setColor(LIGHT_RED);
        printCentered("Ошибка: У вас нет питомцев! Сначала добавьте питомца.");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Получаем доступные записи
    vector<Appointment*> availableApps;
    for (auto& app : appointments) {
        if (app.isAvailableSlot && app.clientLogin.empty() && !app.completed) {
            availableApps.push_back(&app);
        }
    }

    if (availableApps.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("Нет доступных записей. Попробуйте позже.");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Сортируем по дате и времени
    sort(availableApps.begin(), availableApps.end(), [](Appointment* a, Appointment* b) {
        if (a->date == b->date) return a->time < b->time;
        return a->date < b->date;
        });

    // Показываем доступные записи
    vector<string> columns = { "ID", "Дата", "Время", "Врач", "Процедура", "Стоимость" };
    vector<int> widths = { 5, 12, 8, 20, 25, 10 };

    printEnhancedTableHeader(columns, widths);

    for (int i = 0; i < availableApps.size(); ++i) {
        auto& app = *availableApps[i];
        vector<string> row = {
            to_string(i + 1),
            app.date,
            app.time,
            getDoctorName(app.doctorLogin),
            app.procedure,
            to_string(app.price) + " руб."
        };
        printTableRow(row, widths);
    }
    printTableFooter(widths);

    // Выбор записи
    int choice = getValidNumberInput(
        "Выберите запись для бронирования (ID, 0 - отмена):",
        1, availableApps.size()
    );

    if (choice == 0) {
        return;
    }

    // Выбор питомца
    setColor(LIGHT_CYAN);
    printCentered("Ваши питомцы:");
    setColor(WHITE);

    vector<string> petColumns = { "ID", "Кличка", "Вид", "Возраст" };
    vector<int> petWidths = { 5, 20, 20, 10 };
    printEnhancedTableHeader(petColumns, petWidths);

    for (int i = 0; i < clientPets.size(); ++i) {
        vector<string> row = {
            to_string(i + 1),
            clientPets[i]->name,
            clientPets[i]->type,
            to_string(clientPets[i]->age)
        };
        printTableRow(row, petWidths);
    }
    printTableFooter(petWidths);

    int petChoice = getValidNumberInput(
        "Выберите питомца (ID, 0 - отмена):",
        1, clientPets.size()
    );

    if (petChoice == 0) {
        return;
    }

    // Бронирование
    Appointment& selectedApp = *availableApps[choice - 1];
    selectedApp.clientLogin = currentUser.login;
    selectedApp.petName = clientPets[petChoice - 1]->name;
    saveData();

    setColor(LIGHT_GREEN);
    printCentered("Вы успешно записаны на прием!");
    setColor(WHITE);
    waitForEnter();
}

// Просмотр записей на прием
void viewDoctorAppointments() {
    bool needRefresh = true;
    int filterMode = 0; // 0-все, 1-сегодня, 2-свободные, 3-активные
    string today = getCurrentDate();

    while (true) {
        if (needRefresh) {
            clearScreen();
            printEnhancedHeader();
            printCentered("=== МОИ ЗАПИСИ И РАСПИСАНИЕ ===");

            // Собираем записи врача
            vector<Appointment*> doctorApps;
            for (auto& app : appointments) {
                if (app.doctorLogin == currentUser.login) {
                    doctorApps.push_back(&app);
                }
            }

            // Если записей нет вообще
            if (doctorApps.empty()) {
                setColor(LIGHT_YELLOW);
                printCentered("У вас пока нет записей");
                printCentered("Добавьте расписание через меню врача");
                setColor(WHITE);

                waitForEnter();
                return;
            }

            // Фильтруем записи
            vector<Appointment*> filteredApps;
            for (auto& app : doctorApps) {
                if (filterMode == 1 && app->date != today) continue;
                if (filterMode == 2 && !app->clientLogin.empty()) continue;
                if (filterMode == 3 && app->clientLogin.empty()) continue;
                filteredApps.push_back(app);
            }

            // Если записи есть, но не подходят под фильтр
            if (filteredApps.empty()) {
                setColor(LIGHT_YELLOW);
                printCentered("Нет записей по выбранному фильтру");
                printCentered("Измените фильтр или добавьте новые записи");
                setColor(WHITE);
            }
            else {
                // Сортируем оставшиеся записи
                sort(filteredApps.begin(), filteredApps.end(), [today](Appointment* a, Appointment* b) {
                    bool aIsToday = (a->date == today);
                    bool bIsToday = (b->date == today);
                    if (aIsToday != bIsToday) return aIsToday;
                    return (a->date == b->date) ? (a->time < b->time) : (a->date < b->date);
                    });

                // Выводим таблицу
                vector<string> columns = { "ID", "Дата", "Время", "Пациент", "Питомец", "Процедура", "Статус" };
                vector<int> widths = { 5, 12, 8, 20, 15, 25, 15 };
                printEnhancedTableHeader(columns, widths);

                for (const auto& app : filteredApps) {
                    string status = app->completed ? "Завершён" :
                        (app->clientLogin.empty() ? "Свободно" : "Забронировано");
                    printTableRow({
                        to_string(app->id),
                        app->date,
                        app->time,
                        app->clientLogin.empty() ? "---" : getClientName(app->clientLogin),
                        app->petName.empty() ? "---" : app->petName,
                        app->procedure,
                        status
                        }, widths);
                }
                printTableFooter(widths);
            }

            // Центрированные подсказки по фильтрам
            string filters[] = {
                "F1 - Только сегодня",
                "F2 - Свободные",
                "F3 - Активные",
                "ESC - Сброс"
            };

            // Собираем все подсказки в одну строку с разделителями
            string hint;
            for (const auto& f : filters) {
                if (!hint.empty()) hint += "   ";
                hint += f;
            }

            // Выводим по центру с декоративной линией
            setColor(LIGHT_PURPLE);
            printCentered("");
            printCentered(hint);
            printCentered(string(hint.length(), '~'));
            printCentered("Нажмите Enter для возврата");
            setColor(WHITE);

            needRefresh = false;
        }

        // Обработка клавиш
        if (_kbhit()) {
            int key = _getch();

            if (key == 0 || key == 0xE0) { // Специальные клавиши
                key = _getch();
                switch (key) {
                case 59: filterMode = 1; break; // F1
                case 60: filterMode = 2; break; // F2
                case 61: filterMode = 3; break; // F3
                default: continue;
                }
                needRefresh = true;
            }
            else if (key == 27) { // ESC - сброс
                filterMode = 0;
                needRefresh = true;
            }
            else if (key == 13) { // Enter - выход
                return;
            }
        }
    }
}

// Просмотр всех записей (админ)
void viewAllAppointments() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ВСЕ ЗАПИСИ НА ПРИЕМ ===");

    if (appointments.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("Нет доступных записей.");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Ширины столбцов (учитываем возможность переноса)
    vector<string> columns = { "ID", "Клиент", "Врач", "Питомец", "Дата", "Время", "Процедура", "Цена", "Статус" };
    vector<int> widths = { 4, 12, 12, 10, 10, 6, 20, 6, 10 };

    printEnhancedTableHeader(columns, widths);

    for (const auto& app : appointments) {
        try {
            vector<string> row = {
                to_string(app.id),
                app.clientLogin.empty() ? "Свободно" : getClientName(app.clientLogin),
                getDoctorName(app.doctorLogin),
                app.petName.empty() ? "-" : app.petName,
                app.date,
                app.time,
                app.procedure,
                to_string(app.price) + "р",
                app.completed ? "Готово" : (app.isAvailableSlot ? "Свободно" : "Бронь")
            };
            printTableRow(row, widths);
        }
        catch (const exception& e) {
            // Если ошибка, выводим хотя бы ID и сообщение об ошибке
            vector<string> errorRow = {
                to_string(app.id),
                "Ошибка",
                "Ошибка",
                "Ошибка",
                "Ошибка",
                "Ошибка",
                "Ошибка данных",
                "Ошибка",
                "Ошибка"
            };
            printTableRow(errorRow, widths);
            continue;
        }
    }

    // Нижняя граница таблицы
    string bottomLine = "+";
    for (size_t i = 0; i < widths.size(); ++i) {
        bottomLine += string(widths[i] + 2, '-') + "+";
    }
    printCentered(bottomLine);

    setColor(LIGHT_CYAN);
    printCentered("Всего записей: " + to_string(appointments.size()));
    setColor(WHITE);

    waitForEnter();
}

// Главное меню
void mainMenu() {
    vector<string> options = {
        "1. Вход",
        "2. Регистрация",
        "3. Выход"
    };

    int selected = 0;
    char key;

    do {
        printEnhancedMenu(options, selected);
        key = _getch();

        if (key == 72 && selected > 0) { // Стрелка вверх
            selected--;
        }
        else if (key == 80 && selected < options.size() - 1) { // Стрелка вниз
            selected++;
        }
        else if (key == 13) { // Enter
            switch (selected) {
            case 0:
                login();
                break;
            case 1:
                registerUser();
                break;
            case 2:
                return; // Выход
            }
        }
    } while (true);
}

void editAppointment() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== РЕДАКТИРОВАНИЕ ЗАПИСИ ===");

    if (currentUser.role != "doctor") {
        setColor(LIGHT_RED);
        printCentered("Ошибка: Только врачи могут редактировать записи!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    int id;
    setColor(LIGHT_CYAN);
    printCentered("Введите ID записи для редактирования: ");
    setColor(WHITE);
    cin >> id;

    for (auto& app : appointments) {
        if (app.id == id && app.doctorLogin == currentUser.login) {
            setColor(LIGHT_CYAN);
            printCentered("Текущая процедура: " + app.procedure);
            printCentered("Введите новую процедуру: ");
            setColor(WHITE);
            cin.ignore();
            getline(cin, app.procedure);

            setColor(LIGHT_CYAN);
            printCentered("Текущая стоимость: " + to_string(app.price));
            printCentered("Введите новую стоимость: ");
            setColor(WHITE);
            cin >> app.price;

            saveData();
            setColor(LIGHT_GREEN);
            printCentered("Запись успешно обновлена!");
            setColor(WHITE);
            waitForEnter();
            return;
        }
    }

    setColor(LIGHT_RED);
    printCentered("Ошибка: Запись не найдена!");
    setColor(WHITE);
    waitForEnter();
}

void deleteAppointment() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== УДАЛЕНИЕ ЗАПИСИ ===");

    int id;
    setColor(LIGHT_CYAN);
    printCentered("Введите ID записи для удаления: ");
    setColor(WHITE);
    cin >> id;

    for (auto it = appointments.begin(); it != appointments.end(); ++it) {
        if (it->id == id &&
            (it->doctorLogin == currentUser.login ||
                it->clientLogin == currentUser.login)) {
            appointments.erase(it);
            saveData();
            setColor(LIGHT_GREEN);
            printCentered("Запись успешно удалена!");
            setColor(WHITE);
            waitForEnter();
            return;
        }
    }

    setColor(LIGHT_RED);
    printCentered("Ошибка: Запись не найдена!");
    setColor(WHITE);
    waitForEnter();
}

void viewUsersWithFilter() {
    int filterMode = 0; // 0-все, 1-врачи, 2-клиенты
    int sortMode = 0;   // 0-по логину, 1-по имени, 2-по роли
    bool needRefresh = true;

    while (true) {
        if (needRefresh) {
            clearScreen();
            printEnhancedHeader();
            printCentered("=== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ===");

            // Фильтрация пользователей
            vector<User> filteredUsers;
            for (const auto& user : users) {
                if (filterMode == 1 && user.role != "doctor") continue;
                if (filterMode == 2 && user.role != "client") continue;
                filteredUsers.push_back(user);
            }

            // Сортировка
            sort(filteredUsers.begin(), filteredUsers.end(), [sortMode](const User& a, const User& b) {
                switch (sortMode) {
                case 0: return a.login < b.login;
                case 1: return a.name < b.name;
                case 2: return (a.role == b.role) ? a.login < b.login : a.role < b.role;
                default: return a.login < b.login;
                }
                });

            // Вывод таблицы
            vector<string> columns = { "Логин", "Роль", "Имя", "Телефон", "Специальность" };
            vector<int> widths = { 15, 10, 20, 15, 20 };
            printEnhancedTableHeader(columns, widths);

            for (const auto& user : filteredUsers) {
                printTableRow({
                    user.login,
                    user.role,
                    user.name,
                    user.phone,
                    user.specialty
                    }, widths);
            }
            printTableFooter(widths);

            // Подсказки по фильтрам и сортировке
            setColor(LIGHT_PURPLE);
            printCentered("F1 - Все пользователи | F2 - Только врачи | F3 - Только клиенты");
            printCentered("F4 - Сорт. по логину | F5 - Сорт. по имени | F6 - Сорт. по роли");
            printCentered("Enter - Просмотр пользователя | ESC - Выход");
            setColor(WHITE);

            needRefresh = false;
        }

        if (_kbhit()) {
            int key = _getch();
            if (key == 0 || key == 0xE0) {
                key = _getch();
                switch (key) {
                case 59: filterMode = 0; break;  // F1
                case 60: filterMode = 1; break;  // F2
                case 61: filterMode = 2; break;  // F3
                case 62: sortMode = 0; break;    // F4
                case 63: sortMode = 1; break;    // F5
                case 64: sortMode = 2; break;    // F6
                default: continue;
                }
                needRefresh = true;
            }
            else if (key == 13) { // Enter - просмотр пользователя
                viewUserDetails();
                needRefresh = true;
            }
            else if (key == 27) { // ESC - выход
                return;
            }
        }
    }
}

void viewUserDetails() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ПРОСМОТР ПОЛЬЗОВАТЕЛЯ ===");

    setColor(LIGHT_CYAN);
    printCentered("Введите логин пользователя: ");
    setColor(WHITE);
    string login;
    cin >> login;

    auto it = find_if(users.begin(), users.end(), [login](const User& u) { return u.login == login; });
    if (it == users.end()) {
        setColor(LIGHT_RED);
        printCentered("Пользователь не найден!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    clearScreen();
    printEnhancedHeader();
    printCentered("=== ИНФОРМАЦИЯ О ПОЛЬЗОВАТЕЛЕ ===");

    vector<string> columns = { "Параметр", "Значение" };
    vector<int> widths = { 20, 40 };
    printEnhancedTableHeader(columns, widths);

    printTableRow({ "Логин", it->login }, widths);
    printTableRow({ "Роль", it->role }, widths);
    printTableRow({ "Имя", it->name }, widths);
    printTableRow({ "Телефон", it->phone }, widths);
    if (it->role == "doctor") {
        printTableRow({ "Специальность", it->specialty }, widths);
    }

    // Показываем питомцев для клиентов
    if (it->role == "client") {
        vector<Pet> userPets;
        for (const auto& pet : pets) {
            if (pet.ownerLogin == it->login) {
                userPets.push_back(pet);
            }
        }

        string petsInfo = userPets.empty() ? "Нет питомцев" : "";
        for (const auto& pet : userPets) {
            if (!petsInfo.empty()) petsInfo += "\n";
            petsInfo += pet.name + " (" + pet.type + "), " + to_string(pet.age) + " лет";
        }
        printTableRow({ "Питомцы", petsInfo }, widths);
    }

    printTableFooter(widths);
    waitForEnter();
}

void viewAllAppointmentsWithFilter() {
    int filterMode = 0; // 0-все, 1-свободные, 2-занятые, 3-завершенные
    int sortMode = 0;   // 0-по дате, 1-по врачу, 2-по клиенту
    bool needRefresh = true;

    while (true) {
        if (needRefresh) {
            clearScreen();
            printEnhancedHeader();
            printCentered("=== ВСЕ ЗАПИСИ НА ПРИЕМ ===");

            // Фильтрация записей
            vector<Appointment*> filteredApps;
            for (auto& app : appointments) {
                if (filterMode == 1 && !app.isAvailableSlot) continue;
                if (filterMode == 2 && (app.isAvailableSlot || app.completed)) continue;
                if (filterMode == 3 && !app.completed) continue;
                filteredApps.push_back(&app);
            }

            // Сортировка
            sort(filteredApps.begin(), filteredApps.end(), [sortMode](Appointment* a, Appointment* b) {
                switch (sortMode) {
                case 0: // По дате
                    return (a->date == b->date) ? (a->time < b->time) : (a->date < b->date);
                case 1: // По врачу
                    return (a->doctorLogin == b->doctorLogin) ?
                        (a->date < b->date) : (a->doctorLogin < b->doctorLogin);
                case 2: // По клиенту
                    return (a->clientLogin == b->clientLogin) ?
                        (a->date < b->date) : (a->clientLogin < b->clientLogin);
                default: return a->id < b->id;
                }
                });

            // Вывод таблицы
            vector<string> columns = { "ID", "Дата", "Время", "Врач", "Клиент", "Питомец", "Статус" };
            vector<int> widths = { 5, 12, 8, 15, 15, 15, 15 };
            printEnhancedTableHeader(columns, widths);

            for (const auto& app : filteredApps) {
                string status;
                if (app->completed) status = "Завершен";
                else if (app->isAvailableSlot) status = "Свободен";
                else status = "Забронирован";

                printTableRow({
                    to_string(app->id),
                    app->date,
                    app->time,
                    getDoctorName(app->doctorLogin),
                    app->clientLogin.empty() ? "---" : getClientName(app->clientLogin),
                    app->petName.empty() ? "---" : app->petName,
                    status
                    }, widths);
            }
            printTableFooter(widths);

            // Подсказки
            setColor(LIGHT_PURPLE);
            printCentered("F1 - Все | F2 - Свободные | F3 - Занятые | F4 - Завершенные");
            printCentered("F5 - Сорт. по дате | F6 - Сорт. по врачу | F7 - Сорт. по клиенту");
            printCentered("ESC - Выход");
            setColor(WHITE);

            needRefresh = false;
        }

        if (_kbhit()) {
            int key = _getch();
            if (key == 0 || key == 0xE0) {
                key = _getch();
                switch (key) {
                case 59: filterMode = 0; break;  // F1
                case 60: filterMode = 1; break;  // F2
                case 61: filterMode = 2; break;  // F3
                case 62: filterMode = 3; break;  // F4
                case 63: sortMode = 0; break;    // F5
                case 64: sortMode = 1; break;    // F6
                case 65: sortMode = 2; break;    // F7
                default: continue;
                }
                needRefresh = true;
            }
            else if (key == 27) { // ESC
                return;
            }
        }
    }
}

void manageUsers() {
    int filterMode = 0; // 0-все, 1-врачи, 2-клиенты
    int sortMode = 0;   // 0-по логину, 1-по имени
    bool needRefresh = true;

    while (true) {
        if (needRefresh) {
            clearScreen();
            printEnhancedHeader();
            printCentered("=== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ===");

            // Фильтрация и сортировка
            vector<User> filteredUsers = users;
            filteredUsers.erase(remove_if(filteredUsers.begin(), filteredUsers.end(),
                [filterMode](const User& u) {
                    if (filterMode == 1) return u.role != "doctor";
                    if (filterMode == 2) return u.role != "client";
                    return false;
                }), filteredUsers.end());

            sort(filteredUsers.begin(), filteredUsers.end(),
                [sortMode](const User& a, const User& b) {
                    if (sortMode == 0) return a.login < b.login;
                    return a.name < b.name;
                });

            // Вывод таблицы
            vector<string> columns = { "ID", "Логин", "Роль", "Имя", "Телефон" };
            vector<int> widths = { 5, 15, 10, 20, 15 };
            printEnhancedTableHeader(columns, widths);

            for (int i = 0; i < filteredUsers.size(); i++) {
                printTableRow({
                    to_string(i + 1),
                    filteredUsers[i].login,
                    filteredUsers[i].role,
                    filteredUsers[i].name,
                    filteredUsers[i].phone
                    }, widths);
            }
            printTableFooter(widths);

            // Подсказки
            setColor(LIGHT_PURPLE);
            printCentered("F1 - Все | F2 - Врачи | F3 - Клиенты | F4 - Сорт.по логину | F5 - Сорт.по имени");
            printCentered("Enter - Просмотр | Del - Удалить | ESC - Выход");
            setColor(WHITE);

            needRefresh = false;
        }

        if (_kbhit()) {
            int key = _getch();
            if (key == 0 || key == 0xE0) {
                key = _getch();
                switch (key) {
                case 59: filterMode = 0; break;  // F1
                case 60: filterMode = 1; break;  // F2
                case 61: filterMode = 2; break;  // F3
                case 62: sortMode = 0; break;    // F4
                case 63: sortMode = 1; break;    // F5
                case 83: { // Delete
                    deleteUser();
                    needRefresh = true;
                    break;
                }
                default: continue;
                }
                needRefresh = true;
            }
            else if (key == 13) { // Enter - просмотр
                viewUserDetailsAdmin();
                needRefresh = true;
            }
            else if (key == 27) { // ESC
                return;
            }
        }
    }
}

void viewUserDetailsAdmin() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ИНФОРМАЦИЯ О ПОЛЬЗОВАТЕЛЕ ===");

    // Выводим список пользователей для выбора
    vector<string> columns = { "ID", "Логин", "Роль", "Имя" };
    vector<int> widths = { 5, 15, 10, 20 };
    printEnhancedTableHeader(columns, widths);

    for (int i = 0; i < users.size(); i++) {
        printTableRow({
            to_string(i + 1),
            users[i].login,
            users[i].role,
            users[i].name
            }, widths);
    }
    printTableFooter(widths);

    // Выбор пользователя
    int choice = getValidNumberInput("Введите ID пользователя (0 - отмена):", 0, users.size());
    if (choice == 0) return;

    User& user = users[choice - 1];
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ДАННЫЕ ПОЛЬЗОВАТЕЛЯ: " + user.name + " ===");

    // Основная информация
    vector<string> infoColumns = { "Параметр", "Значение" };
    vector<int> infoWidths = { 20, 40 };
    printEnhancedTableHeader(infoColumns, infoWidths);

    printTableRow({ "Логин", user.login }, infoWidths);
    printTableRow({ "Роль", user.role }, infoWidths);
    printTableRow({ "Имя", user.name }, infoWidths);
    printTableRow({ "Телефон", user.phone }, infoWidths);
    if (user.role == "doctor") {
        printTableRow({ "Специальность", user.specialty }, infoWidths);
    }
    printTableFooter(infoWidths);

    // Питомцы пользователя (для клиентов)
    if (user.role == "client") {
        vector<Pet> userPets;
        for (const auto& pet : pets) {
            if (pet.ownerLogin == user.login) {
                userPets.push_back(pet);
            }
        }

        printCentered("=== ПИТОМЦЫ ===");
        if (userPets.empty()) {
            printCentered("Нет питомцев");
        }
        else {
            vector<string> petColumns = { "Кличка", "Вид", "Возраст" };
            vector<int> petWidths = { 20, 20, 10 };
            printEnhancedTableHeader(petColumns, petWidths);

            for (const auto& pet : userPets) {
                printTableRow({ pet.name, pet.type, to_string(pet.age) }, petWidths);
            }
            printTableFooter(petWidths);
        }
    }

    // История посещений (для клиентов)
    if (user.role == "client") {
        vector<Appointment> userApps;
        for (const auto& app : appointments) {
            if (app.clientLogin == user.login && app.completed) {
                userApps.push_back(app);
            }
        }

        printCentered("=== ИСТОРИЯ ПОСЕЩЕНИЙ ===");
        if (userApps.empty()) {
            printCentered("Нет завершенных посещений");
        }
        else {
            vector<string> appColumns = { "Дата", "Врач", "Питомец", "Процедура" };
            vector<int> appWidths = { 12, 20, 15, 25 };
            printEnhancedTableHeader(appColumns, appWidths);

            for (const auto& app : userApps) {
                printTableRow({
                    app.date,
                    getDoctorName(app.doctorLogin),
                    app.petName,
                    app.procedure
                    }, appWidths);
            }
            printTableFooter(appWidths);
        }
    }

    waitForEnter();
}

void viewPatientHistory() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ИСТОРИЯ ПАЦИЕНТОВ ===");

    // Собираем завершённые приёмы текущего врача
    vector<Appointment> completedApps;
    for (const auto& app : appointments) {
        if (app.doctorLogin == currentUser.login && app.completed && !app.clientLogin.empty()) {
            completedApps.push_back(app);
        }
    }

    if (completedApps.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет завершенных приемов в истории!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Группируем по пациентам
    unordered_map<string, vector<Appointment>> patientHistory;
    for (const auto& app : completedApps) {
        patientHistory[app.clientLogin].push_back(app);
    }

    if (patientHistory.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет завершенных приемов!");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Выводим список пациентов
    vector<string> columns = { "ID", "Клиент", "Кол-во посещений" };
    vector<int> widths = { 5, 30, 15 };
    printEnhancedTableHeader(columns, widths);

    vector<string> clientLogins;
    int index = 1;
    for (const auto& [login, apps] : patientHistory) {
        clientLogins.push_back(login);
        printTableRow({
            to_string(index),
            getClientName(login),
            to_string(apps.size())
            }, widths);
        index++;
    }
    printTableFooter(widths);

    // Выбор пациента
    int choice = getValidNumberInput("Введите ID пациента (0 - отмена):", 0, clientLogins.size());
    if (choice == 0) return;

    string selectedLogin = clientLogins[choice - 1];
    vector<Appointment> selectedApps = patientHistory[selectedLogin];

    // Выводим подробную историю
    clearScreen();
    printEnhancedHeader();
    printCentered("=== ИСТОРИЯ ПАЦИЕНТА: " + getClientName(selectedLogin) + " ===");

    // Информация о пациенте
    User client = *find_if(users.begin(), users.end(),
        [selectedLogin](const User& u) { return u.login == selectedLogin; });

    vector<string> infoColumns = { "Параметр", "Значение" };
    vector<int> infoWidths = { 20, 40 };
    printEnhancedTableHeader(infoColumns, infoWidths);

    printTableRow({ "Имя", client.name }, infoWidths);
    printTableRow({ "Телефон", client.phone }, infoWidths);

    // Питомцы пациента
    string petsInfo;
    for (const auto& pet : pets) {
        if (pet.ownerLogin == selectedLogin) {
            if (!petsInfo.empty()) petsInfo += "\n";
            petsInfo += pet.name + " (" + pet.type + "), " + to_string(pet.age) + " лет";
        }
    }
    printTableRow({ "Питомцы", petsInfo.empty() ? "Нет питомцев" : petsInfo }, infoWidths);
    printTableFooter(infoWidths);

    // История посещений
    printCentered("=== ИСТОРИЯ ЛЕЧЕНИЯ ===");
    vector<string> historyColumns = { "Дата", "Питомец", "Процедура", "Диагноз", "Лечение" };
    vector<int> historyWidths = { 12, 15, 20, 25, 25 };
    printEnhancedTableHeader(historyColumns, historyWidths);

    for (const auto& app : selectedApps) {
        printTableRow({
            app.date + " " + app.time,
            app.petName,
            app.procedure,
            app.diagnosis,
            app.treatment
            }, historyWidths);
    }
    printTableFooter(historyWidths);

    waitForEnter();
}

void viewPrescribedTreatment() {
    clearScreen();
    printEnhancedHeader();
    printCentered("=== НАЗНАЧЕННОЕ ЛЕЧЕНИЕ ===");

    // Собираем завершенные приемы текущего клиента
    vector<Appointment> clientCompletedApps;
    for (const auto& app : appointments) {
        if (app.clientLogin == currentUser.login && app.completed) {
            clientCompletedApps.push_back(app);
        }
    }

    if (clientCompletedApps.empty()) {
        setColor(LIGHT_YELLOW);
        printCentered("У вас нет завершенных приемов с назначенным лечением.");
        setColor(WHITE);
        waitForEnter();
        return;
    }

    // Сортируем по дате (новые сначала)
    sort(clientCompletedApps.begin(), clientCompletedApps.end(),
        [](const Appointment& a, const Appointment& b) {
            return (a.date == b.date) ? (a.time > b.time) : (a.date > b.date);
        });

    // Выводим список приемов
    vector<string> columns = { "ID", "Дата", "Врач", "Питомец", "Процедура" };
    vector<int> widths = { 5, 12, 20, 15, 25 };
    printEnhancedTableHeader(columns, widths);

    for (const auto& app : clientCompletedApps) {
        printTableRow({
            to_string(app.id),
            app.date,
            getDoctorName(app.doctorLogin),
            app.petName,
            app.procedure
            }, widths);
    }
    printTableFooter(widths);

    // Выбор записи для просмотра лечения
    int choice = getValidNumberInput("Введите ID приема для просмотра лечения (0 - отмена):",
        0, clientCompletedApps.back().id);
    if (choice == 0) return;

    // Находим выбранный прием
    auto it = find_if(clientCompletedApps.begin(), clientCompletedApps.end(),
        [choice](const Appointment& app) { return app.id == choice; });

    if (it != clientCompletedApps.end()) {
        clearScreen();
        printEnhancedHeader();
        printCentered("=== ДЕТАЛИ ЛЕЧЕНИЯ ===");

        vector<string> treatmentColumns = { "Параметр", "Значение" };
        vector<int> treatmentWidths = { 20, 50 };
        printEnhancedTableHeader(treatmentColumns, treatmentWidths);

        printTableRow({ "Дата приема", it->date + " " + it->time }, treatmentWidths);
        printTableRow({ "Врач", getDoctorName(it->doctorLogin) }, treatmentWidths);
        printTableRow({ "Питомец", it->petName }, treatmentWidths);
        printTableRow({ "Процедура", it->procedure }, treatmentWidths);
        printTableRow({ "Диагноз", it->diagnosis }, treatmentWidths);

        // Разбиваем лечение на строки для лучшего отображения
        vector<string> treatmentLines = wrapText(it->treatment, 50);
        string treatmentDisplay;
        for (const auto& line : treatmentLines) {
            if (!treatmentDisplay.empty()) treatmentDisplay += "\n";
            treatmentDisplay += line;
        }

        printTableRow({ "Назначенное лечение", treatmentDisplay }, treatmentWidths);
        printTableFooter(treatmentWidths);
    }
    else {
        setColor(LIGHT_RED);
        printCentered("Прием с указанным ID не найден!");
        setColor(WHITE);
    }

    waitForEnter();
}

int main() {

    // Настройки консоли
    system("mode con cols=140 lines=50");
    consoleWidth = 140;

    // Настройки кодировки
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    // Настройки шрифта
    setConsoleSize();

    // Красивое приветствие
    showLoadingAnimation("Загружаем систему ветеринарной клиники");
    Sleep(500);

    // Загрузка данных
    loadData();

    // Главное меню
    mainMenu();

    // Сохранение данных перед выходом
    saveData();

    return 0;
}