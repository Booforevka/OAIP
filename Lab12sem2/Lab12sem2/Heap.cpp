#include "Heap.h"
#include <iostream>
#include <iomanip>
void AAA::print()
{
	std::cout << x;
}
namespace heap
{
	Heap create(int maxsize, CMP(*f)(void*, void*))
	{
		return *(new Heap(maxsize, f));
	}
	int Heap::left(int ix)
	{
		return (2 * ix + 1 >= size) ? -1 : (2 * ix + 1);
	}
	int Heap::right(int ix)
	{
		return (2 * ix + 2 >= size) ? -1 : (2 * ix + 2);
	}
	int Heap::parent(int ix)
	{
		return (ix + 1) / 2 - 1;
	}
	void Heap::swap(int i, int j)
	{
		void* buf = storage[i];
		storage[i] = storage[j];
		storage[j] = buf;
	}
	void Heap::heapify(int ix)
	{
		heapifyDown(ix);
	}

	void Heap::heapifyDown(int ix)
	{
		int l = left(ix), r = right(ix), largest = ix;
		if (l >= 0 && isGreat(storage[l], storage[largest]))
			largest = l;
		if (r >= 0 && isGreat(storage[r], storage[largest]))
			largest = r;
		if (largest != ix)
		{
			swap(ix, largest);
			heapifyDown(largest);
		}
	}

	void Heap::heapifyUp(int ix)
	{
		int p = parent(ix);
		if (ix > 0 && isGreat(storage[ix], storage[p]))
		{
			swap(p, ix);
			heapifyUp(p);
		}
	}

	void Heap::insert(void* x)
	{
		if (!isFull())
		{
			storage[size] = x;
			int i = size;
			size++;
			heapifyUp(i);
		}
		else
		{
			std::cout << "Error: Heap is full!" << std::endl;
		}
	}

	void* Heap::extractMax()
	{
		void* rc = nullptr;
		if (!isEmpty())
		{
			rc = storage[0];
			storage[0] = storage[size - 1];
			size--;
			if (size > 0)
				heapifyDown(0);
		}
		else
		{
			std::cout << "Error: Heap is empty!" << std::endl;
		}
		return rc;
	}

	int Heap::findMin() const
	{
		if (isEmpty())
			return -1;

		int startLeaf = size / 2;
		int minIndex = startLeaf;

		for (int i = startLeaf + 1; i < size; i++)
		{
			if (isLess(storage[i], storage[minIndex]))
				minIndex = i;
		}

		return minIndex;
	}

	void* Heap::extractMin()
	{
		void* rc = nullptr;
		if (!isEmpty())
		{
			int minIndex = findMin();
			if (minIndex >= 0)
			{
				rc = storage[minIndex];
				storage[minIndex] = storage[size - 1];
				size--;

				if (minIndex < size)
				{
					int parent_idx = parent(minIndex);
					if (parent_idx >= 0 && isGreat(storage[minIndex], storage[parent_idx]))
						heapifyUp(minIndex);
					else
						heapifyDown(minIndex);
				}
			}
		}
		else
		{
			std::cout << "Error: Heap is empty!" << std::endl;
		}
		return rc;
	}

	void* Heap::extractI(int i)
	{
		void* rc = nullptr;
		if (isEmpty())
		{
			std::cout << "Error: Heap is empty!" << std::endl;
			return rc;
		}

		if (i < 0 || i >= size)
		{
			std::cout << "Error: Invalid index " << i << std::endl;
			return rc;
		}

		rc = storage[i];
		storage[i] = storage[size - 1];
		size--;

		if (i < size)
		{
			int parent_idx = parent(i);
			if (parent_idx >= 0 && isGreat(storage[i], storage[parent_idx]))
				heapifyUp(i);
			else
				heapifyDown(i);
		}

		return rc;
	}

	void Heap::scan(int i) const
	{
		std::cout << "\nHeap contents:";
		if (size == 0) {
			std::cout << "\nHeap is empty\n";
			return;
		}

		int depth = 0;
		int count = 1;
		while (count < size) {
			depth++;
			count *= 2;
		}

		int level = 0;
		int levelSize = 1;
		int index = 0;

		while (index < size) {
			int spacing = (1 << (depth - level)) * 3;

			std::cout << "\n";
			for (int i = 0; i < spacing / 2; i++)
				std::cout << " ";

			int end = std::min(index + levelSize, size);
			for (int i = index; i < end; i++) {
				((AAA*)storage[i])->print();

				if (i < end - 1) {
					for (int j = 0; j < spacing; j++)
						std::cout << " ";
				}
			}

			index += levelSize;
			levelSize *= 2;
			level++;
		}
		std::cout << "\n";
	}

	Heap* unionHeap(Heap& h1, Heap& h2)
	{
		Heap* result = new Heap(h1.maxSize + h2.maxSize, h1.compare);

		for (int i = 0; i < h1.size; i++)
		{
			result->insert(h1.storage[i]);
		}

		for (int i = 0; i < h2.size; i++)
		{
			result->insert(h2.storage[i]);
		}

		return result;
	}
}