# CPP Module 05 — Explicații Detaliate Pas cu Pas

> **Notă importantă pentru predare (Vogsphere):**
> Când faci `git push` pe repository-ul 42, încarcă **doar** directoarele `ex00/`, `ex01/`, `ex02/` și `ex03/`. Nu urca folderul `docs/` în repository-ul de evaluare.

---

## Reguli generale respectate în tot modulul

1. **Compilare strictă C++98:** Toate Makefile-urile folosesc `c++ -Wall -Wextra -Werror -std=c++98`.
2. **Nicio implementare în `.hpp`:** Toate metodele (inclusiv `what()` din clasele de excepții) sunt declarate în `.hpp` și definite în `.cpp`.
3. **Include guards & headere independente:** Fiecare `.hpp` are `#ifndef ... / #define ... / #endif` și include strict dependințele proprii (`<string>`, `<iostream>`, `<exception>`).
4. **Fără `using namespace`, fără `friend`, fără STL containers/algorithms, fără funcții C interzise** (`printf`, `malloc`, `free`).
5. **Orthodox Canonical Form (OCF):** Fiecare clasă non-excepție are:
   - Constructor default
   - Constructor de copiere (`Copy Constructor`)
   - Operator de atribuire (`Copy Assignment Operator`)
   - Destructor (`virtual` în ierarhia polimorfică `AForm`)

---

## Ex00: `Bureaucrat` (Excepții și Forma Canonică Ortodoxă)

### Fișiere
- `ex00/Makefile`
- `ex00/Bureaucrat.hpp`
- `ex00/Bureaucrat.cpp`
- `ex00/main.cpp`

### Explicație pas cu pas

1. **Atributele private (`Bureaucrat.hpp`):**
   - `const std::string _name;` — numele este constant, deci poate fi inițializat **doar** în lista de inițializare a constructorilor (`: _name(...)`), nu modificat ulterior.
   - `int _grade;` — gradul valid este în intervalul `[1, 150]`, unde `1` este cel mai înalt rang, iar `150` cel mai mic.

2. **Validarea în constructor (`Bureaucrat.cpp`):**
   ```cpp
   Bureaucrat::Bureaucrat(const std::string& name, int grade) : _name(name), _grade(grade)
   {
       if (grade < 1)
           throw Bureaucrat::GradeTooHighException();
       if (grade > 150)
           throw Bureaucrat::GradeTooLowException();
   }
   ```
   - Dacă gradul este `< 1` (ex. `0`, `-5`), aruncăm `GradeTooHighException`.
   - Dacă gradul este `> 150` (ex. `151`), aruncăm `GradeTooLowException`.
   - Când un constructor aruncă o excepție în C++, obiectul nu este considerat complet construit (destructorul lui nu se apelează), iar controlul sare imediat în cel mai apropiat bloc `catch`.

3. **Operatorul de atribuire `operator=` și membrul `const`:**
   ```cpp
   Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other)
   {
       if (this != &other)
           this->_grade = other._grade;
       return *this;
   }
   ```
   - Deoarece `_name` este `const`, C++ **interzice** reatribuirea lui după construcție. Prin urmare, în `operator=` verificăm self-assignment (`this != &other`) și copiem doar `_grade`.

4. **Logica inversă pentru `incrementGrade()` și `decrementGrade()`:**
   - **Incrementarea** unui grad înseamnă promovare spre `1` (deci `_grade--`). Verificăm `if (this->_grade - 1 < 1)` înainte să modificăm atributul, astfel încât obiectul să rămână într-o stare validă (strong exception guarantee) dacă apare excepția.
   - **Decrementarea** înseamnă retrogradare spre `150` (deci `_grade++`). Verificăm `if (this->_grade + 1 > 150)` înainte să modificăm `_grade`.

5. **Clasele imbricate de excepții:**
   ```cpp
   class GradeTooHighException : public std::exception
   {
       public:
           virtual const char* what() const throw();
   };
   ```
   - Moștenirea publică din `std::exception` permite prinderea polimorfică cu `catch (std::exception& e)`.
   - Specificația `const throw()` este obligatorie în **C++98** (echivalentul lui `noexcept` din C++11), deoarece `std::exception::what()` are exact această semnătură în standardul C++98; fără `throw()`, compilatorul ar da eroare de „looser throw specifier”.
   - Implementarea lui `what()` se află în `Bureaucrat.cpp` pentru a respecta regula 42 („nicio implementare în header”).

6. **Supraincarcarea `operator<<`:**
   - Este o funcție liberă (non-membră, non-`friend`) care folosește getterele `getName()` și `getGrade()` și afișează exact formatul cerut: `<name>, bureaucrat grade <grade>.`

---

## Ex01: `Form` (Interacțiunea între clase și Forward Declarations)

### Fișiere
- `ex01/Makefile`, `ex01/Bureaucrat.{hpp,cpp}`, `ex01/Form.{hpp,cpp}`, `ex01/main.cpp`

### Explicație pas cu pas

1. **Evitarea includerilor circulare (Forward Declarations):**
   - `Bureaucrat.hpp` are nevoie să declare `void signForm(Form& form) const;`.
   - `Form.hpp` are nevoie să declare `void beSigned(const Bureaucrat& bureaucrat);`.
   - Dacă `Bureaucrat.hpp` ar include `Form.hpp` și invers, am crea o dependență circulară. Soluția corectă este **forward declaration**:
     - În `Bureaucrat.hpp`: `class Form;`
     - În `Form.hpp`: `class Bureaucrat;`
   - Includem headerul complet (`#include "Form.hpp"` / `#include "Bureaucrat.hpp"`) doar în fișierele `.cpp`, unde apelăm efectiv metodele lor.

2. **Atributele private din `Form`:**
   - `const std::string _name;`
   - `bool _isSigned;` (inițializat întotdeauna cu `false` la construcție)
   - `const int _gradeToSign;`
   - `const int _gradeToExecute;`
   - Toate sunt **`private`** (nu `protected`), exact cum cere enunțul și fișa de evaluare.

3. **Validarea gradelor în `Form`:**
   - Atât `gradeToSign`, cât și `gradeToExecute` sunt verificate în constructor: `< 1` aruncă `Form::GradeTooHighException`, iar `> 150` aruncă `Form::GradeTooLowException`.

4. **Semnarea formularului (`beSigned` + `signForm`):**
   - În `Form::beSigned(const Bureaucrat& bureaucrat)`:
     - Condiția de eșec este `bureaucrat.getGrade() > this->_gradeToSign` (un număr mai mare înseamnă un grad mai slab!). Dacă e adevărată, aruncă `Form::GradeTooLowException()`.
     - Altfel, setează `this->_isSigned = true;`.
   - În `Bureaucrat::signForm(Form& form) const`:
     - Apelează `form.beSigned(*this)` în interiorul unui bloc `try / catch (std::exception& e)`.
     - La succes: `<bureaucrat> signed <form>`.
     - La eșec: `<bureaucrat> couldn't sign <form> because <e.what()>.`.

---

## Ex02: `AForm` și Formularele Concrete (Clasă Abstractă & Template Method)

### Fișiere
- `ex02/AForm.{hpp,cpp}`
- `ex02/ShrubberyCreationForm.{hpp,cpp}`
- `ex02/RobotomyRequestForm.{hpp,cpp}`
- `ex02/PresidentialPardonForm.{hpp,cpp}`
- `ex02/Bureaucrat.{hpp,cpp}`, `ex02/main.cpp`, `ex02/Makefile`

### Explicație pas cu pas

1. **De ce `AForm` este abstractă și cum funcționează Template Method Pattern:**
   - În `AForm.hpp`, toate atributele rămân **`private`** în clasa de bază.
   - Adăugăm metoda pur virtuală protejată:
     ```cpp
     protected:
         virtual void executeAction() const = 0;
     ```
   - `= 0` transformă `AForm` într-o **clasă abstractă** (nu poți scrie `AForm f;` — eroare de compilare).
   - Metoda publică `AForm::execute(Bureaucrat const & executor) const` implementează **Template Method Pattern**:
     1. Verifică dacă formularul este semnat (`if (!this->_isSigned) throw FormNotSignedException();`).
     2. Verifică dacă executorul are grad suficient (`if (executor.getGrade() > this->_gradeToExecute) throw GradeTooLowException();`).
     3. Apelează `this->executeAction();`, care prin **polimorfism dinamic (vtable)** execută codul specific clasei derivate.
   - **Avantaj:** Logica de validare este scrisă o singură dată (principiul DRY), fără duplicare în cele 3 subclase!

2. **Destructorul virtual `virtual ~AForm();`:**
   - Esențial! Când ștergem un obiect derivat printr-un pointer la clasa de bază (`AForm* p = new PresidentialPardonForm(...); delete p;`), fără `virtual` la destructorul lui `AForm`, s-ar apela doar `~AForm()` și nu `~PresidentialPardonForm()`, provocând comportament nedefinit și potențiale memory leaks (ex. neeliberarea `std::string _target`).

3. **Cele 3 formulare concrete:**
   Toate iau **un singur parametru** în constructorul parametrizat (`const std::string& target`), păstrează `_target` privat și apelează constructorul lui `AForm` cu gradele exacte din enunț:

   | Clasă | Grade Sign | Grade Exec | Acțiune (`executeAction()`) |
   | :--- | :---: | :---: | :--- |
   | `ShrubberyCreationForm` | 145 | 137 | Creează `<target>_shrubbery` cu `std::ofstream(filename.c_str())` și scrie arbori ASCII. |
   | `RobotomyRequestForm` | 72 | 45 | Afișează zgomote de bormașină, apoi cu `std::rand() % 2` raportează succes (50%) sau eșec (50%). |
   | `PresidentialPardonForm` | 25 | 5 | Afișează `<target> has been pardoned by Zaphod Beeblebrox.` |

   - **Detaliu C++98 important la `ShrubberyCreationForm`:** În C++98, constructorul `std::ofstream` acceptă doar `const char*`, nu `std::string` (suportul pentru `std::string` a apărut abia în C++11). De aceea folosim `filename.c_str()`.
   - **Detaliu la `RobotomyRequestForm`:** Folosim un flag `static bool seeded = false;` pentru a apela `std::srand(std::time(NULL))` o singură dată — astfel, chiar dacă evaluatorul scrie propriul `main.cpp` fără `srand()`, șansa de 50% funcționează corect la apeluri multiple.

4. **`Bureaucrat::executeForm(AForm const & form) const`:**
   - Apelează `form.execute(*this)` într-un `try / catch`.
   - Dacă reușește: `<bureaucrat> executed <form>`.
   - Dacă eșuează: `<bureaucrat> couldn't execute <form> because <e.what()>.`.

---

## Ex03: `Intern` (Factory Method + Pointeri la Funcții Membre)

### Fișiere
- Toate fișierele din `ex02/` + `ex03/Intern.{hpp,cpp}`, `ex03/main.cpp`, `ex03/Makefile`

### Explicație pas cu pas

1. **Structura clasei `Intern`:**
   - Nu are nume, grad sau atribute proprii, dar respectă **Orthodox Canonical Form** (constructor default, copy constructor, `operator=`, destructor). În copy constructor și `operator=` folosim `(void)other;` pentru a preveni avertismentul `-Wunused-parameter` (care cu `-Werror` ar opri compilarea).

2. **Dispatching curat fără `if / else if / else`:**
   În `Intern.hpp` definim un alias pentru tipul „pointer la funcție membră constantă a clasei `Intern` care primește `const std::string&` și returnează `AForm*`”:
   ```cpp
   typedef AForm* (Intern::*FormCreator)(const std::string&) const;
   ```
   Apoi declarăm 3 funcții private helper:
   - `createShrubbery(const std::string& target) const`
   - `createRobotomy(const std::string& target) const`
   - `createPresidential(const std::string& target) const`

   În `Intern::makeForm`:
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

3. **Cum se citește sintaxa `(this->*creators[i])(target)`:**
   - `creators[i]` extrage pointerul la funcția membră de la indexul `i`.
   - `this->*` îl leagă de instanța curentă `Intern` (operatorul pointer-to-member dereference).
   - Parantezele din jurul `(this->*creators[i])` sunt **obligatorii** în C++, deoarece operatorul de apel `()` are prioritate mai mare decât `->*`.
   - `(target)` pasează argumentul către funcția membră, care alocă cu `new` formularul corespunzător și returnează `AForm*`.

4. **Managementul memoriei (0 memory leaks):**
   - `makeForm()` alocă pe heap (`new`) și returnează pointerul către apelant (ownership transfer).
   - Dacă numele formularului nu există, afișează mesaj de eroare explicit și returnează `NULL`.
   - În `main.cpp`, verificăm `if (form != NULL)` și apelăm `delete form;` pentru fiecare formular creat. Deoarece `~AForm()` este `virtual`, eliberarea memoriei este completă și fără leak-uri.
