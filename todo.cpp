#ifndef TODO_CPP
#define TODO_CPP
#include "todo.h"

#include <iostream>

template <class T>
Todo<T>::Todo(): tail(NULL), List<T>() {}

template <class T>
Todo<T>::~Todo()
{
    while (tail)
        removeTask(tail);
}

template <class T>
Task<T>* Todo<T>::getTail()
{
    return tail;
}

template <class T>
bool Todo<T>::addTask(const Task<T>* toAdd)
{
    if (!toAdd)
        return false;
    Task<T>* newTask = new Task<T>(*toAdd);
    if (!this->head)
        this->head = tail = newTask;
    else
    {
        tail->setNext(newTask);
        newTask->setPrev(tail);
        tail = newTask;
    }
    return true;
}

template <class T>
bool Todo<T>::removeTask(Task<T>* toRemove)
{
    if (!this->head || !toRemove)
        return false;
    Task<T>* taskPtr = this->head;
    while (taskPtr)
    {
        if (*taskPtr == *toRemove)
        {
            if (taskPtr->getNext())
                taskPtr->getNext()->setPrev(taskPtr->getPrev());
            else
                this->tail = taskPtr->getPrev();
            if (taskPtr->getPrev())
                taskPtr->getPrev()->setNext(taskPtr->getNext());
            else
                this->head = taskPtr->getNext();
            delete taskPtr;

            return true;
        }
        taskPtr = taskPtr->getNext();
    }
    return false; 
}

template <class T>
Task<T>* Todo<T>::findTask(int priority)
{
    if (!this->head)
        return NULL;
    Task<T>* taskPtr = this->head;    
    while (taskPtr)
    {
        if (taskPtr->getPriority() == priority)
            return taskPtr;
        taskPtr = taskPtr->getNext(); 
    }
    return NULL;
}

template <class T>
Task<T>* Todo<T>::findTask(std::string description)
{
    if (!this->head)
        return NULL;
    Task<T>* taskPtr = this->head;    
    while (taskPtr)
    {
        if (taskPtr->getDescription() == description)
            return taskPtr;
        taskPtr = taskPtr->getNext(); 
    }
    return NULL;
}

template <class T>
std::string Todo<T>::doTasks()
{
    std::string result = "";
    Task<T>* taskPtr = this->head;
    while (taskPtr)
    {
        result += taskPtr->getDescription() + "\n";
        taskPtr = taskPtr->getNext();
    }
    return result;
}

#endif