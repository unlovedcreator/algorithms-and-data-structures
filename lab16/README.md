# Лабораторная работа №16: Проектирование иерархии классов. Наследование и полиморфизм  
**Вариант:** 12  
**Технология:** C++  

## Содержание  
- [Лабораторная работа №16: Проектирование иерархии классов. Наследование и полиморфизм](#лабораторная-работа-16-проектирование-иерархии-классов-наследование-и-полиморфизм)
  - [Содержание](#содержание)
  - [Цели работы](#цели-работы)
  - [Теоретическая часть](#теоретическая-часть)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
    - [Результат работы](#результат-работы)
    - [Результат работы](#результат-работы-1)
  - [Ответы на вопросы](#ответы-на-вопросы)
  - [Вывод](#вывод)

## Цели работы  
1. Освоить принципы объектно-ориентированного проектирования иерархий классов.  
2. Научиться использовать наследование для создания родственных типов.  
3. Освоить виртуальные методы и позднее связывание (полиморфизм).  
4. Изучить абстрактные классы и чисто виртуальные методы.  
5. Освоить построение диаграмм классов UML для визуализации архитектуры.  
6. Разработать проектное решение для выбранной предметной области.  

## Теоретическая часть  
**Наследование** - механизм ООП, позволяющий создавать новый класс на основе существующего, заимствуя его поля и методы и добавляя новые или изменяя существующие.

**Виртуальный метод** - метод, который может быть переопределён в производном классе, а вызов через указатель на базовый класс будет направлен к реализации производного класса (позднее связывание).  

**Абстрактный класс** - класс, содержащий хотя бы один чисто виртуальный метод. Нельзя создавать объекты абстрактного класса.  

**Чисто виртуальный метод** - метод, который был объявлен без инициализации и который не может быть вызван, пока не будет переопределён.  

## Выполнение индивидуального задания  
В рамках индивидуального задания необходимо реализовать абстрактный класс Furniture с 3 производными классами и разработать иерархию классов с использованием виртуальных методов и абстрактного базового класса, добавлением статического поля для подсчёта объектов, реализацией метода клонирования (виртуальный метод clone()) и фабрики объектов. Также нужно для каждого уровня составить UML-диаграмму классов.

Код для базового уровня
``` cpp
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Furniture {
protected:
	string name;
	string material;
	int price;

public:
	Furniture(const string& n, const string& m, int p) :
		name(n), material(m), price(p) { }

	virtual ~Furniture() {}

	virtual string sit() const = 0;
	virtual string place() const = 0;
	virtual string store() const = 0;

	void printInfo() {
		cout << name << '\n';
		cout << "Material: " << material << '\n';
		cout << "Price: " << price << '\n';
		cout << "Is sittable: " << sit() << '\n';
		cout << "Items can be placed on it: " << place() << '\n';
		cout << "Items can be placed inside: " << store() << '\n';
	}
};

class Chair : public Furniture {
private:
	int legsCount;

public:
	Chair(const string& n, const string& m, int p, int count) :
		Furniture(n, m, p), legsCount(count) { }

	string sit() const override { return "Yes"; }

	string place() const override { return "Yes"; }

	string store() const override { return "No"; }

	int getLegsCount() const { return legsCount; }

	void printChairInfo() const {
		if (legsCount == 1) cout << "Chair has 1 leg";
		else if (legsCount == 0) cout << "Chair has no legs";
		else cout << "Chair has " << legsCount << " legs";
	}
};

class Table : public Furniture {
private:
	int legsCount;	
	int placesCount;

public:
	Table(const string& n, const string& m, int p, int legs, int places) :
		Furniture(n, m, p), legsCount(legs), placesCount(places) { }

	string sit() const override { return "No"; }

	string place() const override { return "Yes"; }

	string store() const override { 
		if (placesCount >= 5) return "Yes";
		return "No";
	}

	int getLegsCount() const { return legsCount; }
	int getPlacesCount() const { return placesCount; }

	void printChairInfo() const {
		cout << "Table has " << legsCount << " legs";

		if (placesCount == 1) cout << "1 person can sit at the table";
		else cout << placesCount << " people can sit at the table";
	}
};

class Wardrobe : public Furniture {
private:
	int hangersCount;

public:
	Wardrobe(const string& n, const string& m, int p, int hangers) :
		Furniture(n, m, p), hangersCount(hangers) {	}

	string sit() const override { return "No"; }

	string place() const override { return "No"; }

	string store() const override { return "Yes"; }

	int getHangersCount() const { return hangersCount; }

	void printChairInfo() const {
		if (hangersCount == 1) cout << "Wardrobe has 1 hanger";
		else if (hangersCount == 0) cout << "Wardrobe has no hangers";
		else cout << "Wardrobe has " << hangersCount << " hangers";
	}
};

void checkFurniture(Furniture* f) {
	f->printInfo();
	cout << "---\n";
}

int main() {
	Chair sm("SM-12", "Oak", 4500, 4);
	Table marinas("Marinas T-18", "Marble", 55000, 4, 8);
	Wardrobe carn("Carn Excel", "Fir", 25000, 10);

	vector<Furniture*> furniture = { &sm, &marinas, &carn };
	for (auto f : furniture) {
		checkFurniture(f);
	}

	cout << "getLegsCount: " << sm.getLegsCount();
	cout << "getPlacesCount: " << marinas.getPlacesCount();
	cout << "getHangersCount: " << carn.getHangersCount();

	return 0;
}
```
  
___  
### Результат работы
![Результат работы программы](result1.png)  
*Результат работы программы*  
___
![UML-диаграмма классов](uml1.png)  
*UML-диаграмма*  
___

Код для среднего уровня
``` cpp
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Абстрактный базовый класс
class Clock {
protected:
	string name;
	string brand;
	int price;
	int hours;   // текущее время: часы (0-23)
	int minutes; // текущее время: минуты (0-59)

	static int count; // количество существующих объектов

	// Сколько минут до события (если событие уже прошло, то до завтрашнего)
	int minutesUntil(int eventHours, int eventMinutes) const {
		int diff = (eventHours * 60 + eventMinutes) - (hours * 60 + minutes);
		if (diff < 0) diff += 24 * 60;
		return diff;
	}

	static string twoDigits(int value) {
		if (value < 10) return "0" + to_string(value);
		return to_string(value);
	}

public:
	Clock(const string& n, const string& b, int p, int h, int m) :
		name(n), brand(b), price(p), hours(h), minutes(m) {
		++count;
	}

	Clock(const Clock& other) :
		name(other.name), brand(other.brand), price(other.price),
		hours(other.hours), minutes(other.minutes) {
		++count;
	}

	virtual ~Clock() { --count; }

	virtual string type() const = 0;
	virtual string showTime() const = 0;
	virtual string timeToEvent(int eventHours, int eventMinutes) const = 0;
	virtual Clock* clone() const = 0;

	static int getCount() { return count; }

	void printInfo() const {
		cout << name << '\n';
		cout << "Type: " << type() << '\n';
		cout << "Brand: " << brand << '\n';
		cout << "Price: " << price << '\n';
		cout << "Current time: " << showTime() << '\n';
	}
};

// Определение статического поля
int Clock::count = 0;

class AnalogClock : public Clock {
private:
	bool hasSecondHand;

public:
	AnalogClock(const string& n, const string& b, int p, int h, int m, bool second) :
		Clock(n, b, p, h, m), hasSecondHand(second) {
	}

	string type() const override { return "Analog"; }

	string showTime() const override {
		return twoDigits(hours % 12) + " h " + twoDigits(minutes) + " min (dial)";
	}

	// У аналоговых часов нет точной шкалы, поэтому округляем до 5 минут
	string timeToEvent(int eventHours, int eventMinutes) const override {
		int diff = minutesUntil(eventHours, eventMinutes);
		diff = (diff + 2) / 5 * 5;
		return "About " + to_string(diff / 60) + " h " + to_string(diff % 60) + " min";
	}

	Clock* clone() const override { return new AnalogClock(*this); }

	bool getHasSecondHand() const { return hasSecondHand; }

	void printAnalogInfo() const {
		if (hasSecondHand) cout << "Clock has a second hand";
		else cout << "Clock has no second hand";
	}
};

class DigitalClock : public Clock {
private:
	bool format24;

public:
	DigitalClock(const string& n, const string& b, int p, int h, int m, bool is24) :
		Clock(n, b, p, h, m), format24(is24) {
	}

	string type() const override { return "Digital"; }

	string showTime() const override {
		if (format24) return twoDigits(hours) + ":" + twoDigits(minutes);

		int h = hours % 12;
		if (h == 0) h = 12;
		return twoDigits(h) + ":" + twoDigits(minutes) + (hours < 12 ? " AM" : " PM");
	}

	// Цифровые часы показывают точный результат в формате ЧЧ:ММ
	string timeToEvent(int eventHours, int eventMinutes) const override {
		int diff = minutesUntil(eventHours, eventMinutes);
		return twoDigits(diff / 60) + ":" + twoDigits(diff % 60);
	}

	Clock* clone() const override { return new DigitalClock(*this); }

	bool getFormat24() const { return format24; }

	void printDigitalInfo() const {
		if (format24) cout << "Clock uses 24-hour format";
		else cout << "Clock uses 12-hour format";
	}
};

class AlarmClock : public Clock {
private:
	int alarmHours;
	int alarmMinutes;

public:
	AlarmClock(const string& n, const string& b, int p, int h, int m, int ah, int am) :
		Clock(n, b, p, h, m), alarmHours(ah), alarmMinutes(am) {
	}

	string type() const override { return "Alarm clock"; }

	string showTime() const override {
		return twoDigits(hours) + ":" + twoDigits(minutes) +
			" (alarm at " + twoDigits(alarmHours) + ":" + twoDigits(alarmMinutes) + ")";
	}

	string timeToEvent(int eventHours, int eventMinutes) const override {
		int diff = minutesUntil(eventHours, eventMinutes);
		if (diff == 0) return "The event is happening right now";
		return to_string(diff / 60) + " h " + to_string(diff % 60) + " min";
	}

	// Время до срабатывания будильника
	string timeToAlarm() const { return timeToEvent(alarmHours, alarmMinutes); }

	Clock* clone() const override { return new AlarmClock(*this); }

	int getAlarmHours() const { return alarmHours; }
	int getAlarmMinutes() const { return alarmMinutes; }
};

// Фабрика объектов
class ClockFactory {
public:
	// type: "analog", "digital", "alarm"
	// analog:  extra1 = 1, если есть секундная стрелка
	// digital: extra1 = 1, если формат 24 часа
	// alarm:   extra1 = часы, extra2 = минуты будильника
	static Clock* create(const string& type, const string& name, const string& brand,
		int price, int h, int m, int extra1 = 0, int extra2 = 0) {
		if (type == "analog") return new AnalogClock(name, brand, price, h, m, extra1 == 1);
		if (type == "digital") return new DigitalClock(name, brand, price, h, m, extra1 == 1);
		if (type == "alarm") return new AlarmClock(name, brand, price, h, m, extra1, extra2);
		return nullptr; // неизвестный тип
	}
};

void checkClock(Clock* c, int eventHours, int eventMinutes) {
	c->printInfo();
	cout << "Time to event (" << eventHours << ":" << eventMinutes << "): "
		<< c->timeToEvent(eventHours, eventMinutes) << '\n';
	cout << "---\n";
}

int main() {
	vector<Clock*> clocks = {
		ClockFactory::create("analog", "Classic A-1", "Rodina", 3500, 9, 40, 1),
		ClockFactory::create("digital", "Pulse D-5", "Casio", 2500, 15, 5, 0),
		ClockFactory::create("alarm", "Wake Up W-7", "Slava", 1800, 22, 30, 7, 15)
	};

	cout << "Objects created: " << Clock::getCount() << "\n\n";

	for (auto c : clocks) {
		checkClock(c, 18, 0);
	}

	// Клонирование через указатель на базовый класс
	Clock* copy = clocks[1]->clone();
	cout << "Clone of " << clocks[1]->type() << ":\n";
	copy->printInfo();
	cout << "Objects after clone: " << Clock::getCount() << "\n\n";

	// Нужно скачать особые методы, поэтому приводим к производному классу
	AlarmClock* alarm = dynamic_cast<AlarmClock*>(clocks[2]);
	if (alarm) cout << "Time to alarm: " << alarm->timeToAlarm() << '\n';

	// Неизвестный тип в фабрике
	Clock* unknown = ClockFactory::create("sundial", "Sun", "Nature", 0, 12, 0);
	if (!unknown) cout << "Unknown clock type\n";

	clocks.push_back(copy);
	for (auto c : clocks) {
		delete c;
	}
	clocks.clear();

	cout << "Objects after delete: " << Clock::getCount() << '\n';

	return 0;
}
```  

___  
### Результат работы
![Результат работы программы](result2.png)  
*Результат работы программы*  
___
![UML-диаграмма классов](uml2.png)  
*UML-диаграмма*  
___  

## Ответы на вопросы  
1. Что такое наследование? Какие виды наследования есть в C++?  
Наследование — механизм ООП, позволяющий создавать новые классы на основе существующих и использовать их поля и методы. В C++ есть три основных вида наследования: public, protected и private. Также наследование может быть одиночным, множественным, многоуровневым и иерархическим.  
2. Что такое открытое (public) наследование? Какое отношение оно реализует?  
public-наследование сохраняет уровни доступа public и protected базового класса. Оно реализует отношение «является» (is-a). Например, собака является животным.  
3. Что такое виртуальный метод? Для чего он нужен?  
Виртуальный метод — метод базового класса, объявленный с помощью virtual. Он позволяет вызывать реализацию метода производного класса через указатель или ссылку на базовый класс. Нужен для динамического полиморфизма.  
4. Что такое чисто виртуальный метод и абстрактный класс?  
Чисто виртуальный метод — метод, объявленный через = 0. Абстрактный класс — класс, содержащий хотя бы один чисто виртуальный метод. Нельзя создать объект абстрактного класса напрямую.  
```virtual void show() = 0;```  
5. Почему деструктор базового класса должен быть виртуальным?  
Чтобы при удалении объекта производного класса через указатель на базовый класс корректно вызвались деструкторы обоих классов. Без виртуального деструктора такое удаление приводит к неопределённому поведению.  
6. Что такое позднее связывание (динамический полиморфизм)?  
Позднее связывание — механизм, при котором решение о том, какую реализацию виртуального метода вызвать, принимается во время выполнения программы, а не при компиляции.  
7. Как переопределить метод в производном классе? Что такое override?  
Нужно объявить в производном классе метод с такой же сигнатурой, как у виртуального метода базового класса. override указывает компилятору, что метод должен переопределять виртуальный метод базового класса.  
``` cpp
class Animal {
public:
    virtual void sound() {}
};

class Dog : public Animal {
public:
    void sound() override {}
};
```  
8. Что такое RTTI? Как работает dynamic_cast?  
RTTI (Run-Time Type Information) — механизм получения информации о типе объекта во время выполнения программы.  
dynamic_cast используется для безопасного преобразования указателей и ссылок в иерархии классов с виртуальными методами. При неудачном преобразовании указателя возвращает nullptr, а ссылки вызывают исключение std::bad_cast.  
9. Как вызвать метод базового класса из производного?  
С помощью оператора ::, указав имя базового класса: Base::show();  
10. Что такое диаграмма классов UML? Какие основные элементы?  
UML-диаграмма классов — схема, показывающая структуру программы и связи между классами.  
Основные элементы: классы, атрибуты (поля), методы и связи между классами (наследование, ассоциация, агрегация и композиция).  
11. Что такое паттерн «Стратегия»? Где он применяется?  
«Стратегия» — поведенческий паттерн проектирования, позволяющий выбирать и менять алгоритм поведения объекта без изменения его основного кода. Применяется, например, для переключения способов сортировки, оплаты или расчёта скидок.  
12. Что такое виртуальный деструктор? Почему он важен?  
Виртуальный деструктор — деструктор, объявленный с ключевым словом virtual. Он обеспечивает правильное уничтожение объектов производных классов при удалении через указатель на базовый класс.  

## Вывод  
В ходе выполнения лабораторной работы были освоены принципы объектно-ориентированного проектирования иерархий классов и виртуальные методы с поздним связыванием (полиморфизмом), а также построение диаграмм классов UML для визуализации архитектуры, были приобретены навыки использования наследования для создания родственных типов, изучены абстрактные классы и чисто виртуальные методы, разработано проектное решение для выбранной предметной области.  