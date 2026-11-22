# CPP Module 05 — Ghid Complet și Explicații Pas cu Pas (Nivel Începător)

Acest ghid este scris special pentru cineva care programează de **mai puțin de o lună**. Fiecare concept nou este explicat simplu, cu exemple din viața reală, apoi legat direct de codul din proiect.

---

## 0. Mic dicționar de pornire (10 lucruri de știut înainte să citești codul)

1. **Clasă vs. Obiect:**
   * O **clasă** (de ex. `Bureaucrat`) este o *schiță* sau un *formular gol*. Ea spune ce informații va avea un birocrat și ce acțiuni poate face.
   * Un **obiect** (de ex. `Bureaucrat alice("Alice", 3);`) este un birocrat real, creat în memorie după acea schiță.
2. **Fișiere `.hpp` vs. `.cpp`:**
   * În **`.hpp`** (header) scriem *cuprinsul*: numele clasei, variabilele ei și lista funcțiilor (fără codul din interiorul lor).
   * În **`.cpp`** scriem *codul efectiv* al funcțiilor.
   * **Regulă strictă în Modulul 05:** Nu ai voie să scrii codul funcțiilor în `.hpp` (altfel nota e 0).
3. **`#ifndef / #define / #endif` (Include Guards):**
   * Cele 3 linii de la începutul și sfârșitul fiecărui `.hpp` împiedică compilatorul să citească din greșeală același fișier de două ori.
4. **`private`, `protected`, `public`:**
   * `public:` — oricine din program poate folosi acele funcții.
   * `private:` — doar funcțiile din interiorul clasei respective pot atinge acele variabile (protecție împotriva greșelilor).
   * `protected:` — ca `private`, dar și clasele „copil” (care moștenesc clasa) au acces.
5. **`const` (constant):**
   * O variabilă `const` este „bătută în cuie” din clipa în care se naște obiectul; nu o mai poți modifica niciodată.
   * Când pui `const` la finalul unei funcții (ex. `int getGrade() const;`), îi promiți compilatorului că acea funcție doar *citește* datele, nu le schimbă.
6. **Referință (`&`) vs. Pointer (`*`):**
   * O **referință** (`const Bureaucrat& b`) este o *poreclă* pentru un obiect care deja există — nu face o copie inutilă și nu poate fi niciodată goală (`NULL`).
   * Un **pointer** (`AForm* f`) este o variabilă care ține *adresa de memorie* a unui obiect (ca adresa de pe un plic). Un pointer **poate** fi `NULL` (adică nu indică spre nimic).
7. **`new` și `delete` (Memoria Heap):**
   * Când creezi un obiect cu `new`, el rămâne în memorie până când îl ștergi tu manual cu `delete`.
   * Dacă uiți de `delete`, apare un **memory leak** (memorie blocată inutil), ceea ce pică evaluarea.
8. **Orthodox Canonical Form (OCF):**
   * Regulă obligatorie pentru aproape toate clasele din C++02–09: fiecare clasă trebuie să aibă 4 funcții speciale:
     1. **Constructor default** — creează un obiect fără parametri;
     2. **Copy constructor** — creează un obiect nou clonând alt obiect;
     3. **Operator de atribuire (`operator=`)** — copiază datele dintr-un obiect în alt obiect *care există deja*;
     4. **Destructor (`~NumeClasa()`)** — face curățenie când obiectul este distrus.
9. **Excepții (`try`, `throw`, `catch`):**
   * `throw` = tragi semnalul de alarmă când se întâmplă ceva ilegal (ex. gradul `0` sau `200`).
   * `try { ... }` = „încearcă să execuți codul acesta”.
   * `catch (std::exception& e) { ... }` = „dacă a sunat alarma în `try`, oprește-te, prinde eroarea aici și afișează mesajul `e.what()` fără să crape programul”.
10. **Moștenire și Clasă Abstractă (`virtual` și `= 0`):**
    * Când mai multe clase seamănă (toate sunt formulare), punem părțile comune într-o clasă „părinte” (`AForm`), iar clasele „copil” (`ShrubberyCreationForm` etc.) le moștenesc automat.
    * O **clasă abstractă** este un părinte „incomplet” (are cel puțin o funcție cu `= 0`). Nu poți crea direct un obiect `AForm`, ci doar obiecte din clasele copil.

---

## 1. Reguli generale ale Modulului 05

* Compilare obligatorie cu: `c++ -Wall -Wextra -Werror -std=c++98`.
* **Interzis:** C++11+, containere STL (`vector`, `list`, `map`), `<algorithm>`, funcții C (`printf`, `malloc`, `free`), `using namespace std;`, cuvântul `friend`.
* **Atenție la predare:** în repository-ul Git urci doar folderele `ex00/`, `ex01/`, `ex02/`, `ex03/` (fără folderul `docs/`).

---

## 2. Ex00: `Bureaucrat` — Primul birocrat și primele excepții

### Ce trebuie să facă exercițiul
Trebuie să construiești o clasă `Bureaucrat` care reprezintă un funcționar:
1. Are un **nume constant** (`_name`) — nu se poate schimba după creare.
2. Are un **grad** (`_grade`) între **`1` (cel mai înalt rang / șeful suprem)** și **`150` (cel mai mic rang)**.
3. Dacă încerci să creezi un birocrat cu un grad mai mic de `1` (ex. `0`, `-5`) → aruncă `Bureaucrat::GradeTooHighException`.
4. Dacă încerci să creezi un birocrat cu un grad mai mare de `150` (ex. `151`, `999`) → aruncă `Bureaucrat::GradeTooLowException`.
5. Are funcții de citire: `getName()` și `getGrade()`.
6. Are funcții de modificare a gradului: `incrementGrade()` (promovare) și `decrementGrade()` (retrogradare). **Atenție:** promovarea de la gradul `3` înseamnă gradul `2` (scădem 1 ca să urcăm spre `1`!). Dacă depășesc limitele `1..150`, aruncă aceleași excepții.
7. Excepțiile trebuie să poată fi prinse cu `catch (std::exception & e)`.
8. Când scrii `std::cout << birocrat;`, afișează exact: `<name>, bureaucrat grade <grade>.`

### Explicație pas cu pas a codului

#### A. `Bureaucrat.hpp`
* **Atributele sunt `private:`:**
  ```cpp
  const std::string _name;
  int               _grade;
  ```
  Le ascundem în `private` ca nimeni din `main.cpp` să nu poată scrie `bob._grade = -50;` ocolind verificările noastre.
* **Clasele de excepții imbricate (în interiorul lui `Bureaucrat`):**
  ```cpp
  class GradeTooHighException : public std::exception
  {
      public:
          virtual const char* what() const throw();
  };
  ```
  * `: public std::exception` face ca excepția noastră să fie un tip de `std::exception`. Astfel, orice `catch (std::exception& e)` o poate prinde.
  * `what()` returnează textul care explică eroarea.
  * `const throw()` (obligatoriu în C++98) îi spune compilatorului că funcția `what()` nu va arunca ea însăși o excepție.
  * Enunțul precizează clar că **clasele de excepții NU trebuie scrise în forma OCF**.

#### B. `Bureaucrat.cpp`
* **Constructorul parametrizat + lista de inițializare:**
  ```cpp
  Bureaucrat::Bureaucrat(const std::string& name, int grade) : _name(name), _grade(grade)
  {
      if (grade < 1)
          throw Bureaucrat::GradeTooHighException();
      if (grade > 150)
          throw Bureaucrat::GradeTooLowException();
  }
  ```
  * Deoarece `_name` este `const`, nu putem scrie `_name = name;` între acolade `{ }`. Trebuie inițializat obligatoriu după `:` (în *lista de inițializare*), chiar în momentul creării obiectului.
  * Dacă `grade` nu este între `1` și `150`, instrucțiunea `throw` oprește imediat construcția obiectului și trimite excepția spre cel mai apropiat bloc `catch`.

* **Operatorul de atribuire (`operator=`):**
  ```cpp
  Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other)
  {
      if (this != &other)
          this->_grade = other._grade;
      return *this;
  }
  ```
  * `if (this != &other)` ne protejează în caz că cineva scrie `a = a;` (auto-atribuire).
  * Copiem **doar `_grade`**, pentru că `_name` este `const` și C++ nu permite schimbarea lui după creare.

* **Incrementare și decrementare (verificare ÎNAINTE de modificare):**
  ```cpp
  void Bureaucrat::incrementGrade()
  {
      if (this->_grade - 1 < 1)
          throw Bureaucrat::GradeTooHighException();
      this->_grade--;
  }
  ```
  * Verificăm întâi dacă promovarea ar depăși limita `1`. Dacă da, aruncăm excepția și nu modificăm `_grade` — astfel birocratul rămâne într-o stare validă (`1`), nu ajunge la `0`.
  * La `decrementGrade()` verificăm `if (this->_grade + 1 > 150)` și abia apoi facem `this->_grade++`.

* **Operatorul `<<`:**
  ```cpp
  std::ostream& operator<<(std::ostream& os, const Bureaucrat& bureaucrat)
  {
      os << bureaucrat.getName() << ", bureaucrat grade " << bureaucrat.getGrade() << ".";
      return os;
  }
  ```
  Este o funcție normală în afara clasei (fără `friend`, care e interzis!). Folosește gettere publice și returnează `os` ca să putem înlănțui afișări de tipul `std::cout << b1 << std::endl;`.

---

## 3. Ex01: `Form` — Formularele și semnarea lor

### Ce trebuie să facă exercițiul
Păstrăm `Bureaucrat` din `ex00` și adăugăm o clasă nouă `Form`:
1. Are 4 atribute **strict `private` (NU `protected`)**:
   * `_name` (`const std::string`) — numele formularului;
   * `_isSigned` (`bool`) — dacă a fost semnat sau nu (la început este mereu `false`);
   * `_gradeToSign` (`const int`) — gradul necesar pentru a-l semna;
   * `_gradeToExecute` (`const int`) — gradul necesar pentru a-l executa.
2. Ambele grade trebuie să fie între `1` și `150`; altfel se aruncă `Form::GradeTooHighException` sau `Form::GradeTooLowException`.
3. Are gettere pentru toate cele 4 atribute și un `operator<<` care afișează toată starea formularului.
4. `Form::beSigned(const Bureaucrat& bureaucrat)` — schimbă `_isSigned` în `true` dacă birocratul are un grad suficient de bun (`<= _gradeToSign`). Altfel aruncă `Form::GradeTooLowException`.
5. `Bureaucrat::signForm(Form& form)` — încearcă să semneze formularul apelând `form.beSigned(*this)`.
   * La succes afișează: `<bureaucrat> signed <form>`
   * La eșec afișează: `<bureaucrat> couldn't sign <form> because <reason>.`

### Explicație pas cu pas a codului

1. **Evitarea buclei de `#include` (Forward Declaration):**
   * `Bureaucrat.hpp` are nevoie să știe că există un tip `Form` (pentru `void signForm(Form& form) const;`).
   * `Form.hpp` are nevoie să știe că există un tip `Bureaucrat` (pentru `void beSigned(const Bureaucrat& bureaucrat);`).
   * Dacă cele două `.hpp`-uri s-ar include reciproc (`#include`), compilatorul ar intra într-o buclă infinită.
   * **Soluția:** scriem `class Form;` în `Bureaucrat.hpp` și `class Bureaucrat;` în `Form.hpp`. Asta se numește *forward declaration* („declarație în avans”) și îi ajunge compilatorului cât timp folosim doar referințe (`&`) sau pointeri (`*`). Abia în `.cpp` includem efectiv fișierele `.hpp`.

2. **Logica din `Form::beSigned()`:**
   ```cpp
   void Form::beSigned(const Bureaucrat& bureaucrat)
   {
       if (bureaucrat.getGrade() > this->_gradeToSign)
           throw Form::GradeTooLowException();
       this->_isSigned = true;
   }
   ```
   * Atenție la semnul `>`! Dacă formularul cere gradul `50`, un birocrat cu gradul `70` are un număr mai mare, deci un rang **mai slab** → `70 > 50` e adevărat → aruncăm excepția!
   * Un birocrat cu gradul `50` (exact egal) sau `10` (mai bun) trece de verificare și semnează formularul.

3. **Cum comunică `Bureaucrat::signForm()` cu `Form::beSigned()`:**
   ```cpp
   void Bureaucrat::signForm(Form& form) const
   {
       try
       {
           form.beSigned(*this);
           std::cout << this->_name << " signed " << form.getName() << std::endl;
       }
       catch (std::exception& e)
       {
           std::cout << this->_name << " couldn't sign " << form.getName()
               << " because " << e.what() << "." << std::endl;
       }
   }
   ```
   * `*this` este obiectul `Bureaucrat` curent pe care s-a apelat `signForm`.
   * Dacă `beSigned(*this)` aruncă excepția, linia cu `signed` este sărită și programul intră automat în `catch`, afișând motivul returnat de `e.what()`.

---

## 4. Ex02: `AForm` și cele 3 formulare concrete

### Ce trebuie să facă exercițiul
Acum formularele chiar execută acțiuni reale!
1. Clasa `Form` se redenumește în **`AForm`** (`A` = Abstract) și devine **clasă abstractă**. Toate atributele ei rămân `private` în `AForm`.
2. Adăugăm **3 clase concrete** care moștenesc `AForm`. Fiecare primește **un singur parametru** în constructor — `target` (ținta acțiunii):
   * **`ShrubberyCreationForm`** — semnare `145`, execuție `137`: creează fișierul `<target>_shrubbery` și scrie în el arbori ASCII.
   * **`RobotomyRequestForm`** — semnare `72`, execuție `45`: face zgomote de bormașină și anunță în 50% din cazuri că `<target>` a fost robotomizat cu succes, iar în 50% că a eșuat.
   * **`PresidentialPardonForm`** — semnare `25`, execuție `5`: anunță că `<target>` a fost grațiat de Zaphod Beeblebrox.
3. Adăugăm `AForm::execute(Bureaucrat const & executor) const`: verifică dacă formularul **este semnat** și dacă **gradul executorului este suficient de mare**; altfel aruncă o excepție. Dacă totul e OK, execută acțiunea formularului.
4. Adăugăm `Bureaucrat::executeForm(AForm const & form) const`: încearcă să execute formularul; afișează `<bureaucrat> executed <form>` sau un mesaj explicit de eroare.

### Explicație pas cu pas a codului

1. **De ce am pus `virtual ~AForm();` (Destructor virtual)?**
   Când ai un pointer de tip părinte către un copil (`AForm* f = new ShrubberyCreationForm("home");`) și faci `delete f;`, cuvântul `virtual` obligă C++ să cheme mai întâi destructorul copilului (`~ShrubberyCreationForm()`) ca să elibereze `_target`, și abia apoi destructorul părintelui (`~AForm()`). Fără `virtual`, ai avea memory leak!

2. **Metoda pur virtuală și design-ul elegant (*Template Method*):**
   În `AForm.hpp`:
   ```cpp
   public:
       void execute(Bureaucrat const & executor) const;
   protected:
       virtual void executeAction() const = 0;
   ```
   * `= 0` face clasa `AForm` **abstractă** — nu mai poți scrie `AForm f(...)`, pentru că un formular generic nu știe ce acțiune să facă.
   * În `AForm::execute()` facem verificările **o singură dată**, pentru toate formularele:
     ```cpp
     void AForm::execute(Bureaucrat const & executor) const
     {
         if (!this->_isSigned)
             throw AForm::FormNotSignedException();
         if (executor.getGrade() > this->_gradeToExecute)
             throw AForm::GradeTooLowException();
         this->executeAction();
     }
     ```
   * Dacă formularul e nesemnat → aruncăm `FormNotSignedException`.
   * Dacă birocratul are grad prea slab → aruncăm `GradeTooLowException`.
   * Dacă ambele condiții trec → apelăm `this->executeAction()`, iar C++ alege automat codul clasei copil reale! Nu trebuie să copiem aceleași `if`-uri în fiecare clasă copil.

3. **Cum lucrează fiecare clasă copil:**
   * **Constructorul:** fiecare copil apelează constructorul părintelui `AForm` în lista de inițializare cu gradele fixe din enunț. De exemplu:
     ```cpp
     PresidentialPardonForm::PresidentialPardonForm(const std::string& target)
         : AForm("PresidentialPardonForm", 25, 5), _target(target)
     {}
     ```
   * **`ShrubberyCreationForm::executeAction()`:**
     * Construiește `std::string filename = this->_target + "_shrubbery";`.
     * Deschide fișierul cu `std::ofstream outfile(filename.c_str());` (`.c_str()` este obligatoriu în C++98 pentru că `ofstream` nu acceptă direct `std::string`).
     * Verifică `if (!outfile.is_open())` ca să trateze eventuale erori de scriere pe disc, apoi scrie copacii ASCII și închide fișierul.
   * **`RobotomyRequestForm::executeAction()`:**
     * Afișează zgomotele de foraj (`* BZZZZZZT... DRRRRRRR... *`).
     * Folosește `static bool seeded = false;` pentru a apela `std::srand(std::time(NULL));` **o singură dată** în toată viața programului (altfel, dacă apelezi `execute` de două ori în aceeași secundă, ar ieși mereu același rezultat).
     * `std::rand() % 2 == 0` dă șansă 50% succes / 50% eșec.
   * **`PresidentialPardonForm::executeAction()`:**
     * Afișează direct `<target> has been pardoned by Zaphod Beeblebrox.`

---

## 5. Ex03: `Intern` — Stagiarii care fabrică formulare

### Ce trebuie să facă exercițiul
Creăm clasa `Intern` (în OCF), care nu are nume și nici grad, dar are o super-putere:
1. `AForm* makeForm(const std::string& formName, const std::string& target);`
   * Primește numele unui formular (`"shrubbery creation"`, `"robotomy request"`, `"presidential pardon"`) și o țintă (ex. `"Bender"`).
   * Alocă formularul potrivit cu `new`, afișează `Intern creates <form>` și returnează pointerul `AForm*`.
   * Dacă numele nu există, afișează un mesaj clar de eroare și returnează `NULL`.
2. **Regulă critică:** Este **interzis** să folosești un lanț de `if / else if / else`. Trebuie folosit un **array de pointeri la funcții membre**.

### Explicație pas cu pas a codului (analogia cu „Meniul cu 3 butoane”)

Imaginează-ți un automat cu 3 butoane:
* Poziția `0`: eticheta `"shrubbery creation"` → funcția `createShrubbery`
* Poziția `1`: eticheta `"robotomy request"` → funcția `createRobotomy`
* Poziția `2`: eticheta `"presidential pardon"` → funcția `createPresidential`

1. **Creăm cele 3 funcții ajutătoare private în `Intern`:**
   ```cpp
   AForm* Intern::createShrubbery(const std::string& target) const
   {
       return new ShrubberyCreationForm(target);
   }
   ```
   La fel pentru `createRobotomy` și `createPresidential`. Observă că toate 3 au **exact aceeași semnătură** (primesc `const std::string&` și returnează `AForm*`).

2. **Creăm o „poreclă” (`typedef`) în `Intern.hpp`:**
   ```cpp
   typedef AForm* (Intern::*FormCreator)(const std::string&) const;
   ```
   Acest rând definește tipul `FormCreator`, care înseamnă: *„pointer către o funcție membră a lui `Intern` care primește `const std::string&`, nu modifică `Intern` (`const`) și returnează `AForm*`”*.

3. **Potrivirea prin buclă `for` în `Intern::makeForm()`:**
   ```cpp
   const std::string formNames[3] = {
       "shrubbery creation",
       "robotomy request",
       "presidential pardon"
   };
   const FormCreator creators[3] = {
       &Intern::createShrubbery,
       &Intern::createRobotomy,
       &Intern::createPresidential
   };

   for (int i = 0; i < 3; ++i)
   {
       if (formName == formNames[i])
       {
           std::cout << "Intern creates " << formName << std::endl;
           return (this->*creators[i])(target);
       }
   }
   std::cout << "Intern couldn't create form \"" << formName
       << "\" because it does not exist." << std::endl;
   return NULL;
   ```
   * **Cum citești linia `(this->*creators[i])(target)`?**
     * `creators[i]` scoate din listă adresa funcției potrivite (ex. `&Intern::createRobotomy`).
     * `this->*` îi spune lui C++ să ruleze acea funcție folosind obiectul `Intern` curent (`this`).
     * Parantezele din jurul `(this->*creators[i])` sunt obligatorii pentru că apelul `(target)` are prioritate mai mare decât `->*`.
   * **Atenție la memoria din `main.cpp`:** pentru că `makeForm()` folosește `new`, orice pointer nenul primit trebuie eliberat cu `delete` la finalul lui `main()`!

---

## 6. Cum compilezi și testezi proiectul din terminal

```bash
# Compilare și rulare pentru fiecare exercițiu
cd ex00 && make && ./bureaucrat && cd ..
cd ex01 && make && ./form && cd ..
cd ex02 && make && ./forms && cd ..
cd ex03 && make && ./intern && cd ..

# Verificare memory leaks pe Linux (trebuie să spună: 0 errors, All heap blocks were freed)
valgrind --leak-check=full --show-leak-kinds=all ./ex02/forms
valgrind --leak-check=full --show-leak-kinds=all ./ex03/intern

# Curățare completă înainte de git push
for d in ex00 ex01 ex02 ex03; do (cd "$d" && make fclean && rm -f *_shrubbery); done
```