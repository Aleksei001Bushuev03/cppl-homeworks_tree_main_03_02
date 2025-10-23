#include <iostream>
#include<string>
#include <windows.h>

using namespace std;

class smart_array
{

	int* array;
	int size;//текушие кол-во элементов
	int __capacity;
public:
	smart_array(const int& capacity) : __capacity(capacity), size(0)
	{

		array = new int[capacity];

	}
	smart_array(const smart_array& other) :array(new int[other.__capacity]), size(other.size), __capacity(other.__capacity)
	{
		for (int i = 0; i < size; ++i)
		{
			array[i] = other.array[i];
		}
	}
	void add_element(int element)
	{
		if (size >= __capacity)
		{
			throw length_error("Kоличество элементов больше количества элементов, на которую выделена память.");
		}
		array[size] = element;
		++size;
	}
	int get_element(int index)
	{
		if (index >= size)
		{
			throw out_of_range("Индекс не корректен");
		}
		return array[index];
	}
	smart_array& operator =(const smart_array& other)
	{
		if (this == &other)return *this;

		delete[]array;

		__capacity = other.__capacity;
		size = other.size;
		array = new int[__capacity];
		for (int i = 0; i < size; ++i)
		{
			array[i] = other.array[i];
		}
		return *this;

	}
	~smart_array()
	{
		delete[]array;
	}
};

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
		smart_array arr(5);
		arr.add_element(1);
		arr.add_element(4);
		arr.add_element(155);

		smart_array new_array(2);
		new_array.add_element(44);
		new_array.add_element(34);

		arr = new_array;
	}
	catch (const exception& ex) {
		cout << ex.what() << std::endl;
	}
}
