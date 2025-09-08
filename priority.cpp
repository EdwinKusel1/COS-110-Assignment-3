#ifndef PRIORITY_CPP
#define PRIORITY_CPP
#include "priority.h"

template <class T>
PriorityList<T>::PriorityList(): List<T>(), tail(NULL), numTasks(0) {}

template <class T>
PriorityList<T>::~PriorityList()
{
    while (numTasks > 0)
        removeTask();
}

template <class T>
Task<T>* PriorityList<T>::getTail()
{
    return tail;
}

template <class T>
int PriorityList<T>::getNumTasks()
{
    return numTasks;
}

template <class T>
bool PriorityList<T>::addTask(const Task<T>* toAdd)
{
    if (!toAdd)
        return false;
    Task<T> * newTask = new Task<T>(*toAdd);
    if (numTasks == 0)
        this->head = tail = newTask;
    else
    {
        newTask->setNext(this->head);
        this->head->setPrev(newTask);
        this->head = newTask;
    }
    numTasks++;
    return true;
}

template <class T>
bool PriorityList<T>::removeTask()
{
    if (numTasks == 0 || !tail)
        return false;
    Task<T>* temp = tail;
    tail = tail->getPrev();
    if (tail)
    {
        tail->setNext(this->head);
        this->head->setPrev(tail);
    }
    else
        this->head = NULL;
    delete temp;
    numTasks--;
    return true;
}

template <class T>
std::string toStringPriority(const T& data)
{
    std::ostringstream convert;
    convert << data;
    return convert.str();
}

template <class T>
std::string PriorityList<T>::doNTasks(int numTasks)
{
    std::stringstream output;
    for (int i = 0, tempTasks = this->numTasks; i < numTasks && i < tempTasks; i++)
    {
        output << "Task: " << tail->getDescription() << " Priority: " <<  tail->getPriority() << " Data: " + toStringPriority(tail->getData()) << " COMPLETED\n";
        removeTask();
    }
    return output.str();
}

template <class T>
std::string PriorityList<T>::doTasks()
{
    return doNTasks(numTasks);
}

#endif