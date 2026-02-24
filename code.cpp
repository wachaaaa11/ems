#include <iostream>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;


class person
{
public:
    virtual void setName(string& name) = 0;
    virtual string getName() const = 0;
    virtual void setSurname(string& surname) = 0;
    virtual string getSurname() const = 0;
    virtual void setPatronymic(string& patronymic) = 0;
    virtual string getPatronymic() const = 0;
    virtual void setSalary(float& salary) = 0;
    virtual float getSalary() const = 0;
    virtual void displayInfo() const = 0;
    virtual ~person() {}
};


class director : public person
{
private:
    string name;
    string surname;
    string patronymic;
    float salary;
    vector<pair<string, float>> subordinates;

public:
    director(const string& name, const string& surname, const string& patronymic, float salary, const vector<pair<string, float>>& subs = {})
        : name(name), surname(surname), patronymic(patronymic), salary(salary), subordinates(subs) {}
    void displayInfo() const override {
        cout << "Директор: " << name << " " << patronymic << " " << surname << ", Зарплата: " << salary << " руб." << endl;
    }

    // Методы для добавления и увольнения сотрудников
    void hireEmployee(const string& fullName, float employeeSalary) {
        subordinates.push_back({ fullName, employeeSalary });
    }
    vector<pair<string, float>> getSubordinates() const {
        return subordinates;
    }


    void fireEmployee(const string& fullName) {
        subordinates.erase(remove_if(subordinates.begin(), subordinates.end(),
            [&fullName](const pair<string, float>& employee) {
                return employee.first == fullName;
            }), subordinates.end());
    }

    // Вывод списка сотрудников
    void displaySubordinates() const {
        cout << "Подчиненные директора " << name << " " << patronymic << " " << surname << ":" << endl;
        for (const auto& employee : subordinates) {
            cout << employee.first << ", Зарплата: " << employee.second << " руб." << endl;
        }
    }

    // Реализация виртуальных методов
    string getName() const override { return name; }
    string getSurname() const override { return surname; }
    string getPatronymic() const override { return patronymic; }
    float getSalary() const override { return salary; }
    void setName(string& newName) override {
        if (newName.empty()) {
            throw invalid_argument("Имя не может быть пустым.");
        }
        name = newName;
    }
    void setSurname(string& newSurname) override {
        if (newSurname.empty()) {
            throw invalid_argument("Фамилия не может быть пустой.");
        }
        surname = newSurname;
    }
    void setPatronymic(string& newPatronymic) override {
        if (newPatronymic.empty()) {
            throw invalid_argument("Отчество не может быть пустым.");
        }
        patronymic = newPatronymic;
    }
    void setSalary(float& newSalary) override{
        if (newSalary < 0) {
            throw invalid_argument("Зарплата не может быть отрицательной.");
        }
        salary = newSalary;
    }
};

class accountant : public person
{
private:
    string name;
    string surname;
    string patronymic;
    float salary;
    float rate;

public:
    accountant(const string& name, const string& surname, const string& patronymic, float salary, float rate)
        : name(name), surname(surname), patronymic(patronymic), salary(salary), rate(rate) {}

    void displayInfo() const override {
        cout << "Бухгалтер: " << name << " " << patronymic << " " << surname << ", Зарплата: " << salary << " руб., Ставка: " << rate << endl;
    }
    float calculateSalary(float baseSalary) const {
        return baseSalary * rate;
    }

    string getName() const override { return name; }
    string getSurname() const override { return surname; }
    string getPatronymic() const override { return patronymic; }
    float getSalary() const override { return salary; }
    void setName(string& newName) override {
        if (newName.empty()) {
            throw invalid_argument("Имя не может быть пустым.");
        }
        name = newName;
    }
    void setSurname(string& newSurname) override {
        if (newSurname.empty()) {
            throw invalid_argument("Фамилия не может быть пустой.");
        }
        surname = newSurname;
    }
    void setPatronymic(string& newPatronymic) override {
        if (newPatronymic.empty()) {
            throw invalid_argument("Отчество не может быть пустым.");
        }
        patronymic = newPatronymic;
    }
    void setSalary(float& newSalary) override {
        if (newSalary < 0) {
            throw invalid_argument("Зарплата не может быть отрицательной.");
        }
        salary = newSalary;
    }
};

class sysadmin : public person
{
private:
    string name;
    string surname;
    string patronymic;
    float salary;
    vector<string> equipmentList;

public:
    sysadmin(const string& name, const string& surname, const string& patronymic, float salary, const vector<string>& equipment)
        : name(name), surname(surname), patronymic(patronymic), salary(salary), equipmentList(equipment) {}

        void displayInfo() const override {
            cout << "Системный администратор: " << name << " " << patronymic << " " << surname << ", Зарплата: " << salary << " руб." << endl;
            cout << "Список оборудования: " << endl;
            for (const auto& eq : equipmentList) {
                cout << " - " << eq << endl;
            }
        }
        void setEquipment(const vector<string>& newEquipment) {
            equipmentList = newEquipment;
        }
        void displayDirectorSubordinates(const director& dir) const {
            cout << "Подчиненные директора " << dir.getName() << " " << dir.getPatronymic() << " " << dir.getSurname() << ":" << endl;

            // Заголовок таблицы
            cout << left << setw(30) << "Имя сотрудника" << setw(15) << "Зарплата (руб)" << endl;
            cout << string(45, '-') << endl; // Разделитель

            // Вывод сотрудников
            for (const auto& subordinate : dir.getSubordinates()) {
                cout << left << setw(30) << subordinate.first << setw(15) << subordinate.second << endl;
            }
        }
        vector<string> getEquipment() const {
            return equipmentList;
        }
        string getName() const override { return name; }
        string getSurname() const override { return surname; }
        string getPatronymic() const override { return patronymic; }
        float getSalary() const override { return salary; }
        void setName(string& newName) override {
            if (newName.empty()) {
                throw invalid_argument("Имя не может быть пустым.");
            }
            name = newName;
        }
        void setSurname(string& newSurname) override {
            if (newSurname.empty()) {
                throw invalid_argument("Фамилия не может быть пустой.");
            }
            surname = newSurname;
        }
        void setPatronymic(string& newPatronymic) override {
            if (newPatronymic.empty()) {
                throw invalid_argument("Отчество не может быть пустым.");
            }
            patronymic = newPatronymic;
        }
        void setSalary(float& newSalary)override {
            if (newSalary < 0) {
                throw invalid_argument("Зарплата не может быть отрицательной.");
            }
            salary = newSalary;
        }
};

class programmer : public person
{
public:
    // Перечисление уровня программиста
    enum class Level { junior, middle, senior, lead };

private:
    string name;
    string surname;
    string patronymic;
    float salary;
    Level level;
    vector<string> technologies;

public:
    programmer(const string& name, const string& surname, const string& patronymic, float salary, Level lvl, const vector<string>& tech)
        : name(name), surname(surname), patronymic(patronymic), salary(salary), level(lvl), technologies(tech) {}

    string getName() const override { return name; }
    string getSurname() const override { return surname; }
    string getPatronymic() const override { return patronymic; }
    float getSalary() const override { return salary; }
    void setName(string& newName) override {
        if (newName.empty()) {
            throw invalid_argument("Имя не может быть пустым.");
        }
        name = newName;
    }
    void setSurname(string& newSurname) override {
        if (newSurname.empty()) {
            throw invalid_argument("Фамилия не может быть пустой.");
        }
        surname = newSurname;
    }
    void setPatronymic(string& newPatronymic) override {
        if (newPatronymic.empty()) {
            throw invalid_argument("Отчество не может быть пустым.");
        }
        patronymic = newPatronymic;
    }
    void setSalary(float& newSalary) override {
        if (newSalary < 0) {
            throw invalid_argument("Зарплата не может быть отрицательной.");
        }
        salary = newSalary;
    }

    // Преобразование уровня в строку
    string levelToString(Level lvl) const {
        switch (lvl) {
        case Level::junior: return "junior";
        case Level::middle: return "middle";
        case Level::senior: return "senior";
        case Level::lead: return "lead";
        default: return "unknown";
        }
    }

    // Статический метод для преобразования строки в Level
    static Level stringToLevel(const string& levelStr) {
        if (levelStr == "junior") return Level::junior;
        if (levelStr == "middle") return Level::middle;
        if (levelStr == "senior") return Level::senior;
        if (levelStr == "lead") return Level::lead;
    }

    void displayInfo() const override {
        cout << "Программист: " << name << " " << patronymic << " " << surname << ", Зарплата: " << salary << " руб., Уровень: " << levelToString(level) << endl;
        cout << "Технологии: ";
        for (const auto& tech : technologies) {
            cout << tech << " ";
        }
        cout << endl;
    }
};


class secretary : public person
{
private:
    string name;
    string surname;
    string patronymic;
    float salary;
public:
    secretary(const string& name, const string& surname, const string& patronymic, float salary)
        : name(name), surname(surname), patronymic(patronymic), salary(salary) {}

    void displayInfo() const override {
        cout << "Секретарь: " << name << " " << patronymic << " " << surname << ", Зарплата: " << salary << " руб." << endl;
    }
    void displayDirectorSubordinates(const director& dir) const {
        dir.displaySubordinates();
    }

    // Метод вывода списка оборудования
    void displayAdminEquipment(const sysadmin& admin) const {
        admin.displayInfo();  // Выводит оборудование
    }

    // Вывод программистов
    void displayProgrammers(const vector<programmer>& programmers) const {
        cout << "Список программистов: " << endl;
        for (const auto& prog : programmers) {
            prog.displayInfo();
        }
    }
    string getName() const override { return name; }
    string getSurname() const override { return surname; }
    string getPatronymic() const override { return patronymic; }
    float getSalary() const override { return salary; }
    void setName(string& newName) override {
        if (newName.empty()) {
            throw invalid_argument("Имя не может быть пустым.");
        }
        name = newName;
    }
    void setSurname(string& newSurname) override {
        if (newSurname.empty()) {
            throw invalid_argument("Фамилия не может быть пустой.");
        }
        surname = newSurname;
    }
    void setPatronymic(string& newPatronymic) override {
        if (newPatronymic.empty()) {
            throw invalid_argument("Отчество не может быть пустым.");
        }
        patronymic = newPatronymic;
    }
    void setSalary(float& newSalary) override {
        if (newSalary < 0) {
            throw invalid_argument("Зарплата не может быть отрицательной.");
        }
        salary = newSalary;
    }
};

// Функция чтения данных из файла и создания объектов
void readDataFromFile(const string& filename, vector<person*>& staff, director*& dir) {
    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }
    vector<pair<string, float>> subs;  // Массив для подчинённых директора
    string type;
    try {
        while (inFile >> type) {
            if (type == "accountant") {
                string name, surname, patronymic;
                float salary, rate;
                inFile >> name >> surname >> patronymic >> salary >> rate;
                string fullName = surname + " " + name + " " + patronymic;
                subs.push_back(make_pair(fullName, salary));  // Добавляем подчинённого в вектор subs
                staff.push_back(new accountant(name, surname, patronymic, salary, rate));
            }
            else if (type == "sysadmin") {
                string name, surname, patronymic;
                float salary;
                int equipmentCount;
                inFile >> name >> surname >> patronymic >> salary >> equipmentCount;
                string fullName = surname + " " + name + " " + patronymic;
                subs.push_back(make_pair(fullName, salary));  // Добавляем подчинённого в вектор subs
                vector<string> equipment(equipmentCount);
                for (int i = 0; i < equipmentCount; ++i) {
                    inFile >> equipment[i];
                }
                staff.push_back(new sysadmin(name, surname, patronymic, salary, equipment));
            }
            else if (type == "programmer") {
                string name, surname, patronymic;
                float salary;
                string levelStr;
                int techCount;
                inFile >> name >> surname >> patronymic >> salary >> levelStr >> techCount;
                string fullName = surname + " " + name + " " + patronymic;
                subs.push_back(make_pair(fullName, salary));  // Добавляем подчинённого в вектор subs

                programmer::Level level = programmer::stringToLevel(levelStr);
                vector<string> technologies(techCount);
                for (int i = 0; i < techCount; ++i) {
                    inFile >> technologies[i];
                }
                staff.push_back(new programmer(name, surname, patronymic, salary, level, technologies));
            }
            else if (type == "secretary") {
                string name, surname, patronymic;
                float salary;
                inFile >> name >> surname >> patronymic >> salary;
                string fullName = surname + " " + name + " " + patronymic;
                subs.push_back(make_pair(fullName, salary));  // Добавляем подчинённого в вектор subs
                staff.push_back(new secretary(name, surname, patronymic, salary));
            }
            else if (type == "director") {
                string name, surname, patronymic;
                float salary;
                inFile >> name >> surname >> patronymic >> salary;
                // Теперь создаём директора с его подчинёнными
                dir = new director(name, surname, patronymic, salary, subs);
                staff.push_back(dir);
            }
        }
    }
    catch (const runtime_error& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void menu(vector<person*>& staff) {
    while (true) {
        system("cls"); // Очистка экрана перед каждым циклом

                // Вывод меню
                cout << "Меню:" << endl;
                cout << "1. Показать всех сотрудников" << endl;
                cout << "2. Изменить информацию о сотруднике" << endl;
                cout << "3. Добавить нового сотрудника" << endl;
                cout << "4. Удалить сотрудника" << endl;
                cout << "5. Выход" << endl;
                cout << "Введите номер действия: ";

                int choice;
                cin >> choice;

                switch (choice) {
                case 1: {
                    // Показать всех сотрудников
                    for (const auto& p : staff) {
                        p->displayInfo();
                        cout << endl;
                    }
                    director* dir = nullptr;
                    secretary* sec = nullptr;

                    // Ищем директора и секретаря
                    for (person* p : staff) {
                        if (director* d = dynamic_cast<director*>(p)) {
                            dir = d; // Найден директор
                        }
                        else if (secretary* s = dynamic_cast<secretary*>(p)) {
                            sec = s; // Найден секретарь
                        }
                    }

                    // Проверяем, найдены ли директор и секретарь
                    if (dir && sec) {
                        // Выводим таблицу подчинённых директора через секретаря
                        cout << "\nТаблица подчинённых директора:\n";
                        sec->displayDirectorSubordinates(*dir);  // Вызов метода секретаря для вывода подчинённых
                    }
                    else {
                        cerr << "Директор или секретарь не найдены!" << endl;
                    }


                    system("pause"); // Пауза для просмотра информации
                    break;
                }
                case 2: {
                    // Изменить информацию о сотруднике
                    string name, surname, patronymic;
                    int i = 0, t;

                    // Выводим список сотрудников
                    for (const auto& p : staff) {
                        cout << "(" << ++i << ") " << p->getName() << " " << p->getSurname() << " " << p->getPatronymic() << endl;
                    }

                    // Метка для повторного запроса выбора
                l:
                    i = 0;
                    t = 0;

                    cout << "Выберите сотрудника для изменения: ";

                    // Проверяем ввод на корректность
                    cin >> t;
                    if (!cin || t <= 0 || t > staff.size()) {  // Проверка на корректный ввод и диапазон
                        cout << "Ошибка выбора! Пожалуйста, введите корректный номер." << endl << endl;

                        // Очищаем поток и сбрасываем его состояние
                        cin.clear();  // Сброс состояния потока
                        cin.ignore(10000, '\n');  // Очистка буфера ввода
                        goto l;  // Переход к повторному запросу
                    }

                    // Находим выбранного сотрудника
                    for (const auto& p : staff) {
                        i++;
                        if (t == i) {
                            name = p->getName();
                            surname = p->getSurname();
                            patronymic = p->getPatronymic();
                        }
                    }

                    bool found = false;
                    for (auto& p : staff) {
                        if (p->getName() == name && surname == p->getSurname() && patronymic == p->getPatronymic()) {
                            found = true;
                            string newName, newSurname, newPatronymic;
                            float newSalary;

                            try {
                                cout << "Введите новое имя: ";
                                cin >> newName;
                                p->setName(newName);  // Проверка имени
                            }
                            catch (const invalid_argument& e) {
                                cout << "Ошибка при вводе имени: " << e.what() << endl;
                                continue;  // Пропускаем остальные изменения, если ошибка в имени
                            }

                            try {
                                cout << "Введите новую фамилию: ";
                                cin >> newSurname;
                                p->setSurname(newSurname);  // Проверка фамилии
                            }
                            catch (const invalid_argument& e) {
                                cout << "Ошибка при вводе фамилии: " << e.what() << endl;
                                continue;  // Пропускаем остальные изменения, если ошибка в фамилии
                            }

                            try {
                                cout << "Введите новое отчество: ";
                                cin >> newPatronymic;
                                p->setPatronymic(newPatronymic);  // Проверка отчества
                            }
                            catch (const invalid_argument& e) {
                                cout << "Ошибка при вводе отчества: " << e.what() << endl;
                                continue;  // Пропускаем остальные изменения, если ошибка в отчестве
                            }

                            try {
                                cout << "Введите новую зарплату: ";
                                while (true) {
                                    cin >> newSalary;
                                    if (cin.fail()||newSalary>1000000 || newSalary < 10000) {
                                        cin.clear();
                                        cin.ignore(10000, '\n');
                                        cout << "Ошибка ввода! Введите корректную зарплату: ";
                                    }
                                    else {
                                        break;
                                    }
                                }
                                p->setSalary(newSalary);  // Проверка зарплаты
                            }
                            catch (const invalid_argument& e) {
                                cout << "Ошибка при вводе зарплаты: " << e.what() << endl;
                                continue;  // Пропускаем изменения, если ошибка в зарплате
                            }

                            cout << "Данные успешно изменены." << endl;
                        }
                    }

                    if (!found) {
                        cout << "Сотрудник с таким именем не найден." << endl;
                    }

                    system("pause");
                    break;
                }
                case 3: {
                    vector<pair<string, float>> subs;
                    // Добавить нового сотрудника
                    m:
                    string type;
                    cout << "Введите тип сотрудника (director/accountant/sysadmin/programmer/secretary): ";
                    cin >> type;
                    if (type != "director" && type != "accountant" && type != "sysadmin" && type != "programmer" && type != "secretary") {
                        cout << "Неверный тип сотрудника." << endl;
                        goto m;
                    }
                    string name, surname, patronymic;
                    float salary;

                    try {
                        cout << "Введите имя: ";
                        cin >> name;
                        if (name.empty()) throw invalid_argument("Имя не может быть пустым.");
                    }
                    catch (const invalid_argument& e) {
                        cout << "Ошибка: " << e.what() << endl;
                        return;
                    }

                    try {
                        cout << "Введите фамилию: ";
                        cin >> surname;
                        if (surname.empty()) throw invalid_argument("Фамилия не может быть пустой.");
                    }
                    catch (const invalid_argument& e) {
                        cout << "Ошибка: " << e.what() << endl;
                        return;
                    }

                    try {
                        cout << "Введите отчество: ";
                        cin >> patronymic;
                        if (patronymic.empty()) throw invalid_argument("Отчество не может быть пустым.");
                    }
                    catch (const invalid_argument& e) {
                        cout << "Ошибка: " << e.what() << endl;
                        return;
                    }

                    try {
                        cout << "Введите зарплату: ";
                        while (true) {
                            cin >> salary;
                            if (cin.fail()||salary>1000000||salary<10000) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                cout << "Ошибка ввода! Введите корректную зарплату: ";
                            }
                            else {
                                break;
                            }
                        }
                    }
                    catch (const invalid_argument& e) {
                        cout << "Ошибка: " << e.what() << endl;
                        return;
                    }

                    // Добавление сотрудника по типу
                    if (type == "director") {
                        staff.push_back(new director(name, surname, patronymic, salary, subs));
                        cout << "Сотрудник добавлен успешно." << endl;
                    }
                    else if (type == "accountant") {
                        float rate;
                        cout << "Введите ставку: ";
                        cin >> rate;
                        string fullName = surname + " " + name + " " + patronymic;
                        subs.push_back(make_pair(fullName, salary));
                        staff.push_back(new accountant(name, surname, patronymic, salary, rate));
                        cout << "Сотрудник добавлен успешно." << endl;
                    }
                    else if (type == "sysadmin") {
                        int equipmentCount;
                        cout << "Введите количество единиц оборудования: ";
                        cin >> equipmentCount;
                        string fullName = surname + " " + name + " " + patronymic;
                        subs.push_back(make_pair(fullName, salary));
                        vector<string> equipment(equipmentCount);
                        cout << "Введите список оборудования: ";
                        for (int i = 0; i < equipmentCount; ++i) {
                            cin >> equipment[i];
                        }
                        staff.push_back(new sysadmin(name, surname, patronymic, salary, equipment));
                        cout << "Сотрудник добавлен успешно." << endl;
                    }
                    else if (type == "programmer") {
                        string levelStr;
                        int techCount;
                        cout << "Введите уровень программиста (junior/middle/senior/lead): ";
                        cin >> levelStr;
                        programmer::Level level = programmer::stringToLevel(levelStr);

                        cout << "Введите количество технологий: ";
                        cin >> techCount;
                        string fullName = surname + " " + name + " " + patronymic;
                        subs.push_back(make_pair(fullName, salary));
                        vector<string> technologies(techCount);
                        cout << "Введите список технологий: ";
                        for (int i = 0; i < techCount; ++i) {
                            cin >> technologies[i];
                        }
                        staff.push_back(new programmer(name, surname, patronymic, salary, level, technologies));
                        cout << "Сотрудник добавлен успешно." << endl;
                    }
                    else if (type == "secretary") {
                        string fullName = surname + " " + name + " " + patronymic;
                        subs.push_back(make_pair(fullName, salary));
                        staff.push_back(new secretary(name, surname, patronymic, salary));
                        cout << "Сотрудник добавлен успешно." << endl;
                    }
                    system("pause");
                    break;
                }

                case 4: {
                    // Удалить сотрудника
                    int i = 0, t;
                    string name, surname, patronymic;

                    // Выводим список сотрудников
                    for (const auto& p : staff) {
                        cout << "(" << ++i << ") " << p->getName() << " " << p->getSurname() << " " << p->getPatronymic() << endl;
                    }

                    // Метка для повторного запроса выбора
                v:
                    i = 0;
                    t = 0;

                    cout << "Выберите сотрудника для удаления: ";

                    // Проверяем ввод на корректность
                    cin >> t;
                    if (!cin || t <= 0 || t > staff.size()) {  // Проверка на корректный ввод и диапазон
                        cout << "Ошибка выбора! Пожалуйста, введите корректный номер." << endl << endl;

                        // Очищаем поток и сбрасываем его состояние
                        cin.clear();  // Сброс состояния потока
                        cin.ignore(10000, '\n');  // Очистка буфера ввода
                        goto v;  // Переход к повторному запросу
                    }

                    // Удаляем сотрудника по индексу
                    if (t > 0 && t <= staff.size()) {
                        delete staff[t - 1];  // Удаляем объект из памяти
                        staff.erase(staff.begin() + (t - 1));  // Удаляем указатель из вектора
                        cout << "Сотрудник удалён." << endl;
                    }

                    system("pause");
                    break;
                }
                case 5:
                    // Выход из программы
                    for (auto& p : staff) {
                        delete p;
                    }
                    staff.clear();
                    cout << "Выход из программы..." << endl;
                    return; // Прерываем бесконечный цикл и выходим
                default:
                    cout << "Неверный ввод, попробуйте снова." << endl;
                    system("pause");
                }
    }
}
int main() {
    setlocale(LC_ALL, "RUSSIAN");
    vector<person*> staff;
    director* dir = nullptr;
    readDataFromFile("yourpath/data.txt", staff,dir);
    menu(staff);
    return 0;
}


