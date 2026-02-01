#include "Heap.h"
#include <iostream>
using namespace std;
heap::CMP cmpAAA(void* a1, void* a2)
{
#define A1 ((AAA*)a1)
#define A2 ((AAA*)a2)
	heap::CMP
		rc = heap::EQUAL;
	if (A1->x > A2->x)
		rc = heap::GREAT;
	else
		if (A2->x > A1->x)
			rc = heap::LESS;
	return rc;
#undef A2
#undef A1 
}

int main()
{
	setlocale(LC_ALL, "rus");
	int k, choice;
	heap::Heap* h1 = new heap::Heap(30, cmpAAA);
	heap::Heap* h2 = new heap::Heap(30, cmpAAA);
	heap::Heap* currentHeap = h1; 
	bool isUnited = false;

	for (;;)
	{
		cout << "1 - вывод кучи на экран" << endl;
		cout << "2 - добавить элемент" << endl;
		cout << "3 - удалить максимальный элемент" << endl;
		cout << "4 - удалить минимальный элемент" << endl;
		cout << "5 - удалить i-тый элемент" << endl;
		cout << "6 - переключиться между кучами (1 и 2)" << endl;
		cout << "7 - объединить кучи (2-я очистится)" << endl;
		cout << "0 - выход" << endl;
		cout << "сделайте выбор" << endl;  cin >> choice;
		switch (choice)
		{
		case 0:
			if (h1) delete h1;
			if (h2) delete h2;
			exit(0);
		case 1:
			cout << "\nТекущая куча (" << (currentHeap == h1 ? "1" : "2") << "):";
			currentHeap->scan(0);
			break;
		case 2: {
			if (currentHeap->isFull()) {
				cout << "Куча заполнена!" << endl;
				break;
			}
			AAA* a = new AAA;
			cout << "введите ключ" << endl; 	cin >> k;
			a->x = k;
			currentHeap->insert(a);
		}
			  break;
		case 3: {
			void* max = currentHeap->extractMax();
			if (max) {
				cout << "Удален максимальный элемент: ";
				((AAA*)max)->print();
				cout << endl;
				delete (AAA*)max;
			}
			else {
				cout << "Куча пуста!" << endl;
			}
		}
			  break;
		case 4: {
			void* min = currentHeap->extractMin();
			if (min) {
				cout << "Удален минимальный элемент: ";
				((AAA*)min)->print();
				cout << endl;
				delete (AAA*)min;
			}
			else {
				cout << "Куча пуста!" << endl;
			}
		}
			  break;
		case 5: {
			if (currentHeap->isEmpty()) {
				cout << "Куча пуста!" << endl;
				break;
			}
			cout << "Введите индекс (от 0 до " << currentHeap->size - 1 << "): ";
			cin >> k;
			if (k >= 0 && k < currentHeap->size) {
				void* element = currentHeap->extractI(k);
				if (element) {
					cout << "Удален элемент: ";
					((AAA*)element)->print();
					cout << endl;
					delete (AAA*)element;
				}
			}
			else {
				cout << "Неверный индекс!" << endl;
			}
		}
			  break;
		case 6: {
			// Переключение между кучами
			if (currentHeap == h1) {
				currentHeap = h2;
				cout << "Переключение на кучу 2" << endl;
			}
			else {
				currentHeap = h1;
				cout << "Переключение на кучу 1" << endl;
			}
		}
			  break;
		case 7: {
			// Объединение куч (h1 <- h1 + h2)
			if (h2->isEmpty()) {
				cout << "Вторая куча пуста, нечего объединять!" << endl;
				break;
			}
			
			// Сохраняем элементы из h2
			int h2Size = h2->size;
			void** h2Elements = new void*[h2Size];
			
			// Извлекаем все элементы из h2
			for (int i = 0; i < h2Size; i++) {
				h2Elements[i] = h2->extractMax();
			}
			
			// Добавляем их в h1
			for (int i = 0; i < h2Size; i++) {
				if (!h1->isFull()) {
					h1->insert(h2Elements[i]);
				}
				else {
					cout << "Первая куча заполнилась, объединение прервано!" << endl;
					// Возвращаем оставшиеся элементы во вторую кучу
					for (int j = i; j < h2Size; j++) {
						h2->insert(h2Elements[j]);
					}
					delete[] h2Elements;
					return 0;
				}
			}
			
			delete[] h2Elements;
			currentHeap = h1; // Переключаемся на первую кучу
			cout << "Кучи успешно объединены в первую кучу!" << endl;
		}
			  break;
		default:  cout << endl << "Введена неверная команда!" << endl;
		}
	}
	return 0;
}