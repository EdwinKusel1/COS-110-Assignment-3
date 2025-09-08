#ifndef WEEKLY_CPP
#define WEEKLY_CPP
#include "weekly.h"

template <class T>
WeeklyTasks<T>::WeeklyTasks(): List<T>(), tail(NULL), numTasks(0) {}

template <class T>
WeeklyTasks<T>::~WeeklyTasks()
{
    if (tail)
    {
        Task<T>* taskPtr = tail->getNext();
        Task<T>* prev;
        while (taskPtr != tail)
        {
            prev = taskPtr;
            taskPtr = taskPtr->getNext();
            delete prev;
        }
        delete tail;
        tail = NULL;
    }
}

template <class T>
Task<T>* WeeklyTasks<T>::getTail()
{
    return tail;
}

template <class T>
int WeeklyTasks<T>::getNumTasks()
{
    return numTasks;
}

template <class T>
bool WeeklyTasks<T>::addTask(const Task<T>* toAdd)
{
    if (!toAdd)
        return false;
    Task<T>* newTask = new Task<T>(*toAdd);
    if (!tail)
    {
        tail = newTask;
        tail->setNext(tail); 
        this->head = tail;
    }
    else
    {
        Task<T>* nodePtr = this->head;
        Task<T>* prevPtr = NULL;
        do
        {
            if (nodePtr->getDescription() >= newTask->getDescription())
                break;
            prevPtr = nodePtr;
            nodePtr = nodePtr->getNext();
        } while (nodePtr != this->head);

        if (!prevPtr) 
        {
            newTask->setNext(this->head);
            tail->setNext(newTask);
            this->head = newTask;
        }
        else if (nodePtr == this->head)
        {
            newTask->setNext(this->head);
            tail->setNext(newTask);
            tail = newTask;
        }
        else
        {
            newTask->setNext(nodePtr);
            prevPtr->setNext(newTask);
        }
    }
    numTasks++;
    return true;
}

template <class T>
bool WeeklyTasks<T>::removeTask(Task<T>* toRemove)
{
    if (!toRemove || !this->head)
        return false;
    Task<T>* taskPtr = this->head;
    Task<T>* prev = NULL;
    while (taskPtr != tail && !(*taskPtr == *toRemove))
    {
        prev = taskPtr;
        taskPtr = taskPtr->getNext();
    }
    if (*taskPtr == *toRemove)
    {
        if (taskPtr == this->head && taskPtr == this->tail)
            this->head = tail = NULL;
        else if (taskPtr == this->head)
        {
            this->head = this->head->getNext();
            if (*tail->getNext() == *toRemove)
                tail->setNext(this->head); 
        }
        else if (taskPtr == this->tail)
        {
            tail = prev;
            if (prev)
                prev->setNext(this->head);
        }
        else
            prev->setNext(taskPtr->getNext());
        delete taskPtr;
        numTasks--;
        return true;
    }
    return false;
}

template <class T>
std::string WeeklyTasks<T>::doTasks()
{
    std::stringstream result;
    Task<T>* taskPtr = this->head;
    for (int i = 0; i < numTasks; i++)
    {
        result << "Task: " << taskPtr->getDescription() << " Data: " << taskPtr->getData() << " COMPLETED\n";
        taskPtr = taskPtr->getNext();
    }
    return result.str();
}

template <class T>
std::string WeeklyTasks<T>::doTasks(int repitions)
{
    std::string output = "";
    for (int i = 0; i < repitions; i++)
        output += doTasks();
    return output; 
}

#endif