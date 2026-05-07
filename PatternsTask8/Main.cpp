#include <iostream>
#include <string>

using namespace std;

// Chain of Responsibility

class CheckSystem
{
protected:
    CheckSystem* nextStep = nullptr;

public:
    virtual ~CheckSystem() {}

    void setNext(CheckSystem* next)
    {
        nextStep = next;
    }

    virtual void process(string client,
        double rating,
        double salary,
        double loan,
        int age)
    {
        if (nextStep != nullptr)
        {
            nextStep->process(client,
                rating,
                salary,
                loan,
                age);
        }
    }
};

class AgeCheck : public CheckSystem
{
public:
    void process(string client,
        double rating,
        double salary,
        double loan,
        int age) override
    {
        if (age < 21)
        {
            cout << client
                << " rejected: age limit\n";
        }
        else
        {
            nextStep->process(client,
                rating,
                salary,
                loan,
                age);
        }
    }
};

class RatingCheck : public CheckSystem
{
public:
    void process(string client,
        double rating,
        double salary,
        double loan,
        int age) override
    {
        if (rating < 600)
        {
            cout << client
                << " rejected: low credit rating\n";
        }
        else
        {
            nextStep->process(client,
                rating,
                salary,
                loan,
                age);
        }
    }
};

class LoanCheck : public CheckSystem
{
public:
    void process(string client,
        double rating,
        double salary,
        double loan,
        int age) override
    {
        if (loan > salary * 0.4)
        {
            cout << client
                << " rejected: loan is too large\n";
        }
        else
        {
            nextStep->process(client,
                rating,
                salary,
                loan,
                age);
        }
    }
};

class Approved : public CheckSystem
{
public:
    void process(string client,
        double rating,
        double salary,
        double loan,
        int age) override
    {
        cout << "Application approved for "
            << client << "!\n";
    }
};

int main()
{
    CheckSystem* step1 = new AgeCheck();
    CheckSystem* step2 = new RatingCheck();
    CheckSystem* step3 = new LoanCheck();
    CheckSystem* finalStep = new Approved();

    step1->setNext(step2);
    step2->setNext(step3);
    step3->setNext(finalStep);

    cout << "===== CLIENT 1 =====\n";

    step1->process("Olivia",
        450,
        50000,
        12000,
        19);

    cout << endl;

    cout << "===== CLIENT 2 =====\n";

    step1->process("Daniel",
        720,
        70000,
        15000,
        28);

    delete step1;
    delete step2;
    delete step3;
    delete finalStep;

    return 0;
}