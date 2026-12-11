#pragma once

#include<exception>
#include<string>
/*
 Ierarhia de exceptii :
  Daca avem date gresite sau un job prea mare atunci
  nu mai intoarcem coduri de eroare , ci dam throw unui
  obiect exceptie.

  exceptia urca automat prin apelurile de functii pana la primul
  catch potrivit;
  PROPAGAREA exceptiei

  std:: exception - clasa din biblioteca
        |
    SimException - baza noastra; tine mesajul exceptiei
        |
    are { InvalidJob, JobTooBig Duplicate InvalidInput }

Avem o ierarhie. De ce? pt ca in catch(const SimException& e)
prindem ORICE exceptie derivata ( upcasting in catch: o referinta
la baza prinde si ob derivate
 */
class SimException:public std::exception
{
private:
    std::string message_;

public:
    explicit SimException(std::string message);
    const char* what() const noexcept override;
};
// date invalide ptr job ( daca nu exista gpu uri(gpu<=0) sau nu exista tick uri(<=0) sau avem un tip de date necunoscut)
class InvalidJobException: public SimException  {
public:
    explicit InvalidJobException(const std::string& details);
};

//Daca un job cere mai multe gpu uri decat are clusterul IN TOTAl, nu ar porni niciodata

class JobTooBigException: public SimException {
public:
    JobTooBigException(const std::string& jobName, int needed, int available);
};

//daca exista deja in coada/ in rulare cu un job de acelasi nume
class DuplicateJobException: public SimException {
public:
    explicit DuplicatejobException(const std::string& jobName);
};

// daca user ul scrie ceva ce nu se poate citi
// spre ex litere in loc de un numar si optiuni inexistente

class InvalidInputException: public SimException {
public:
    explicit InvalidInputException(const std::string& details);
};

