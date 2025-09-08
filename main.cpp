#include "manager.h"
#include <iostream>

using namespace std;

void taskClassTesting()
{
    Task<string> essay(0, "Write essay", false, "Once upon a time...");
    Task<string> businessProposal(1, "Business proposal", false, "Complete proposal details");
    Task<double> uniDrive(0, "Drive to university", true, 45.3);
    Task<string> copyOfEssay(essay);
    essay.setNext(&businessProposal);
    businessProposal.setPrev(&essay);
    cout << "Priority: " << essay.getPriority() << " Descriprion: " << essay.getDescription() << " Repeat: " << essay.getRepeat() << " Data: " << essay.getData() << endl;
    cout << "Priority: " << copyOfEssay.getPriority() << " Descriprion: " << copyOfEssay.getDescription() << " Repeat: " << copyOfEssay.getRepeat() << " Data: " << copyOfEssay.getData() << endl;
    cout << "Priority: " << uniDrive.getPriority() << " Descriprion: " << uniDrive.getDescription() << " Repeat: " << uniDrive.getRepeat() << " Data: " << uniDrive.getData() << endl;
    cout << "Priority: " << businessProposal.getPriority() << " Descriprion: " << businessProposal.getDescription() << " Repeat: " << businessProposal.getRepeat() << " Data: " << businessProposal.getData() << endl;
    cout << "Priority: " << essay.getNext()->getPriority() << " Descriprion: " << essay.getNext()->getDescription() << " Repeat: " <<essay.getNext()->getRepeat() << " Data: " << essay.getNext()->getData() << endl;
    cout << "Priority: " << businessProposal.getPrev()->getPriority() << " Descriprion: " << businessProposal.getPrev()->getDescription() << " Repeat: " << businessProposal.getPrev()->getRepeat() << " Data: " << businessProposal.getPrev()->getData() << endl;
    cout << "Essay == BusinessProposal: " << (essay == businessProposal) << endl;
    cout << "Essay == Copy of essay: " << (essay == copyOfEssay) << endl;
}

void toDoClassTesting()
{
    Task<string> essay(0, "Write essay", false, "Once upon a time...");
    Task<string> businessProposal(1, "Business proposal", false, "Complete proposal details");
    Task<double> uniDrive(0, "Drive to university", true, 45.3);
    Task<double> gymDrive(0, "Drive to gym", true, 1.8);
    Todo<string> ALLToDo;
    Todo<double> tripsToComplete;
    Task<string> copyOfEssay(essay);
    ALLToDo.addTask(&essay);
    ALLToDo.addTask(&businessProposal);
    ALLToDo.addTask(&copyOfEssay);
    tripsToComplete.addTask(&uniDrive);
    tripsToComplete.addTask(&gymDrive);
    ALLToDo.removeTask(&copyOfEssay);
    Task<string>* head = ALLToDo.getHead();
    Task<double>* tail = tripsToComplete.getTail();
    Task<string>* ALLFind = ALLToDo.findTask(0);
    Task<double>* tripsFind = tripsToComplete.findTask("Drive to gym");
    cout << "ALL to do list:" << endl;
    cout << ALLToDo.doTasks();
    cout << "Trips to complete:" << endl;
    cout << tripsToComplete.doTasks();
    cout << "Priority: " << ALLFind->getPriority() << " Descriprion: " << ALLFind->getDescription() << " Repeat: " << ALLFind->getRepeat() << " Data: " << ALLFind->getData() << endl;
    cout << "Priority: " << tripsFind->getPriority() << " Descriprion: " << tripsFind->getDescription() << " Repeat: " << tripsFind->getRepeat() << " Data: " << tripsFind->getData() << endl;
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData() << endl;
    cout << "Priority: " << tail->getPriority() << " Descriprion: " << tail->getDescription() << " Repeat: " << tail->getRepeat() << " Data: " << tail->getData() << endl;
}

void weeklyClassTesting()
{
    Task<string> readBook(0, "Read a book", false, "Diary of a wimpy kid");
    Task<string> watchSeries(1, "Watch a series", true, "Breaking Bad");
    Task<string> essay(2, "Write essay", false, "Once upon a time...");
    Task<string> businessProposal(3, "Business proposal", false, "Complete proposal details");
    Task<string> email(4, "Send email", false, "Send an email to HOA");
    Task<double> checkTheBands(0, "Drive to university", true, 83678.23);
    Task<double> walkSteps(1, "Walk 6000 steps", true, 6000);
    WeeklyTasks<string> entertainment;
    WeeklyTasks<double> health;
    entertainment.addTask(&email);
    entertainment.addTask(&readBook);
    entertainment.addTask(&businessProposal);
    entertainment.addTask(&essay);
    entertainment.addTask(&watchSeries);
    Task<string>* head = entertainment.getTail()->getNext();
    Task<string>* tail = entertainment.getTail();
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData() << endl;
    cout << "Priority: " << head->getNext()->getPriority() << " Descriprion: " << head->getNext()->getDescription() << " Repeat: " << head->getNext()->getRepeat() << " Data: " << head->getNext()->getData() << endl;
    cout << "Priority: " << head->getNext()->getNext()->getPriority() << " Descriprion: " << head->getNext()->getNext()->getDescription() << " Repeat: " << head->getNext()->getNext()->getRepeat() << " Data: " << head->getNext()->getNext()->getData() << endl;
    cout << "Priority: " << head->getNext()->getNext()->getNext()->getPriority() << " Descriprion: " << head->getNext()->getNext()->getNext()->getDescription() << " Repeat: " << head->getNext()->getNext()->getNext()->getRepeat() << " Data: " << head->getNext()->getNext()->getNext()->getData() << endl;
    cout << "Priority: " << head->getNext()->getNext()->getNext()->getNext()->getPriority() << " Descriprion: " << head->getNext()->getNext()->getNext()->getNext()->getDescription() << " Repeat: " << head->getNext()->getNext()->getNext()->getNext()->getRepeat() << " Data: " << head->getNext()->getNext()->getNext()->getNext()->getData() << endl;
    cout << "Priority: " << tail->getPriority() << " Descriprion: " << tail->getDescription() << " Repeat: " << tail->getRepeat() << " Data: " << tail->getData() << endl;
    cout << "Head == Tail->next: " << (head == tail->getNext()) << endl;
    health.addTask(&checkTheBands);
    health.addTask(&walkSteps);
    cout << "Entertainment:" << endl;
    cout << entertainment.doTasks();
    cout << "Health:" << endl;
    cout << health.doTasks(3);
    entertainment.removeTask(&businessProposal);
    entertainment.removeTask(&essay);
    entertainment.removeTask(&email);
    cout << "Entertainment after removing tasks:" << endl;
    cout << entertainment.doTasks();
    cout << "Number of tasks for entertainment:" << endl;
    cout << entertainment.getNumTasks() << endl;
}

void historyClassTesting()
{
    Task<string> readBook(0, "Read a book", false, "Diary of a wimpy kid");
    Task<string> watchSeries(1, "Watch a series", true, "Breaking Bad");
    Task<string> essay(2, "Write essay", false, "Once upon a time...");
    Task<string> businessProposal(3, "Business proposal", false, "Complete proposal details");
    Task<string> email(4, "Send email", false, "Send an email to HOA");
    History<string> myHistory;
    myHistory.addTask(&readBook);
    myHistory.addTask(&watchSeries);
    myHistory.addTask(&essay);
    myHistory.addTask(&businessProposal);
    myHistory.addTask(&email);
    cout << myHistory.getNumTasks() << endl;
    Task<string>* removed = myHistory.removeTask();
    cout << "Priority: " << removed->getPriority() << " Descriprion: " << removed->getDescription() << " Repeat: " << removed->getRepeat() << " Data: " << removed->getData() << endl;
    delete removed;
    Task<string>* head = myHistory.getHead();
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData() << endl;
    cout << myHistory.undoLatest() << endl;
    cout << myHistory.doTasks();
}

void priorityClassTesting()
{
    Task<string> readBook(0, "Read a book", false, "Diary of a wimpy kid");
    Task<string> watchSeries(1, "Watch a series", true, "Breaking Bad");
    Task<string> essay(2, "Write essay", false, "Once upon a time...");
    Task<string> businessProposal(3, "Business proposal", false, "Complete proposal details");
    Task<string> email(4, "Send email", false, "Send an email to HOA");
    PriorityList<string> priorities;
    priorities.addTask(&watchSeries);
    priorities.addTask(&readBook);
    priorities.addTask(&businessProposal);
    priorities.addTask(&essay);
    priorities.addTask(&email);
    cout << "Number of tasks: " << priorities.getNumTasks() << endl;
    Task<string>* head = priorities.getHead();
    Task<string>* tail = priorities.getTail();
    cout << "Priority: " << priorities.getHead()->getPriority() << " Descriprion: " << priorities.getHead()->getDescription() << " Repeat: " << priorities.getHead()->getRepeat() << " Data: " << priorities.getHead()->getData() << endl;
    cout << "Priority: " << priorities.getHead()->getNext()->getPriority() << " Descriprion: " << priorities.getHead()->getNext()->getDescription() << " Repeat: " << priorities.getHead()->getNext()->getRepeat() << " Data: " << priorities.getHead()->getNext()->getData() << endl;
    cout << "Priority: " << priorities.getHead()->getNext()->getNext()->getPriority() << " Descriprion: " << priorities.getHead()->getNext()->getNext()->getDescription() << " Repeat: " << priorities.getHead()->getNext()->getNext()->getRepeat() << " Data: " << priorities.getHead()->getNext()->getNext()->getData() << endl;
    cout << "Priority: " << priorities.getHead()->getNext()->getNext()->getNext()->getPriority() << " Descriprion: " << priorities.getHead()->getNext()->getNext()->getNext()->getDescription() << " Repeat: " << priorities.getHead()->getNext()->getNext()->getNext()->getRepeat() << " Data: " << priorities.getHead()->getNext()->getNext()->getNext()->getData() << endl;
    cout << "Priority: " << priorities.getHead()->getNext()->getNext()->getNext()->getNext()->getPriority() << " Descriprion: " << priorities.getHead()->getNext()->getNext()->getNext()->getNext()->getDescription() << " Repeat: " << priorities.getHead()->getNext()->getNext()->getNext()->getNext()->getRepeat() << " Data: " << priorities.getHead()->getNext()->getNext()->getNext()->getNext()->getData() << endl;
    // cout << "Priority: " << priorities.getHead()->getPrev()->getPriority() << " Descriprion: " << priorities.getHead()->getPrev()->getDescription() << " Repeat: " << priorities.getHead()->getPrev()->getRepeat() << " Data: " << priorities.getHead()->getPrev()->getData() << endl;
    cout << "Priority: " << priorities.getTail()->getPriority() << " Descriprion: " << priorities.getTail()->getDescription() << " Repeat: " << priorities.getTail()->getRepeat() << " Data: " << priorities.getTail()->getData() << endl;
    // cout << "Priority: " << priorities.getTail()->getNext()->getPriority() << " Descriprion: " << priorities.getTail()->getNext()->getDescription() << " Repeat: " << priorities.getTail()->getNext()->getRepeat() << " Data: " << priorities.getTail()->getNext()->getData() << endl;
    priorities.removeTask();
    cout << priorities.doNTasks(2) << endl;
    cout << priorities.doTasks() << endl;
}

void taskManagerClassTesting()
{
    TaskManager<int> manager("tasks.txt");
    Todo<int>* todo = manager.getTodo();
    cout << "To do testing:" << endl;
    cout << todo->doTasks() << endl;
    Task<int>* head = todo->getHead();
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData()  << "\n" << endl;
    cout << "Priority testing:" << endl;
    manager.undoTasks(false);
    cout << manager.doPriority(3) << endl;
    manager.setPriority();
    PriorityList<int>* priority = manager.getPriority();
    head = priority->getHead();
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData()  << "\n" << endl;
    cout << manager.doPriority(3) << endl;
    cout << manager.undoTasks(false) << endl;
    cout << manager.undoTasks(true) << endl;
    cout << "Weekly testing:" << endl;
    manager.setWeeklyTasks();
    WeeklyTasks<int>* weekly = manager.getWeekly();
    head = weekly->getTail()->getNext();
    cout << "Priority: " << head->getPriority() << " Descriprion: " << head->getDescription() << " Repeat: " << head->getRepeat() << " Data: " << head->getData()  << "\n" << endl;
    cout << manager.doWeekly(4) << endl;
}

int main()
{
    cout << "\nTask Class Testing" << endl;
    taskClassTesting();
    cout << "\nTodo Class Testing" << endl;
    toDoClassTesting();
    cout << "\nWeekly Class Testing" << endl;
    weeklyClassTesting();
    cout << "\nHistory Class Testing" << endl;
    historyClassTesting();
    cout << "\nPriorityList Class Testing" << endl;
    priorityClassTesting();
    cout << "\nTask manager Class Testing" << endl;
    taskManagerClassTesting();
    
    return 0;
}