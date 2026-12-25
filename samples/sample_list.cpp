//односвязный список с инверсией за 1 проход
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "tlist.h"
using namespace std;

#ifdef _WIN32
class ConsoleUtf8Guard
{
  UINT oldOutputCP;
  UINT oldInputCP;
public:
  ConsoleUtf8Guard()
    : oldOutputCP(GetConsoleOutputCP()), oldInputCP(GetConsoleCP())
  {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
  }
  ~ConsoleUtf8Guard()
  {
    if (oldOutputCP != 0)
      SetConsoleOutputCP(oldOutputCP);
    if (oldInputCP != 0)
      SetConsoleCP(oldInputCP);
  }
  ConsoleUtf8Guard(const ConsoleUtf8Guard&) = delete;
  ConsoleUtf8Guard& operator=(const ConsoleUtf8Guard&) = delete;
};
#endif

void ignoreLine()
{
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readInt(int& value)
{
  if (cin >> value)
    return true;
  if (!cin.eof())
  {
    ignoreLine();
    cout << "Ошибка ожидалось целое число." << endl;
  }
  return false;
}

void printList(const TList<int>& list)
{
  if (list.empty())
  {
    cout << "Список пуст." << endl;
    return;
  }
  cout << "Список: " << list << endl;
  cout << "Размер: " << list.size() << endl;
}

void fillDemo(TList<int>& list)
{
  list.clear();
  for (int value = 1; value <= 5; ++value)
    list.pushBack(value);
  cout << "Список заполнен значениями 1, 2, 3, 4, 5." << endl;
}

void printMenu()
{
  cout << "\nМЕНЮ\n"
    << "  1 - показать список\n"
    << "  2 - добавить значение в начало\n"
    << "  3 - добавить значение в конец\n"
    << "  4 - удалить первый элемент\n"
    << "  5 - найти значение\n"
    << "  6 - инвертировать список за один проход\n"
    << "  7 - очистить список\n"
    << "  8 - заполнить демонстрационными значениями\n"
    << "  0 - выход\n"
    << endl;
}

bool askValue(int& value)
{
  while (true)
  {
    cout << "Введите целое значение: ";
    if (readInt(value))
      return true;
    if (cin.eof())
    {
      cout << "\nВвод завершён." << endl;
      return false;
    }
  }
}

void run(TList<int>& list)
{
  while (true)
  {
    printMenu();
    cout << "Выберите действие: ";
    int choice = -1;
    if (!readInt(choice))
    {
      if (cin.eof())
      {
        cout << "\nВвод завершён." << endl;
        break;
      }
      continue;
    }

    if (choice == 0)
    {
      cout << "Завершение работы." << endl;
      break;
    }

    switch (choice)
    {
    case 1:
      printList(list);
      break;
    case 2:
    {
      int value = 0;
      if (!askValue(value))
        return;
      list.pushFront(value);
      cout << "Значение " << value << " добавлено в начало." << endl;
      printList(list);
      break;
    }
    case 3:
    {
      int value = 0;
      if (!askValue(value))
        return;
      list.pushBack(value);
      cout << "Значение " << value << " добавлено в конец." << endl;
      printList(list);
      break;
    }
    case 4:
      if (list.empty())
      {
        cout << "Список пуст, удалять нечего." << endl;
      }
      else
      {
        int removed = list.front();
        list.popFront();
        cout << "Удалён первый элемент: " << removed << endl;
        printList(list);
      }
      break;
    case 5:
    {
      int value = 0;
      if (!askValue(value))
        return;
      const ListNode<int>* found = list.find(value);
      if (found != nullptr)
      {
        size_t position = 1;
        for (const ListNode<int>* node = list.head(); node != found; node = node->next)
          ++position;
        cout << "Значение " << value << " найдено на позиции " << position << "." << endl;
      }
      else
      {
        cout << "Значение " << value << " не найдено." << endl;
      }
      break;
    }
    case 6:
      list.reverse();
      cout << "Список инвертирован" << endl;
      printList(list);
      break;
    case 7:
      list.clear();
      cout << "Список очищен." << endl;
      printList(list);
      break;
    case 8:
      fillDemo(list);
      printList(list);
      break;
    default:
      cout << "Нет такого пункта меню. Выберите число от 0 до 8." << endl;
      break;
    }
  }
}

int main()
{
#ifdef _WIN32
  ConsoleUtf8Guard utf8;
#endif

  TList<int> list;
  fillDemo(list);
  printList(list);
  run(list);

  return 0;
}
