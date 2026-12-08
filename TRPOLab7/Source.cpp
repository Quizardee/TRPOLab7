#ifdef _WIN32
#define NOMIMAX
#endif
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include<windows.h>

using namespace std;

// Класс Автомобиль
class Car {
public:
    string brand;
    string licensePlate;
    double pricePerDay;
    bool isAvailable;

    Car(string b, string lp, double price) : brand(b), licensePlate(lp), pricePerDay(price), isAvailable(true) {}
};

// Класс Клиент
class Client {
public:
    string fullName;
    string passportData;
};

// Класс Заказ
class Order {
public:
    Client client;
    Car* car; // Указатель на автомобиль, чтобы менять его статус
    int days;
    string status;
    double repairBill;

    Order(Client c, Car* cr, int d) : client(c), car(cr), days(d), status("Ожидает оплаты"), repairBill(0.0) {
        car->isAvailable = false; // Машина становится занятой при создании заказа
    }

    double getTotalPrice() const {
        return days * car->pricePerDay;
    }
};

// Глобальные списки (в реальном проекте лучше использовать класс-менеджер)
vector<Car> cars;
vector<Order> orders;

// Вспомогательная функция для очистки буфера ввода
void clearInput() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

// 1. Создание заказа (Клиент)
void createOrder() {
    cout << "\n--- Доступные автомобили ---\n";
    vector<int> availableCarIndices;

    for (size_t i = 0; i < cars.size(); ++i) {
        if (cars[i].isAvailable) {
            cout << availableCarIndices.size() + 1 << ". " << cars[i].brand
                << " (" << cars[i].licensePlate << ") - " << cars[i].pricePerDay << " руб/сутки\n";
            availableCarIndices.push_back(i);
        }
    }

    if (availableCarIndices.empty()) {
        cout << "Нет доступных автомобилей.\n";
        return;
    }

    cout << "Выберите номер автомобиля: ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice >(int)availableCarIndices.size()) {
        cout << "Неверный выбор.\n";
        clearInput();
        return;
    }
    clearInput(); // Очистка после ввода числа

    Car* selectedCar = &cars[availableCarIndices[choice - 1]];

    Client newClient;
    cout << "Введите ФИО клиента: ";
    getline(cin, newClient.fullName);
    cout << "Введите паспортные данные: ";
    getline(cin, newClient.passportData);

    int days = 0;
    bool correctInput = false;
    do {
        cout << "Введите срок аренды (в днях): ";
        string tmpStr;
        getline(cin, tmpStr);
        try {
            days = stoi(tmpStr);
            if (days > 0) correctInput = true;
            else cout << "Ошибка ввода! Введите положительное число.\n";
        }
        catch (...) {
            cout << "Ошибка ввода! Введите целое число.\n";
            correctInput = false;
        }
    } while (!correctInput);

    orders.push_back(Order(newClient, selectedCar, days));
    cout << "Заказ создан! Сумма к оплате: " << orders.back().getTotalPrice() << " руб.\n";
}

// 2. Оплата заказа (Клиент)
void payOrder() {
    vector<int> pendingIndices;
    cout << "\n--- Заказы, ожидающие оплаты ---\n";

    for (size_t i = 0; i < orders.size(); ++i) {
        if (orders[i].status == "Ожидает оплаты") {
            cout << pendingIndices.size() + 1 << ". " << orders[i].client.fullName
                << " - " << orders[i].car->brand << " - " << orders[i].getTotalPrice() << " руб.\n";
            pendingIndices.push_back(i);
        }
    }

    if (pendingIndices.empty()) {
        cout << "Нет заказов, ожидающих оплаты.\n";
        return;
    }

    cout << "Выберите номер заказа для оплаты: ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice >(int)pendingIndices.size()) {
        cout << "Неверный выбор.\n";
        clearInput();
        return;
    }
    clearInput();

    orders[pendingIndices[choice - 1]].status = "Оплачен";
    cout << "Заказ успешно оплачен!\n";
}

// 3. Отклонение заявки (Администратор)
void rejectOrder() {
    vector<int> pendingIndices;
    cout << "\n--- Активные заявки ---\n";

    for (size_t i = 0; i < orders.size(); ++i) {
        if (orders[i].status == "Ожидает оплаты") {
            cout << pendingIndices.size() + 1 << ". " << orders[i].client.fullName
                << " - " << orders[i].car->brand << "\n";
            pendingIndices.push_back(i);
        }
    }

    if (pendingIndices.empty()) {
        cout << "Нет активных заявок.\n";
        return;
    }

    cout << "Выберите номер заявки для отклонения: ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice >(int)pendingIndices.size()) {
        cout << "Неверный выбор.\n";
        clearInput();
        return;
    }
    clearInput();

    cout << "Укажите причину отказа: ";
    string reason;
    getline(cin, reason);

    Order& order = orders[pendingIndices[choice - 1]];
    order.status = "Отклонен";
    order.car->isAvailable = true; // Освобождаем машину
    cout << "Заявка отклонена. Причина: " << reason << "\n";
}

// 4. Регистрация возврата (Администратор)
void registerReturn() {
    vector<int> activeIndices;
    cout << "\n--- Оплаченные заказы (на руках у клиентов) ---\n";

    for (size_t i = 0; i < orders.size(); ++i) {
        if (orders[i].status == "Оплачен") {
            cout << activeIndices.size() + 1 << ". " << orders[i].client.fullName
                << " - " << orders[i].car->brand << "\n";
            activeIndices.push_back(i);
        }
    }

    if (activeIndices.empty()) {
        cout << "Нет оплаченных заказов для возврата.\n";
        return;
    }

    cout << "Выберите номер возвращаемого заказа: ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice >(int)activeIndices.size()) {
        cout << "Неверный выбор.\n";
        clearInput();
        return;
    }
    clearInput();

    Order& order = orders[activeIndices[choice - 1]];

    cout << "Есть ли повреждения? (1 - Да, 0 - Нет): ";
    int hasDamage;
    cin >> hasDamage;

    if (hasDamage == 1) {
        double repairCost = 0;
        bool correctInput = false;
        do {
            cout << "Введите стоимость ремонта: ";
            string tmpStr;
            clearInput(); // Очищаем перед getline
            getline(cin, tmpStr);
            try {
                repairCost = stod(tmpStr);
                if (repairCost >= 0) correctInput = true;
                else cout << "Ошибка, введите положительное число.\n";
            }
            catch (...) {
                cout << "Ошибка, введите число.\n";
                correctInput = false;
            }
        } while (!correctInput);

        order.repairBill = repairCost;
        order.status = "На ремонте";
        cout << "Автомобиль принят с повреждениями. Выставлен счет на ремонт: " << repairCost << " руб.\n";
    }
    else {
        order.status = "Возвращен";
        order.car->isAvailable = true; // Машина снова доступна
        cout << "Автомобиль возвращен без повреждений и доступен для новых заказов.\n";
    }
    clearInput();
}

// 5. Просмотр всех заказов
void showOrders() {
    cout << "\n--- Ведомость заказов ---\n";
    if (orders.empty()) {
        cout << "Заказов нет.\n";
        return;
    }
    for (const auto& order : orders) {
        cout << "Клиент: " << order.client.fullName << " | Паспорт: " << order.client.passportData << "\n";
        cout << "Авто: " << order.car->brand << " (" << order.car->licensePlate << ") | Срок: " << order.days
            << " дн. | Сумма: " << order.getTotalPrice() << " руб.\n";
        cout << "Статус: " << order.status;
        if (order.repairBill > 0) {
            cout << " | Счет за ремонт: " << order.repairBill << " руб.";
        }
        cout << "\n--------------------------------------------------\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    // Установка русской локали для корректного отображения кириллицы в консоли
    SetConsoleOutputCP(CP_UTF8);

    // Инициализация автопарка
    cars.push_back(Car("Toyota Camry", "A123BC", 3000));
    cars.push_back(Car("Kia Rio", "B456DE", 1500));
    cars.push_back(Car("Ford Focus", "C789FG", 2000));

    int selectItem = -1;
    while (selectItem != 0) {
        cout << "\n=== Система Проката Автомобилей ===\n";
        cout << "1 - Клиент: Создать заказ\n";
        cout << "2 - Клиент: Оплатить заказ\n";
        cout << "3 - Администратор: Отклонить заявку\n";
        cout << "4 - Администратор: Регистрация возврата/ремонта\n";
        cout << "5 - Показать все заказы\n";
        cout << "0 - Выход\n";
        cout << "> ";

        if (!(cin >> selectItem)) {
            cout << "Ошибка ввода! Введите число.\n";
            clearInput();
            continue;
        }
        clearInput(); // Очищаем буфер после ввода числа

        switch (selectItem) {
        case 1: createOrder(); break;
        case 2: payOrder(); break;
        case 3: rejectOrder(); break;
        case 4: registerReturn(); break;
        case 5: showOrders(); break;
        case 0: cout << "Выход из программы...\n"; break;
        default: cout << "Неверный пункт меню.\n"; break;
        }

        if (selectItem != 0) {
            cout << "\nНажмите \"Ввод\" для продолжения...";
            cin.get(); // Ожидание нажатия Enter
        }
    }

    return 0;
}