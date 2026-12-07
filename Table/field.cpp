#include <iostream>
#include <conio.h>
#include "console.cpp"

using namespace con;

class BaseField {
	public:
		virtual ~BaseField() = default;
		virtual void print() = 0;
};

template <typename T>
class Field:public BaseField {
	protected:
		T data;
	public:
		Field(T&& value): data(value) {}
		void print() { std::cout << data << std::endl; }
};

int main(int argc, const char *argv[])
{
	clrscr();
	SetConsoleOutputCP(65001);

	BaseField *f1 = new Field<int>(10);
	BaseField *f2 = new Field<float>(3.14f);
	BaseField *f3 = new Field<double>(9.81);
	BaseField *f4 = new Field<const char*>("Hello");

	f1->print();
	f2->print();
	f3->print();
	f4->print();

	puts("");

	BaseField *fields[] = {
		new Field<int>(10),
		new Field<float>(3.14f),
		new Field<double>(9.81),
		new Field<const char*>("Hi"),
	};

	for (BaseField *f: fields)
		f->print();

	return 0;
}
