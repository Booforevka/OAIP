#include "MyQueue.h"

Queue createQueue(int n)          // Выделить ресурс для очереди
{
    return *(new Queue(n));
};
Queue createQueue(const Queue& pq)   // Создать очередь 
{
    Queue* rc = new Queue(pq.Size - 1);
    rc->Head = pq.Head;
    rc->Tail = pq.Tail;
    for (int i = 0; i < pq.Size; i++)
        rc->Data[i] = pq.Data[i];
    return *rc;
}
bool Queue::isFull() const         // Очередь заполненa?
{
    return ((Tail + 1) % Size == Head);  // Исправлено для правильной проверки заполненности
}
bool Queue::isEmpty()const         // Очередь пустa?
{
    return (Head == Tail);         // Упрощенная проверка
}
bool enQueue(Queue& q, void* x)      // Добавить элемент x 
{
    if (q.isFull())
        return false;

    q.Data[q.Tail] = x;
    q.Tail = (q.Tail + 1) % q.Size;
    return true;
};

void* delQueue(Queue& q)               // Удалить элемент 
{
    if (q.isEmpty())
        return nullptr;

    void* rc = q.Data[q.Head];
    q.Head = (q.Head + 1) % q.Size;
    return rc;
}

void* peekQueue(const Queue& q)  // Получить первый элемент очереди
{
    if (q.isEmpty())
        return nullptr;

    return q.Data[q.Head];
}

int clearQueue(Queue& q)       // Очистить очередь
{
    int count = q.isEmpty() ? 0 :
        (q.Tail > q.Head) ? (q.Tail - q.Head) :
        (q.Size - q.Head + q.Tail);

    q.Head = q.Tail = 0;
    return count;     // количество элементов до очистки
}
void releaseQueue(Queue& q)     // Освободить ресурсы очереди
{
    delete[] q.Data;
    q.Data = nullptr;  // Предотвращение использования после освобождения
    q.Size = 1;
    q.Head = q.Tail = 0;
}



void printQueue(const Queue& q) {
    if (q.isEmpty()) {
        std::cout << "Очередь пуста.\n";
        return;
    }

    std::cout << "Содержимое очереди: ";
    int i = q.Head;
    while (i != q.Tail) {
        std::cout << *(char*)q.Data[i] << " ";
        i = (i + 1) % q.Size;
    }
    std::cout << std::endl;
}

bool isRussianLetter(char ch) {
    return (ch >= 'А' && ch <= 'Я') || (ch >= 'а' && ch <= 'я') ||
        ch == 'Ё' || ch == 'ё';
}


void cleanupQueue(Queue& q) {
    if (q.Size > 1) {
        while (!q.isEmpty()) {
            char* element = (char*)delQueue(q);
            if (element != nullptr) {
                delete element;
            }
        }

        releaseQueue(q);
    }
}




void distributeSymbols(Queue& qAll, Queue& q1, Queue& q2) {

    while (!q1.isEmpty()) {
        char* element = (char*)delQueue(q1);
        if (element != nullptr) {
            delete element;
        }
    }

    while (!q2.isEmpty()) {
        char* element = (char*)delQueue(q2);
        if (element != nullptr) {
            delete element;
        }
    }

    int processedCount = 0;

    Queue tempQueue = createQueue(qAll.Size);


    while (!qAll.isEmpty()) {
        char* pCh = (char*)delQueue(qAll);
        if (pCh == nullptr) continue;

        char ch = *pCh;


        char* tempCh = new char(ch);
        if (!enQueue(tempQueue, tempCh)) {
            delete tempCh;
            delete pCh;
            continue;
        }

        processedCount++;

        // Обработка прописных букв (английских и русских)
        if (isupper(ch) || (ch >= 'А' && ch <= 'Я') || ch == 'Ё') {
            char lowerCh;
            if (isRussianLetter(ch)) {
                if (ch == 'Ё') {
                    lowerCh = 'ё';
                }
                else {
                    lowerCh = ch + 32;
                }
            }
            else {
                lowerCh = tolower(ch);
            }

            char* newCh = new char(lowerCh);
            if (!enQueue(q1, newCh)) {
                cout << "Очередь строчных (q1) переполнена! Символ " << ch << " не добавлен.\n";
                delete newCh;
            }
            else {
                cout << "Символ '" << ch << "' преобразован в '" << lowerCh << "' и добавлен в очередь 1.\n";
            }
        }
        // Обработка строчных букв (английских и русских)
        else if (islower(ch) || (ch >= 'а' && ch <= 'я') || ch == 'ё') {
            char upperCh;
            if (isRussianLetter(ch)) {
                if (ch == 'ё') {
                    upperCh = 'Ё';
                }
                else {
                    upperCh = ch - 32;
                }
            }
            else {
                upperCh = toupper(ch);
            }

            char* newCh = new char(upperCh);
            if (!enQueue(q2, newCh)) {
                cout << "Очередь прописных (q2) переполнена! Символ " << ch << " не добавлен.\n";
                delete newCh;
            }
            else {
                cout << "Символ '" << ch << "' преобразован в '" << upperCh << "' и добавлен в очередь 2.\n";
            }
        }
        else {
            cout << "Символ '" << ch << "' не является буквой. Символ пропущен для преобразования.\n";
        }

        // Освобождаем память оригинального символа
        delete pCh;
    }

    // Восстанавливаем общую очередь из временной
    while (!tempQueue.isEmpty()) {
        char* tempCh = (char*)delQueue(tempQueue);
        if (tempCh != nullptr) {
            char* newCh = new char(*tempCh);
            if (!enQueue(qAll, newCh)) {
                delete newCh;
            }
            delete tempCh;
        }
    }

    // Освобождаем ресурсы временной очереди
    releaseQueue(tempQueue);

    cout << "\nОбработано элементов: " << processedCount << endl;
}

void clearAllQueues(Queue& qAll, Queue& q1, Queue& q2) {
    // Очистка основной очереди
    while (!qAll.isEmpty()) {
        char* element = (char*)delQueue(qAll);
        if (element != nullptr) {
            delete element;
        }
    }
    cout << "Общая очередь очищена.\n";

    // Очистка первой очереди (преобразованные строчные)
    while (!q1.isEmpty()) {
        char* element = (char*)delQueue(q1);
        if (element != nullptr) {
            delete element;
        }
    }
    cout << "Очередь 1 (преобразованные строчные) очищена.\n";

    // Очистка второй очереди (преобразованные прописные)
    while (!q2.isEmpty()) {
        char* element = (char*)delQueue(q2);
        if (element != nullptr) {
            delete element;
        }
    }
    cout << "Очередь 2 (преобразованные прописные) очищена.\n";
}
