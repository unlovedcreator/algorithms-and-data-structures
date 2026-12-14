# Лабораторная работа №17: Реализация мини-проекта с использованием алгоритмов и структур данных  
**Вариант:** 12  
**Технология:** C++  

## Содержание  
- [Лабораторная работа №17: Реализация мини-проекта с использованием алгоритмов и структур данных](#лабораторная-работа-17-реализация-мини-проекта-с-использованием-алгоритмов-и-структур-данных)
	- [Содержание](#содержание)
	- [Цели работы](#цели-работы)
	- [Теоретическая часть](#теоретическая-часть)
	- [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
		- [Результат работы](#результат-работы)
	- [Ответы на вопросы](#ответы-на-вопросы)
	- [Вывод](#вывод)

## Цели работы  
1. Завершить разработку ранее начатого проекта.  
2. Реализовать методы, использующие изученные алгоритмы и структуры данных.  
3. Освоить сериализацию (сохранение и загрузку данных в файл).  
4. Освоить механизм обработки исключительных ситуаций (try-catch-throw).  
5. Создать пользовательский интерфейс (меню) для взаимодействия с системой.  
6. Защитить разработанный проект.  

## Теоретическая часть  
**Сериализация** - это процесс преобразования состояния объекта в форму, пригодную для сохранения (в файл) или передачи (по сети). Обратный процесс называется десериализацией.  

**Исключение (exception)** - это событие, которое нарушает нормальный ход выполнения программы. Механизм исключений позволяет отделить код обработки ошибок от основного кода программы.  


## Выполнение индивидуального задания  
В рамках индивидуального задания необходимо создать мини-проект со следующими требованиями: иерархия классов (базовый абстрактный класс + минимум 2 производных); виртуальные методы (переопределение методов в производных классах);  контейнер STL (хранение объектов в std::vector или std::map); сортировка (сортировка коллекции по разным критериям; поиск (поиск по разным критериям); сериализация (сохранение/загрузка в текстовый файл); исключения (обработка ошибок с помощью try-catch throw); меню (консольное меню с выбором действий). Тема для моего проекта - еда; типы объектов - фрукт, овощ, мясо; критерии сортировки - калории, цена, вес); критерии поиска - название, тип.  

Весь код проекта представлен в файлах папки Project.

Код для файла реализации (main.cpp)
``` cpp
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include "FoodStorage.h"
#include "Fruit.h"
#include "Meat.h"
#include "Parse.h"
#include "Vegetable.h"

// Ввод закрыт (Ctrl+D / Ctrl+Z): без этого меню зациклилось бы
struct InputClosed {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputClosed();
    }
    return line;
}

double readNumber(const std::string& prompt) {
    return parseNumber(readLine(prompt));
}

void showMenu() {
    std::cout << "\n===== FOOD MANAGER =====\n"
              << "1. Add fruit\n"
              << "2. Add vegetable\n"
              << "3. Add meat\n"
              << "4. Show all\n"
              << "5. Remove by number\n"
              << "6. Sort by calories\n"
              << "7. Sort by price\n"
              << "8. Sort by weight\n"
              << "9. Search by name\n"
              << "10. Search by type\n"
              << "11. Save to file\n"
              << "12. Load from file\n"
              << "0. Exit\n";
}

void addFood(FoodStorage& storage, const std::string& choice) {
    const std::string name = readLine("Name: ");
    const double calories = readNumber("Calories per 100 g: ");
    const double price = readNumber("Price: ");
    const double weight = readNumber("Weight (g): ");

    if (choice == "1") {
        const double vitaminC = readNumber("Vitamin C per 100 g (mg): ");
        storage.add(std::make_unique<Fruit>(name, calories, price, weight, vitaminC));
    }
    else if (choice == "2") {
        const std::string season = readLine("Season: ");
        storage.add(std::make_unique<Vegetable>(name, calories, price, weight, season));
    }
    else {
        const std::string animal = readLine("Animal: ");
        storage.add(std::make_unique<Meat>(name, calories, price, weight, animal));
    }
    std::cout << "Item added\n";
}

void sortAndShow(FoodStorage& storage, SortKey key) {
    storage.sortBy(key);
    storage.showAll();
}

int main() {
    const std::string filename = "food.txt";
    FoodStorage storage;
    std::cout << std::setprecision(10);

    try {
        while (true) {
            showMenu();
            const std::string choice = readLine("Your choice: ");

            try {
                if (choice == "0") {
                    break;
                }
                else if (choice == "1" || choice == "2" || choice == "3") {
                    addFood(storage, choice);
                }
                else if (choice == "4") {
                    storage.showAll();
                }
                else if (choice == "5") {
                    if (storage.isEmpty()) {
                        std::cout << "The storage is empty\n";
                        continue;
                    }
                    const double number = readNumber("Item number: ");
                    if (!(number >= 1 && number <= storage.size())
                        || number != static_cast<std::size_t>(number)) {
                        throw std::out_of_range("No item with this number");
                    }
                    storage.remove(static_cast<std::size_t>(number));
                    std::cout << "Item removed\n";
                }
                else if (choice == "6") {
                    sortAndShow(storage, SortKey::Calories);
                }
                else if (choice == "7") {
                    sortAndShow(storage, SortKey::Price);
                }
                else if (choice == "8") {
                    sortAndShow(storage, SortKey::Weight);
                }
                else if (choice == "9") {
                    storage.findByName(readLine("Name: "));
                }
                else if (choice == "10") {
                    storage.findByType(readLine("Type (Fruit/Vegetable/Meat): "));
                }
                else if (choice == "11") {
                    storage.saveToFile(filename);
                    std::cout << "Saved to " << filename << "\n";
                }
                else if (choice == "12") {
                    storage.loadFromFile(filename);
                    std::cout << "Loaded items: " << storage.size() << "\n";
                }
                else {
                    std::cout << "Invalid choice, try again\n";
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
            }
        }
    }
    catch (const InputClosed&) {
        std::cout << "\n";
    }

    std::cout << "Goodbye!\n";
    return 0;
}
```  

___  
### Результат работы
![Результат работы программы](result1.png)  
*Результат работы программы*  
___   
![Результат работы программы](result2.png)  
*Результат работы программы*  
___  
![Результат работы программы](result3.png)  
*Результат работы программы*  
___  
![Результат работы программы](result4.png)  
*Результат работы программы*  
___  
![Результат работы программы](result5.png)  
*Результат работы программы*  
___  

## Ответы на вопросы  
1. Что такое сериализация? Для чего она нужна?  
Сериализация - это преобразование объекта в последовательность символов или байтов, из которой его можно восстановить. Она нужна, чтобы сохранять данные между запусками и передавать их по сети или между программами.  
2. Какие способы сериализации в C++ вы знаете?  
Текстовая (<<, >>, getline), бинарная (write, read), форматы JSON и XML, библиотеки Boost.Serialization, cereal, Protocol Buffers.  
3. В чём преимущества и недостатки текстовой сериализации?  
Плюсы: файл читается человеком, его легко отлаживать, он меньше зависит от платформы. Минусы: обычно больше по размеру и медленнее, нужен разбор строк и аккуратная работа с разделителями, возможна потеря точности дробных чисел.  
4. В чём преимущества и недостатки бинарной сериализации?  
Плюсы: быстрая и чаще компактная. Минусы: не читается человеком, зависит от размеров типов, порядка байтов и выравнивания.  
5. Что такое исключение? Для чего нужен механизм исключений?  
Исключение - это объект, сообщающий об ошибке или нештатной ситуации. Механизм исключений отделяет обработку ошибок от основной логики и передаёт ошибку вверх по стеку вызовов туда, где её могут обработать.  
7. Какие конструкции используются для работы с исключениями (try, catch, throw)?  
throw выбрасывает исключение, try ограничивает проверяемый код, catch перехватывает и обрабатывает.  
8. В чём разница между catch (const std::exception& e) и catch (...)?  
catch с сылкой ловит std::exception и его наследников и даёт доступ к сообщению через e.what(). catch без уточнений ловит любое исключение, но не даёт напрямую обратиться к объекту.  
9. Какие стандартные классы исключений вы знаете?  
std::exception, logic_error, invalid_argument, out_of_range, length_error, runtime_error, overflow_error, bad_alloc, bad_cast.  
10. Как создать собственный класс исключения?  
``` cpp  
class FoodError : public std::runtime_error {
public:
    explicit FoodError(const std::string& msg) : std::runtime_error(msg) {}
};
```  
10. Почему деструкторы не должны выбрасывать исключения?  
Деструктор может вызываться при раскрутке стека из-за другого исключения. Если из него выйдет новое, вызовется std::terminate.  
11. Как обрабатывать ошибки ввода данных пользователем с помощью исключений?  
Нужно прочитать строку, проверить и преобразовать её, при ошибке выбросить std::invalid_argument. В catch показать сообщение и повторить ввод или вернуться в меню.  
12. Как обрабатывать ошибки при работе с файлами с помощью исключений?  
Нужно проверять открытие, чтение и запись и при неудаче выбрасывать std::runtime_error. Можно также включить исключения потока через exceptions().  
13. Что такое RAII? Как он связан с исключениями?  
Resource acquisition is initialization. Ресурс захватывается в конструкторе и освобождается в деструкторе. При проходе по стеку после перехваченного исключения деструкторы локальных объектов вызываются автоматически, поэтому утечек нет. Примеры: std::unique_ptr, std::vector, std::ifstream.  
14. Как обрабатывать ошибки выделения памяти (std::bad_alloc)?  
Для обработки ошибок выделения памяти нужно перехватывать catch (const std::bad_alloc& e) там, где программа может корректно отреагировать: сообщить об ошибке, отменить операцию или корректно завершиться.  
15. В каких ситуациях в вашем проекте используются исключения?  
	- Пустые строки и числа вне допустимого диапазона в конструкторах.
	- Ввод текста вместо числа.
	- Неверный номер при удалении.
	- Ошибки открытия или записи файла.
	- Повреждённый файл: неожиданный конец, неизвестный тип, неверное количество элементов.
	- Закрытие потока ввода (собственный тип InputClosed).

## Вывод  
В ходе выполнения лабораторной работы был доделан проект, реализованы методы, использующие изученные алгоритмы и структуры данных, освоена сериализация (сохранение и загрузка данных в файл) и механизм обработки исключительных ситуаций (try-catch-throw), создан пользовательский интерфейс (меню) для взаимодействия с системой.  