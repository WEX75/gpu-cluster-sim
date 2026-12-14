#pragma once

#include<iosfwd>
#include<memory>
#include<string>

/*
 Job= o cerere de a folosi Gpu ul
 Cererea este in genul:
    Vreau N Gpu uri, M tickuri

Clasa este ABSTRACTA - are functiile virtuale pure, '=0'
- nu putem scrie Job j ci  cream doar derivatele:
                Derivatele
                    |
{TrainingJob, InferenceJob, BatchJob}

Putem tine pointer/ referinta la Job pentru a arata spre o derivata
( UPCAST ), apelurile virtuale merg in fucntia derivatei ( late bindingul)

In acest header avem constr de init, supraincarcat, copy constructor
operator=, destructor, op<< , op>> , op< , op==

Regula de copiere aleasa:
    ->un job copiat inseamna o NOUA rulare a aceleiasi configuratii

    -> copiem numele, gpu urile durata si prioritate

    -> nu copiem istoria (ex. cat ruleaza/ cat asteapta) dar vrem sa o resetam

    -> constr de copiere da un ID nou ( obiect nou= id nou)

    -> operator= pastreaza ID ul obiectului din stanga (exista deja)
 */


class Job {
private:
    static int nextId_;

    int id_;
    std::string name_;
    int gpusNeeded_;
    int duration_; //tick uri ce tb sa ruleze in total
    int priority_; // 0..10 mai mare= mai important
    int remaining_; // cate tick uri mai trebuie sa ruleze
    int submittedAt_; // tick-ul la care a intrat (ult data) in coada
    int totalWait_; // cat a stat in total la coada

    // daca datele sunt gresite atunci avem InvalidJobException daaca sunt gresite;
    // o apelam din cosntr( nu e virtual)
    void validate() const;


public:
    Job();  //constructor initializare ~ implicit
    Job(std::string name, int gpusNeeded, int duration, int priority);
    //    |
    //    V
    // constructor supraincarcat
    Job(const Job& other); // constr copiere
    Job operator=(const Job& other);    //op= de copiere;

    //destr virtual: obligatoriu daca stergem derivate prin pointer la baza

   // (unique_ptr<Job> - tine un TrainingJob, fara virtual se apeleaza doar ~Job()
    // nu si ~TrainingJob() -> undefined behaviour


    virtual ~Job();

    // functii virtuale pure: fiecare derivata trebuie sa le scrie
    //============================================================
    // clone() ~ copiere polimorifca.
    // Daca avem un Job* si nu stim tipul atunci:
    // clone() apeleaza constructorul de copiere al tipului real;

    virtual std::unique_ptr<Job> clone() const=0;
    virtual std::string type() const=0; // ptr tema 1
    virtual double estimatedCost() const=0; //T2

    //fctii virtuale dar NU pure: o implementare implicita
    // suprascriem doar prin InferenceJob

    virtual bool isUrgent() const;//T3

    // print / read sunt virtuale ca operator<< / op>> (primec Job&)
    // sa afiseze / citeasca si campurile derivatei;

    virtual void print(std::ostream& os) const;
    virtual void read(std::istream& is) const;

    // op supraincarcat ca Functie MEMBRA -> compara prioritatile
    // folosit de priority policy
    bool operator< ( const Job& other) const;

    // !~ simulare ~!
    void markSubmitted(int tick); // jobul intra in coada la tick ul dat
    void recordStart(int tick); // job porneste si adunam cat a a asteptat
    void runOneTick(); // mai ruleaza un tick
    bool isFinished() const;

    //getteri (date private, doar le citim)
    int id() const;
    const std::string& nume() const;
    int gpusNeeded() const;
    int duration() const;
    int remaining() const;
    int submittedAt() const;

    int totalWait() const;
};

std::ostream& operator<<(std::ostream& os, const Job& job);
std::istream& operator>>(std::istream& is, Job& job);

// op supraincarcat ca functie non membra ~ foloseste doar gtteri si NU este friend
// 2 joburi sunt aceleasi daca au aceleasi numbe, folosim op== la detectarea duplicatelor
bool operator==(const Job& a, const Job& b);