#ifndef MANAGER_CPP
#define MANAGER_CPP
#include "manager.h"

#include <iostream>

template <class T>
TaskManager<T>::TaskManager(std::string fileName): todo(new Todo<T>), weekly(NULL), priority(NULL), history(NULL)
{
    std::ifstream myFile(fileName.c_str());
    std::string line;
    while (std::getline(myFile, line))
    {
        std::stringstream convert(line.substr(0, line.find('#')));
        int priority;
        convert >> priority;
        line.erase(0, line.find('#') + 1);
        std::string description = line.substr(0, line.find('#'));
        line.erase(0, line.find('#') + 1);
        bool repeat = ("True" == line.substr(0, line.find('#')));
        line.erase(0, line.find('#') + 1);
        convert.clear();
        convert.str(line.substr(0, line.find('#')));
        T data; 
        convert >> data;
        Task<T> temp(priority, description, repeat, data);
        todo->addTask(&temp);
    }
    myFile.close();
}

template <class T>
TaskManager<T>::~TaskManager()
{
    if (todo)
        delete todo;
    if (weekly)
        delete weekly;
    if (history)
        delete history;
    if (priority)
        delete priority;
}

template <class T>
Todo<T>* TaskManager<T>::getTodo()
{
    return todo;
}

template <class T>
WeeklyTasks<T>* TaskManager<T>::getWeekly()
{
    return weekly;
}

template <class T>
PriorityList<T>* TaskManager<T>::getPriority()
{
    return priority;
}

template <class T>
History<T>* TaskManager<T>::getHistory()
{
    return history;
}

template <class T>
bool TaskManager<T>::newTask(const Task<T>* newTask)
{
    return todo->addTask(newTask);
}

template <class T>
void TaskManager<T>::setWeeklyTasks()
{
    weekly = new WeeklyTasks<T>;
    Task<T>* taskPtr = todo->getHead();
    while (taskPtr)
    {
        if (taskPtr->getRepeat())
        {
            Task<T>* temp = taskPtr;
            taskPtr = taskPtr->getNext();
            weekly->addTask(temp);
            todo->removeTask(temp);
        }
        else
            taskPtr = taskPtr->getNext();
    }
}

template <class T>
void TaskManager<T>::setPriority()
{
    priority = new PriorityList<T>;
    Task<T>* taskPtr = todo->getHead();
    int counter = 0;
    while (taskPtr)
    {
        if (!taskPtr->getRepeat())
            counter++;
        taskPtr = taskPtr->getNext();
    }
    for (int i = 0; i < counter; i++)
    {
        Task<T>* lowest = NULL;
        taskPtr = todo->getHead();
        while (taskPtr)
        {
            if ((!lowest || (lowest && taskPtr->getPriority() < lowest->getPriority())) && !taskPtr->getRepeat())
                lowest = taskPtr;
            taskPtr = taskPtr->getNext();
        }
        priority->addTask(lowest);
        todo->removeTask(lowest);
    }
}

template <class T>
std::string TaskManager<T>::doWeekly(int cycles)
{
    return weekly->doTasks(cycles);
}

template <class T>
std::string TaskManager<T>::doPriority(int numTasks)
{
    if (!priority)
        return "Priority Queue Empty";
    history = new History<T>;
    Task<T>* taskPtr = priority->getTail();
    for  (int i = 0; i < numTasks && i < priority->getNumTasks(); i++)
    {
        history->addTask(taskPtr);
        taskPtr = taskPtr->getPrev();
    }
    return priority->doNTasks(numTasks);
}

template <class T>
std::string TaskManager<T>::undoTasks(bool all)
{
    if (!history)
        return "Nothing to Undo";
    if (!priority)
        priority = new PriorityList<T>;
    std::string output = history->undoLatest();
    if (all)
        while (history->getHead())
            output += history->undoLatest();
    return output;
}   

#endif