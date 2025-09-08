#ifndef HISTORY_CPP
#define HISTORY_CPP
#include "history.h"

template <class T>
History<T>::History(): List<T>(), numTasks(0) {}

template <class T>
History<T>::~History()
{
    if (this->head)
    {
        Task<T>* taskPtr = this->head;    
        while (taskPtr)
        {
            this->head = this->head->getNext(); 
            delete taskPtr;          
            taskPtr = this->head;     
        }
    }
}

template <class T>
int History<T>::getNumTasks()
{
    return numTasks;
}

template <class T>
bool History<T>::addTask(const Task<T>* newTask)
{
    if (!newTask)
        return false;
    Task<T>* toAdd = new Task<T>(*newTask);
    toAdd->setNext(this->head);
    this->head = toAdd;
    numTasks++;
    return true;
}

template <class T>
Task<T>* History<T>::removeTask()
{
    if (!this->head)
        return NULL;
    Task<T>* temp = this->head; 
    this->head = this->head->getNext(); 
    numTasks--;
    return temp; 
}

template <class T>
std::string toStringHistory(const T& data)
{
    std::ostringstream convert;
    convert << data;
    return convert.str();
}

template <class T>
std::string History<T>::undoLatest()
{
    std::stringstream output;
    Task<T>* undo = removeTask();
    if (undo)
        output << "Task: " << undo->getDescription() << " Priority: " << undo->getPriority() << " Data: " + toStringHistory(undo->getData()) << " UNDID\n";
    delete undo;
    return output.str();
}

template <class T>
std::string History<T>::doTasks()
{
    std::string output = "";
    while (this->head)
        output += undoLatest();  
    return output;       
}

#endif