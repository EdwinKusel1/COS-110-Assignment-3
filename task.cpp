#ifndef TASK_CPP
#define TASK_CPP
#include "task.h"

template <class T>
Task<T>::Task(int priority, std::string description, bool repeat, T data): priority(priority), description(description), repeat(repeat), data(data), next(NULL), prev(NULL) {}

template <class T>
Task<T>::Task(const Task<T>& toCopy): priority(toCopy.priority), description(toCopy.description), repeat(toCopy.repeat), data(toCopy.data), next(NULL), prev(NULL) {}

template <class T>
Task<T>::~Task() {}

template <class T>
int Task<T>::getPriority()
{
    return priority;
}

template <class T>
std::string Task<T>::getDescription()
{
    return description;
}

template <class T>
bool Task<T>::getRepeat()
{
    return repeat;
}

template <class T>
T Task<T>::getData()
{
    return data;
}

template <class T>
Task<T>* Task<T>::getNext()
{
    return next;
}

template <class T>
Task<T>* Task<T>::getPrev()
{
    return prev;
}

template <class T>
bool Task<T>::setNext(Task<T>* nextTask)
{
    next = nextTask;
    return true;
}

template <class T>
bool Task<T>::setPrev(Task<T>* prevTask)
{
    prev = prevTask;
    return true;
}

template <class T>
bool Task<T>::operator==(const Task<T>& other)
{
    return priority == other.priority && description == other.description && repeat == other.repeat && data == other.data;
}

#endif